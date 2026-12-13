/*
 * Teng PHP extension -- bindings for the Teng templating engine.
 *
 * Copyright (c) 1997-2002 The PHP Group
 * Copyright (c) 2017-2026 Aleš Langer
 *
 * Authors: Ondrej Prochazka <ondra@firma.seznam.cz> (original extension),
 *          Aleš Langer (co-author: PHP 5.6 version tengphp5, PHP 8 and
 *          libteng 5 port)
 *
 * Licensed under the PHP License, version 4 (Modified BSD License),
 * see the LICENSE file.
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifdef HAVE_CONFIG_H
#include "config.h"
#endif

extern "C" {
#include "php.h"
#include "php_ini.h"
#include "ext/standard/info.h"
#include "zend_exceptions.h"
}

#include "php_teng.h"
#include "teng_arginfo.h"
#include "teng_data.h"

#include <algorithm>
#include <cctype>
#include <cinttypes>
#include <cstddef>
#include <cstring>
#include <exception>
#include <memory>
#include <new>
#include <optional>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

#include <teng/teng.h>

using tengphp::FragmentHandle;

ZEND_DECLARE_MODULE_GLOBALS(teng)

namespace {

using EngineCache =
    std::unordered_map<std::string, std::shared_ptr<Teng::Teng_t>>;

zend_class_entry *teng_ce = nullptr;
zend_class_entry *teng_fragment_ce = nullptr;
zend_object_handlers teng_handlers;
zend_object_handlers teng_fragment_handlers;

/* ---------------------------------------------------------------------- */
/* C++ payloads embedded in zend objects                                  */
/* ---------------------------------------------------------------------- */

struct EnginePayload {
    std::shared_ptr<Teng::Teng_t> engine; // null once teng_release()d
};

struct FragmentPayload {
    std::optional<FragmentHandle> handle;
};

/** Zend object with a C++ payload. The payload lives in raw storage so the
 *  struct stays standard-layout (XtOffsetOf), and zend_object stays last as
 *  the engine requires for its trailing property table. */
template <typename Payload>
struct PayloadObject {
    alignas(Payload) unsigned char storage[sizeof(Payload)];
    zend_object std;

    Payload &payload() {
        return *std::launder(reinterpret_cast<Payload *>(storage));
    }

    static PayloadObject *from(zend_object *obj) {
        return reinterpret_cast<PayloadObject *>(
            reinterpret_cast<char *>(obj) - offsetof(PayloadObject, std));
    }
};

template <typename Payload>
Payload &payloadOf(zend_object *obj) {
    return PayloadObject<Payload>::from(obj)->payload();
}

template <typename Payload>
zend_object *createPayloadObject(zend_class_entry *ce,
                                 zend_object_handlers *handlers) {
    auto *obj = static_cast<PayloadObject<Payload> *>(
        zend_object_alloc(sizeof(PayloadObject<Payload>), ce));
    new (obj->storage) Payload();
    zend_object_std_init(&obj->std, ce);
    object_properties_init(&obj->std, ce);
    obj->std.handlers = handlers;
    return &obj->std;
}

template <typename Payload>
void freePayloadObject(zend_object *obj) {
    PayloadObject<Payload>::from(obj)->payload().~Payload();
    zend_object_std_dtor(obj);
}

zend_object *createEngineObject(zend_class_entry *ce) {
    return createPayloadObject<EnginePayload>(ce, &teng_handlers);
}

zend_object *createFragmentObject(zend_class_entry *ce) {
    return createPayloadObject<FragmentPayload>(ce, &teng_fragment_handlers);
}

zend_function *engineConstructor(zend_object *) {
    zend_throw_error(nullptr,
        "Cannot directly construct Teng, use teng_init() instead");
    return nullptr;
}

zend_function *fragmentConstructor(zend_object *) {
    zend_throw_error(nullptr, "Cannot directly construct TengFragment, "
        "use teng_create_data_root() instead");
    return nullptr;
}

void initHandlers(zend_object_handlers &handlers, std::size_t offset,
                  zend_object_free_obj_t freeObj,
                  zend_object_get_constructor_t getConstructor) {
    std::memcpy(&handlers, zend_get_std_object_handlers(), sizeof(handlers));
    handlers.offset = static_cast<int>(offset);
    handlers.free_obj = freeObj;
    handlers.clone_obj = nullptr;
    handlers.get_constructor = getConstructor;
}

