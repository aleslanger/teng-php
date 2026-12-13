/*
 * Teng PHP extension -- data tree handling.
 *
 * Copyright (c) 2026 Aleš Langer
 *
 * Licensed under the PHP License, version 4 (Modified BSD License),
 * see the LICENSE file.
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifdef HAVE_CONFIG_H
#include "config.h"
#endif

#include "teng_data.h"
#include "php_teng.h"

#include <teng/fragmentlist.h>
#include <teng/fragmentvalue.h>

namespace tengphp {

Teng::Fragment_t *FragmentHandle::resolve() const {
    if (isReleased()) return nullptr;

    Teng::Fragment_t *current = tree_->root();
    for (const auto &step: path_) {
        auto item = current->find(step.name);
        if (item == current->end()) return nullptr;

        const Teng::FragmentList_t *list = item->second.list();
        if (!list || step.index >= list->size()) return nullptr;

        const Teng::Fragment_t *nested = (*list)[step.index].fragment();
        if (!nested) return nullptr;

        // the tree is owned (non-const) by DataTree; libteng only offers
        // const accessors for list items
        current = const_cast<Teng::Fragment_t *>(nested);
    }
    return current;
}

std::optional<FragmentHandle>
FragmentHandle::addChild(const std::string &name,
                         Teng::Fragment_t &&content) const {
    Teng::Fragment_t *parent = resolve();
    if (!parent) return std::nullopt;

    Teng::FragmentList_t &list = parent->addFragmentList(name);
    list.addFragmentValue(std::move(content));

    std::vector<PathStep> childPath(path_);
    childPath.push_back(PathStep{name, list.size() - 1});
    return FragmentHandle(tree_, std::move(childPath));
}

namespace {

/** Holds a reference to a PHP array while it is iterated. User code
 *  (__toString, error handlers) may run during the iteration and modify the
 *  array through a PHP reference; the extra refcount makes such a write
 *  separate a copy instead of reallocating the table being iterated. */
class ArrayHold {
public:
    explicit ArrayHold(HashTable *ht) : ht_(ht) { GC_TRY_ADDREF(ht_); }
    ~ArrayHold() { zend_array_release(ht_); }
    ArrayHold(const ArrayHold &) = delete;
    ArrayHold &operator=(const ArrayHold &) = delete;

private:
    HashTable *ht_;
};

/** Marks a PHP array as being visited, to detect reference cycles. */
class RecursionGuard {
public:
    explicit RecursionGuard(HashTable *ht) : ht_(ht) {
        GC_TRY_PROTECT_RECURSION(ht_);
    }
    ~RecursionGuard() { GC_TRY_UNPROTECT_RECURSION(ht_); }
    RecursionGuard(const RecursionGuard &) = delete;
    RecursionGuard &operator=(const RecursionGuard &) = delete;

private:
    HashTable *ht_;
};

/** Conversion recurses once per nested fragment; deeper data could exhaust
 *  the C stack (here and in libteng, which also recurses over the tree). */
constexpr unsigned MAX_DATA_DEPTH = 256;

bool populateNested(Teng::Fragment_t &fragment, HashTable *data,
                    unsigned depth);

/** A user error handler may turn a notice into an exception. */
bool exceptionPending() {
    return EG(exception) != nullptr;
}

bool populateList(Teng::FragmentList_t &list, HashTable *items,
                  unsigned depth) {
    ArrayHold hold(items);
    zval *entry;
    ZEND_HASH_FOREACH_VAL(items, entry) {
        ZVAL_DEREF(entry);
        if (Z_TYPE_P(entry) != IS_ARRAY) {
            php_error_docref(nullptr, E_WARNING,
                "Cannot initialize fragment from value other than array.");
            return false;
        }
        if (!populateNested(list.addFragment(), Z_ARRVAL_P(entry), depth + 1))
            return false;
    } ZEND_HASH_FOREACH_END();
    return true;
}

/** int and float keep their type: libteng 5 (unlike 3) does no implicit
 *  string-to-number conversion, so stringified numbers would break template
 *  arithmetic and comparisons. Everything else is stringified as before. */
bool addScalar(Teng::Fragment_t &fragment, const std::string &name,
               zval *value) {
    switch (Z_TYPE_P(value)) {
    case IS_LONG:
        fragment.addIntVariable(name,
            static_cast<Teng::IntType_t>(Z_LVAL_P(value)));
        return true;
    case IS_DOUBLE:
        fragment.addRealVariable(name, Z_DVAL_P(value));
        return true;
    default:
        break;
    }

    zend_string *str = zval_try_get_string(value);
    if (!str) return false; // exception already thrown

    std::string text(ZSTR_VAL(str), ZSTR_LEN(str));
    zend_string_release(str);
    fragment.addVariable(name, std::move(text));
    return true;
}

bool populateNested(Teng::Fragment_t &fragment, HashTable *data,
                    unsigned depth) {
    if (depth > MAX_DATA_DEPTH) {
        php_error_docref(nullptr, E_WARNING,
            "Data nested deeper than %u levels, aborting.", MAX_DATA_DEPTH);
        return false;
    }
    if (GC_IS_RECURSIVE(data)) {
        php_error_docref(nullptr, E_WARNING,
            "Recursion found in data tree, aborting.");
        return false;
    }
    ArrayHold hold(data);
    RecursionGuard guard(data); // destroyed before hold releases the array

    zend_ulong index;
    zend_string *key;
    zval *value;
    ZEND_HASH_FOREACH_KEY_VAL(data, index, key, value) {
        if (!key) {
            php_error_docref(nullptr, E_NOTICE,
                "Non-associative element '" ZEND_LONG_FMT
                "' in fragment definition, skipping.",
                static_cast<zend_long>(index));
            if (exceptionPending()) return false;
            continue;
        }

        std::string name(ZSTR_VAL(key), ZSTR_LEN(key));
        ZVAL_DEREF(value);
        bool ok = Z_TYPE_P(value) == IS_ARRAY
            ? populateList(fragment.addFragmentList(name), Z_ARRVAL_P(value),
                           depth)
            : addScalar(fragment, name, value);
        if (!ok) return false;
    } ZEND_HASH_FOREACH_END();
    return true;
}

} // namespace

bool populateFragment(Teng::Fragment_t &fragment, HashTable *data) {
    return populateNested(fragment, data, 1);
}

} // namespace tengphp