/* ---------------------------------------------------------------------- */
/* Helpers                                                                */
/* ---------------------------------------------------------------------- */

std::string toStdString(const zend_string *str) {
    return std::string(ZSTR_VAL(str), ZSTR_LEN(str));
}

std::string iniString(const char *value) {
    return value ? std::string(value) : std::string();
}

/** Run @p action; C++ exceptions must never unwind into the Zend engine,
 *  so they are reported as a warning and turned into a failure. */
template <typename Action>
bool guarded(Action &&action) {
    try {
        return action();
    } catch (const std::exception &e) {
        php_error_docref(nullptr, E_WARNING, "Teng failure: %s", e.what());
    } catch (...) {
        php_error_docref(nullptr, E_WARNING, "Teng failure: unknown error");
    }
    return false;
}

EngineCache &engineCache() {
    return *static_cast<EngineCache *>(TENG_G(engine_cache));
}

/** Whether libteng knows the content type. libteng falls back to
 *  text/plain, i.e. no escaping at all, for an unknown name, so a typo
 *  would silently disable escaping. libteng looks names up
 *  case-insensitively; besides the listed types it accepts text/plain,
 *  "text" and short aliases, which its public API does not list. */
bool isKnownContentType(std::string name) {
    std::transform(name.begin(), name.end(), name.begin(),
        [](unsigned char c) { return static_cast<char>(std::tolower(c)); });

    static const std::unordered_set<std::string> unlisted = {
        "text/plain", "text", "html", "xhtml", "xml", "x-sh", "csrc", "js",
        "json",
    };
    if (unlisted.count(name)) return true;
    for (const auto &type: Teng::Teng_t::listSupportedContentTypes()) {
        if (type.first == name) return true;
    }
    return false;
}

constexpr const char *CONTENT_TYPE_ERROR =
    "must be a content type supported by Teng";

/** Makes a template root absolute against PHP's working directory: libteng
 *  would resolve it against the process' one, which differs in ZTS builds
 *  (virtual CWD), and the engine cache is keyed by the root.
 *  @return empty when the path cannot be resolved */
std::string absoluteRoot(const std::string &root) {
    char *expanded = expand_filepath(root.empty() ? "." : root.c_str(), nullptr);
    if (!expanded) return {};
    std::string result(expanded);
    efree(expanded);
    return result;
}

std::shared_ptr<Teng::Teng_t> cachedEngine(const std::string &root) {
    auto &cache = engineCache();
    auto found = cache.find(root);
    if (found != cache.end()) return found->second;

    auto engine = std::make_shared<Teng::Teng_t>(root, Teng::Teng_t::Settings_t());
    cache.emplace(root, engine);
    return engine;
}

/** Engine of a Teng object, or nullptr (with a warning) once released. */
std::shared_ptr<Teng::Teng_t> engineOf(zval *object) {
    auto &payload = payloadOf<EnginePayload>(Z_OBJ_P(object));
    if (!payload.engine) {
        php_error_docref(nullptr, E_WARNING, "Teng engine has been released");
        return nullptr;
    }
    // a copy: user code run later in the call may release the object
    return payload.engine;
}

/** Handle of a TengFragment object, or nullptr (with a warning) once its
 *  data tree has been released. */
FragmentHandle *liveHandleOf(zval *object) {
    auto &payload = payloadOf<FragmentPayload>(Z_OBJ_P(object));
    if (!payload.handle || payload.handle->isReleased()) {
        php_error_docref(nullptr, E_WARNING, "Data tree has been released");
        return nullptr;
    }
    return &*payload.handle;
}

void returnFragmentObject(zval *return_value, FragmentHandle handle) {
    object_init_ex(return_value, teng_fragment_ce);
    payloadOf<FragmentPayload>(Z_OBJ_P(return_value)).handle = std::move(handle);
}

/* ---------------------------------------------------------------------- */
/* Page generation                                                        */
/* ---------------------------------------------------------------------- */

enum class TemplateSource { File, String };

constexpr uint32_t OPTIONS_ARG_NUM = 4;

enum class OptionKind { Text, Path, NamePart, ContentType };

/** libteng inserts the language and the skin into file names
 *  (dict.txt + cs = dict.cs.txt, page.html + mobile = page.mobile.html):
 *  they must not add a directory or cut the name short. */
bool isSafeNamePart(const char *value, size_t length) {
    return std::memchr(value, '/', length) == nullptr
        && std::memchr(value, '\0', length) == nullptr;
}

constexpr const char *NAME_PART_ERROR = "must not contain \"/\" or null bytes";

/** Overrides @p target with options[key], if present. Path options must not
 *  contain NUL bytes (libteng would silently truncate them).
 *  @return false when the value is rejected (exception thrown) */
bool readOption(HashTable *options, const char *key, std::string &target,
                OptionKind kind = OptionKind::Text) {
    zval *value = zend_hash_str_find_deref(options, key, std::strlen(key));
    if (!value) return true;

    zend_string *str = zval_try_get_string(value);
    if (!str) return false;
    bool hasNul = std::strlen(ZSTR_VAL(str)) != ZSTR_LEN(str);
    if (kind == OptionKind::Path && hasNul) {
        zend_string_release(str);
        zend_argument_value_error(OPTIONS_ARG_NUM,
            "option \"%s\" must not contain any null bytes", key);
        return false;
    }
    if (kind == OptionKind::NamePart
        && !isSafeNamePart(ZSTR_VAL(str), ZSTR_LEN(str))) {
        zend_string_release(str);
        zend_argument_value_error(OPTIONS_ARG_NUM, "option \"%s\" %s", key,
            NAME_PART_ERROR);
        return false;
    }
    if (kind == OptionKind::ContentType
        && !isKnownContentType(std::string(ZSTR_VAL(str), ZSTR_LEN(str)))) {
        zend_string_release(str);
        zend_argument_value_error(OPTIONS_ARG_NUM, "option \"%s\" %s", key,
            CONTENT_TYPE_ERROR);
        return false;
    }
    target = toStdString(str);
    zend_string_release(str);
    return true;
}

/** Builds generatePage() arguments from ini defaults and the options array.
 *  The legacy "definition" option is accepted and ignored, as before. */
bool buildPageArgs(HashTable *options, Teng::Teng_t::GenPageArgs_t &args) {
    args.skin = iniString(TENG_G(default_skin));
    args.dictFilename = iniString(TENG_G(default_dict));
    args.lang = iniString(TENG_G(default_lang));
    args.paramsFilename = iniString(TENG_G(default_config));
    args.contentType = iniString(TENG_G(default_content_type));
    args.encoding = iniString(TENG_G(default_encoding));
    if (!options) return true;

    return readOption(options, "skin", args.skin, OptionKind::NamePart)
        && readOption(options, "dict", args.dictFilename, OptionKind::Path)
        && readOption(options, "lang", args.lang, OptionKind::NamePart)
        && readOption(options, "config", args.paramsFilename, OptionKind::Path)
        && readOption(options, "content_type", args.contentType,
                      OptionKind::ContentType)
        && readOption(options, "encoding", args.encoding);
}

/** Resolves the data argument (null, array or root TengFragment) to the root
 *  fragment to render; arrays are converted into @p scratch. */
Teng::Fragment_t *resolvePageData(zval *data, Teng::Fragment_t &scratch) {
    if (!data || Z_TYPE_P(data) == IS_NULL) return &scratch;

    if (Z_TYPE_P(data) == IS_ARRAY) {
        bool ok = guarded([&] {
            return tengphp::populateFragment(scratch, Z_ARRVAL_P(data));
        });
        return ok ? &scratch : nullptr;
    }

    FragmentHandle *handle = liveHandleOf(data);
    if (!handle) return nullptr;
    if (!handle->isRoot()) {
        php_error_docref(nullptr, E_WARNING,
            "Data argument is not a root resource");
        return nullptr;
    }
    return handle->resolve();
}

/** Emits one notice per libteng error; stops early when a user error
 *  handler turned a notice into an exception. */
void reportTemplateErrors(const Teng::Error_t &errors) {
    for (const auto &entry: errors.getEntries()) {
        if (EG(exception)) return;
        if (!entry.pos.filename.empty()) {
            php_error_docref(nullptr, E_NOTICE,
                "Teng error (file '%s', line %" PRId64 ", column %" PRId64
                ") '%s'.", entry.pos.filename.c_str(), entry.pos.lineno,
                entry.pos.colno, entry.msg.c_str());
        } else {
            php_error_docref(nullptr, E_NOTICE, "Teng error '%s'.",
                entry.msg.c_str());
        }
    }
}

bool isDataArgValid(zval *data) {
    if (!data) return true;
    switch (Z_TYPE_P(data)) {
    case IS_NULL:
    case IS_ARRAY:
        return true;
    case IS_OBJECT:
        return instanceof_function(Z_OBJCE_P(data), teng_fragment_ce);
    default:
        return false;
    }
}

const char *zvalTypeName(zval *value) {
#if PHP_VERSION_ID >= 80300
    return zend_zval_value_name(value);
#else
    return zend_zval_type_name(value);
#endif
}

void generatePage(INTERNAL_FUNCTION_PARAMETERS, TemplateSource source) {
    zval *engineZv;
    zend_string *templ;
    zval *data = nullptr;
    HashTable *options = nullptr;

    ZEND_PARSE_PARAMETERS_START(2, 4)
        Z_PARAM_OBJECT_OF_CLASS(engineZv, teng_ce)
        Z_PARAM_STR(templ) // a path for File, checked below
        Z_PARAM_OPTIONAL
        Z_PARAM_ZVAL(data)
        Z_PARAM_ARRAY_HT_OR_NULL(options)
    ZEND_PARSE_PARAMETERS_END();

    if (source == TemplateSource::File) {
        // libteng silently renders an empty template string for an empty
        // file name
        if (ZSTR_LEN(templ) == 0) {
            zend_argument_value_error(2, "cannot be empty");
            RETURN_THROWS();
        }
        if (std::strlen(ZSTR_VAL(templ)) != ZSTR_LEN(templ)) {
            zend_argument_value_error(2, "must not contain any null bytes");
            RETURN_THROWS();
        }
    }

    if (!isDataArgValid(data)) {
        zend_argument_type_error(3,
            "must be of type TengFragment|array|null, %s given",
            zvalTypeName(data));
        RETURN_THROWS();
    }

    std::shared_ptr<Teng::Teng_t> engine = engineOf(engineZv);
    if (!engine) RETURN_FALSE;

    Teng::Teng_t::GenPageArgs_t args;
    bool argsOk = guarded([&] {
        if (!buildPageArgs(options, args)) return false;
        if (source == TemplateSource::File) {
            args.templateFilename = toStdString(templ);
        } else {
            args.templateString = toStdString(templ);
            args.skin.clear(); // skins apply to template files only
        }
        return true;
    });
    if (!argsOk) {
        if (EG(exception)) RETURN_THROWS();
        RETURN_FALSE;
    }

    Teng::Fragment_t scratch;
    Teng::Fragment_t *root = resolvePageData(data, scratch);
    if (!root) {
        if (EG(exception)) RETURN_THROWS();
        RETURN_FALSE;
    }

    std::string output;
    Teng::Error_t errors;
    // the result is the highest error level; errors are reported below and
    // the page is returned whatever their level, as in the PHP 5 extension
    bool ok = guarded([&] {
        Teng::StringWriter_t writer(output);
        engine->generatePage(args, *root, writer, errors);
        return true;
    });
    if (!ok) {
        if (EG(exception)) RETURN_THROWS();
        RETURN_FALSE;
    }

    reportTemplateErrors(errors);
    if (EG(exception)) RETURN_THROWS();
    RETURN_STRINGL(output.data(), output.size());
}

} // namespace

/* ---------------------------------------------------------------------- */
/* PHP functions                                                          */
/* ---------------------------------------------------------------------- */

/* {{{ Teng|false teng_init(?string $template_root = null) */
PHP_FUNCTION(teng_init)
{
    zend_string *root = nullptr;

    ZEND_PARSE_PARAMETERS_START(0, 1)
        Z_PARAM_OPTIONAL
        Z_PARAM_PATH_STR_OR_NULL(root)
    ZEND_PARSE_PARAMETERS_END();

    std::string rootPath =
        absoluteRoot(root ? toStdString(root) : iniString(TENG_G(template_root)));
    if (rootPath.empty()) {
        php_error_docref(nullptr, E_WARNING, "Cannot resolve the template root");
        RETURN_FALSE;
    }

    std::shared_ptr<Teng::Teng_t> engine;
    bool ok = guarded([&] {
        engine = cachedEngine(rootPath);
        return true;
    });
    if (!ok) {
        if (EG(exception)) RETURN_THROWS();
        RETURN_FALSE;
    }

    object_init_ex(return_value, teng_ce);
    payloadOf<EnginePayload>(Z_OBJ_P(return_value)).engine = std::move(engine);
}
/* }}} */

/* {{{ bool teng_release(Teng $teng) */
PHP_FUNCTION(teng_release)
{
    zval *engineZv;

    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_OBJECT_OF_CLASS(engineZv, teng_ce)
    ZEND_PARSE_PARAMETERS_END();

    if (!engineOf(engineZv)) RETURN_FALSE;

    // the engine itself stays cached for later teng_init() calls
    payloadOf<EnginePayload>(Z_OBJ_P(engineZv)).engine.reset();
    RETURN_TRUE;
}
/* }}} */

/* {{{ TengFragment|false teng_create_data_root(array $data = []) */
PHP_FUNCTION(teng_create_data_root)
{
    HashTable *data = nullptr;

    ZEND_PARSE_PARAMETERS_START(0, 1)
        Z_PARAM_OPTIONAL
        Z_PARAM_ARRAY_HT(data)
    ZEND_PARSE_PARAMETERS_END();

    std::optional<FragmentHandle> root;
    bool ok = guarded([&] {
        root = FragmentHandle::makeRoot();
        return !data || tengphp::populateFragment(*root->resolve(), data);
    });
    if (!ok) {
        if (EG(exception)) RETURN_THROWS();
        RETURN_FALSE;
    }

    returnFragmentObject(return_value, std::move(*root));
}
/* }}} */

/* {{{ bool teng_release_data(TengFragment $data) */
PHP_FUNCTION(teng_release_data)
{
    zval *fragmentZv;

    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_OBJECT_OF_CLASS(fragmentZv, teng_fragment_ce)
    ZEND_PARSE_PARAMETERS_END();

    FragmentHandle *handle = liveHandleOf(fragmentZv);
    if (!handle) RETURN_FALSE;

    if (!handle->isRoot()) {
        php_error_docref(nullptr, E_WARNING, "Not a data root resource.");
        RETURN_FALSE;
    }

    handle->releaseTree();
    RETURN_TRUE;
}
/* }}} */

/* {{{ TengFragment|false teng_add_fragment(TengFragment $parent,
       string $name, array $data = []) */
PHP_FUNCTION(teng_add_fragment)
{
    zval *parentZv;
    zend_string *name;
    HashTable *data = nullptr;

    ZEND_PARSE_PARAMETERS_START(2, 3)
        Z_PARAM_OBJECT_OF_CLASS(parentZv, teng_fragment_ce)
        Z_PARAM_STR(name)
        Z_PARAM_OPTIONAL
        Z_PARAM_ARRAY_HT(data)
    ZEND_PARSE_PARAMETERS_END();

    FragmentHandle *parent = liveHandleOf(parentZv);
    if (!parent) RETURN_FALSE;

    // The data is converted into a detached fragment that joins the tree only
    // when complete, so a failed conversion leaves no empty fragment behind.
    // The conversion may also run user code (__toString, error handlers)
    // that adds siblings (reallocating the list) or releases the whole tree;
    // no reference into the tree may be held across it. Siblings added that
    // way precede the new fragment.
    Teng::Fragment_t content;
    bool ok = guarded([&] {
        return !data || tengphp::populateFragment(content, data);
    });
    if (!ok) {
        if (EG(exception)) RETURN_THROWS();
        RETURN_FALSE;
    }

    std::optional<FragmentHandle> child;
    ok = guarded([&] {
        child = parent->addChild(toStdString(name), std::move(content));
        return true;
    });
    if (!ok) {
        if (EG(exception)) RETURN_THROWS();
        RETURN_FALSE;
    }
    if (!child) {
        php_error_docref(nullptr, E_WARNING, "Data tree has been released");
        RETURN_FALSE;
    }

    returnFragmentObject(return_value, std::move(*child));
}
/* }}} */

/* {{{ string|false teng_page_string(Teng $teng, string $template_path,
       TengFragment|array|null $data = null, ?array $options = null) */
PHP_FUNCTION(teng_page_string)
{
    generatePage(INTERNAL_FUNCTION_PARAM_PASSTHRU, TemplateSource::File);
}
/* }}} */

/* {{{ string|false teng_page_string_from_string(Teng $teng,
       string $template_string, TengFragment|array|null $data = null,
       ?array $options = null) */
PHP_FUNCTION(teng_page_string_from_string)
{
    generatePage(INTERNAL_FUNCTION_PARAM_PASSTHRU, TemplateSource::String);
}
/* }}} */

/* {{{ string|false teng_dict_lookup(Teng $teng, string $key,
       ?string $dict = null, ?string $lang = null, ?string $config = null) */
PHP_FUNCTION(teng_dict_lookup)
{
    zval *engineZv;
    zend_string *key;
    zend_string *dict = nullptr;
    zend_string *lang = nullptr;
    zend_string *config = nullptr;

    ZEND_PARSE_PARAMETERS_START(2, 5)
        Z_PARAM_OBJECT_OF_CLASS(engineZv, teng_ce)
        Z_PARAM_STR(key)
        Z_PARAM_OPTIONAL
        Z_PARAM_PATH_STR_OR_NULL(dict)
        Z_PARAM_STR_OR_NULL(lang)
        Z_PARAM_PATH_STR_OR_NULL(config)
    ZEND_PARSE_PARAMETERS_END();

    if (lang && !isSafeNamePart(ZSTR_VAL(lang), ZSTR_LEN(lang))) {
        zend_argument_value_error(4, "%s", NAME_PART_ERROR);
        RETURN_THROWS();
    }

    std::shared_ptr<Teng::Teng_t> engine = engineOf(engineZv);
    if (!engine) RETURN_FALSE;

    // an empty dictionary name is passed on (lookup fails with a notice),
    // as in the PHP 5 extension
    std::string dictName, langName, configName, keyName;
    std::optional<std::string> found;
    bool ok = guarded([&] {
        dictName = dict ? toStdString(dict) : iniString(TENG_G(default_dict));
        langName = lang ? toStdString(lang) : iniString(TENG_G(default_lang));
        configName =
            config ? toStdString(config) : iniString(TENG_G(default_config));
        keyName = toStdString(key);
        const std::string *value =
            engine->dictionaryLookup(configName, dictName, langName, keyName);
        if (value) found = *value;
        return true;
    });
    if (!ok) {
        if (EG(exception)) RETURN_THROWS();
        RETURN_FALSE;
    }

    if (!found) {
        php_error_docref(nullptr, E_NOTICE, "Dictionary lookup failed, "
            "dict='%s', lang='%s', key='%s'.", dictName.c_str(),
            langName.c_str(), keyName.c_str());
        RETURN_FALSE;
    }
    RETURN_STRINGL(found->data(), found->size());
}
/* }}} */

/* {{{ array teng_list_content_types() */
PHP_FUNCTION(teng_list_content_types)
{
    ZEND_PARSE_PARAMETERS_NONE();

    // on failure a warning is emitted and an empty array returned
    std::vector<std::pair<std::string, std::string>> types;
    guarded([&] {
        types = Teng::Teng_t::listSupportedContentTypes();
        return true;
    });

    array_init(return_value);
    for (const auto &[name, description]: types) {
        add_assoc_stringl_ex(return_value, name.data(), name.size(),
            description.data(), description.size());
    }
}
/* }}} */

/* ---------------------------------------------------------------------- */
/* Module                                                                 */
/* ---------------------------------------------------------------------- */

/** Rejects an unknown default content type, which libteng would treat as
 *  text/plain (no escaping). */
static PHP_INI_MH(OnUpdateContentType)
{
    bool known = false;
    try {
        known = isKnownContentType(
            std::string(ZSTR_VAL(new_value), ZSTR_LEN(new_value)));
    } catch (const std::exception &) {
        known = false;
    }
    if (!known) return FAILURE;
    return OnUpdateString(entry, new_value, mh_arg1, mh_arg2, mh_arg3, stage);
}

PHP_INI_BEGIN()
    STD_PHP_INI_ENTRY("teng.template_root", "", PHP_INI_ALL, OnUpdateString,
        template_root, zend_teng_globals, teng_globals)
    STD_PHP_INI_ENTRY("teng.default_dict", "", PHP_INI_ALL, OnUpdateString,
        default_dict, zend_teng_globals, teng_globals)
    STD_PHP_INI_ENTRY("teng.default_lang", "", PHP_INI_ALL, OnUpdateString,
        default_lang, zend_teng_globals, teng_globals)
    STD_PHP_INI_ENTRY("teng.default_config", "", PHP_INI_ALL, OnUpdateString,
        default_config, zend_teng_globals, teng_globals)
    STD_PHP_INI_ENTRY("teng.default_encoding", "utf-8", PHP_INI_ALL,
        OnUpdateString, default_encoding, zend_teng_globals, teng_globals)
    STD_PHP_INI_ENTRY("teng.default_content_type", "text/html", PHP_INI_ALL,
        OnUpdateContentType, default_content_type, zend_teng_globals,
        teng_globals)
    STD_PHP_INI_ENTRY("teng.default_skin", "", PHP_INI_ALL, OnUpdateString,
        default_skin, zend_teng_globals, teng_globals)
PHP_INI_END()

static PHP_GINIT_FUNCTION(teng)
{
#if defined(COMPILE_DL_TENG) && defined(ZTS)
    ZEND_TSRMLS_CACHE_UPDATE();
#endif
    teng_globals->template_root = nullptr;
    teng_globals->default_dict = nullptr;
    teng_globals->default_lang = nullptr;
    teng_globals->default_config = nullptr;
    teng_globals->default_skin = nullptr;
    teng_globals->default_content_type = nullptr;
    teng_globals->default_encoding = nullptr;
    // owned raw pointer: the globals struct is plain C
    teng_globals->engine_cache = new EngineCache();
}

static PHP_GSHUTDOWN_FUNCTION(teng)
{
    delete static_cast<EngineCache *>(teng_globals->engine_cache);
    teng_globals->engine_cache = nullptr;
}

PHP_MINIT_FUNCTION(teng)
{
    REGISTER_INI_ENTRIES();

    teng_ce = register_class_Teng();
    teng_ce->create_object = createEngineObject;
    initHandlers(teng_handlers, offsetof(PayloadObject<EnginePayload>, std),
        freePayloadObject<EnginePayload>, engineConstructor);

    teng_fragment_ce = register_class_TengFragment();
    teng_fragment_ce->create_object = createFragmentObject;
    initHandlers(teng_fragment_handlers,
        offsetof(PayloadObject<FragmentPayload>, std),
        freePayloadObject<FragmentPayload>, fragmentConstructor);

    return SUCCESS;
}

PHP_MSHUTDOWN_FUNCTION(teng)
{
    UNREGISTER_INI_ENTRIES();
    return SUCCESS;
}

PHP_MINFO_FUNCTION(teng)
{
    php_info_print_table_start();
    php_info_print_table_header(2, "teng support", "enabled");
    php_info_print_table_row(2, "Extension version", PHP_TENG_VERSION);
    php_info_print_table_end();

    std::vector<std::pair<std::string, std::string>> types;
    guarded([&] {
        types = Teng::Teng_t::listSupportedContentTypes();
        return true;
    });

    php_info_print_table_start();
    php_info_print_table_header(2, "Template content type", "Description");
    for (const auto &[name, description]: types)
        php_info_print_table_row(2, name.c_str(), description.c_str());
    php_info_print_table_end();

    DISPLAY_INI_ENTRIES();
}

zend_module_entry teng_module_entry = {
    STANDARD_MODULE_HEADER,
    "teng",
    ext_functions,
    PHP_MINIT(teng),
    PHP_MSHUTDOWN(teng),
    nullptr,
    nullptr,
    PHP_MINFO(teng),
    PHP_TENG_VERSION,
    PHP_MODULE_GLOBALS(teng),
    PHP_GINIT(teng),
    PHP_GSHUTDOWN(teng),
    nullptr,
    STANDARD_MODULE_PROPERTIES_EX
};

#ifdef COMPILE_DL_TENG
#ifdef ZTS
ZEND_TSRMLS_CACHE_DEFINE()
#endif
extern "C" {
ZEND_GET_MODULE(teng)
}
#endif
