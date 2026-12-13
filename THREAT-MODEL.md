# Threat model: tengphp
<!-- threat-model-format: 1 -->

## System
tengphp is a PHP 8.1+ extension (C++17, Zend API) that exposes the Teng templating engine to PHP code
through procedural functions (`teng_init`, `teng_page_string*`, `teng_create_data_root`,
`teng_add_fragment`, `teng_dict_lookup`, ...). It is a library: PHP applications load it into
long-lived php-fpm, CLI or embedded processes, NTS or ZTS, each process serving many requests.
libteng 5 (github.com/seznam/teng) is linked statically; its source is not in this repository but is
built from a pinned commit (`docker/Dockerfile`). `tests/`, `dev.mk`, `docker/` and `scripts/` do not
ship in the extension binary; the release ships a source archive.

## Principals
- P1 Remote user of a PHP application: an anonymous or authenticated visitor. Controls: values and keys
  of the `$data` arrays the application builds from requests (strings, ints, floats, nested arrays;
  objects only if the application unserializes them); possibly the `lang` and `skin` options when
  the application maps a request parameter or cookie onto them (assumed). Trusted for:
  nothing.
- P2 Application developer: the PHP code that calls the extension. Controls: template paths and
  template strings, the `dict` and `config` options, the template root, error handlers, objects with
  `__toString()` placed in the data. Trusted for: everything the PHP process may do.
- P3 Template author: writes template, dictionary and configuration files. Trusted for: everything
  (templates are code, README "Security").
- P4 Server operator: sets the `teng.*` INI directives and process limits. Trusted for: everything.
- P5 Maintainers and CI: change the build, CI and release pipeline. Trusted, but the pipeline must not
  let third-party code alter a release.

Deployment facts: one process serves requests of many users and, in shared hosting or a shared fpm
pool, possibly of several applications (assumed). Template files are on the local filesystem under a
template root chosen by P2 (assumed). There is no network access in the extension.

## Assets
- A1 Rendered pages: an unescaped P1 value becomes script in other visitors' browsers.
- A2 Files readable by the PHP process: a P1 value that makes libteng read a file outside the template
  root discloses it (configuration, credentials).
- A3 Memory integrity of the PHP worker: memory corruption from P1 data can lead to code execution in
  the worker; a crash stops the request and the worker.
- A4 Isolation between requests and applications in one process: engine cache, compiled templates and
  INI state must not carry one application's templates or data into another's.
- A5 Release artifacts: the source archive and the build of libteng that users install.

## Wanted
- W1 Memory corruption, use-after-free or a crash in the extension caused by P1 data alone, including
  user code (`__toString`, error handlers) re-entering the extension during a call. Where: S1, S2. Why:
  A3, the data path is the one every application exposes. (assumed)
- W2 A P1 data value printed by `${...}` without the escaping of the selected content type, or a way
  for data to change the content type or to be parsed as template code. Where: S1. Why: A1. (assumed)
- W3 A P1-controlled `lang` or `skin` value that reads a file outside the template directory or
  disables escaping. Where: S1, S3. Why: A1, A2; these two options are documented as safe for user
  input (README "Security"). `content_type` is not: `text/plain` disables escaping by design, so an
  application must not take it from a request. (assumed)
- W4 State of one request or application observed by another in the same process (engine cache keyed
  by template root, INI defaults, ZTS globals). Where: S1, S4. Why: A4. (assumed)
- W5 A way for code outside the maintainers' control to change the libteng build or the release archive.
  Where: S5. Why: A5. (assumed)

## Not wanted
- N1 Defects that need attacker-controlled template source, template paths, `dict` or `config`
  (include/extends reading any file, libteng parser crashes on malformed templates, `<?teng debug?>`
  output). Reason: templates and these options are trusted (P2, P3). Source: README.md "Security".
- N2 `open_basedir` and PHP stream wrappers not applying to files read by libteng; absolute paths and
  `..` in template, dictionary and configuration paths. Reason: accepted, documented limitation.
  Source: README.md "Known limitations".
- N3 Resource exhaustion inside libteng (expensive templates, regular expressions, `"x" ** n`, C++ heap
  outside `memory_limit`, `max_execution_time` checked after generation). Reason: accepted, documented;
  mitigated by process limits. Source: README.md "Security".
- N4 Escaping gaps of libteng's escapers (HTML does not escape `'`, `quoted-string` does not escape
  `</script>`, JavaScript escaping in template literals). Reason: libteng behaviour, documented with the
  contexts each content type is safe for. Source: README.md "Security".
- N5 Memory held by C++ objects when a PHP fatal error unwinds with longjmp. Reason: accepted,
  documented. Source: README.md "Known limitations".

## Validation
- V1 A finding names the public function, the argument that carries P1 input, and the path from it to
  the sink in `teng.cpp` / `teng_data.cpp` (or into libteng, with file and function).
- V2 A memory-safety finding gives a PHP snippet whose input a P1 could supply and reproduces it with
  the sanitizer or valgrind build: `make -f dev.mk asan` or `make -f dev.mk valgrind`
  (`scripts/ci-check.sh`).
- V3 An escaping finding shows the content type, the data value and the produced output.
- V4 A regression test is a `.phpt` file under `tests/`; `make -f dev.mk test` runs the suite.

## Surfaces
### S1 Page rendering API
- paths: `teng.cpp`, `teng.stub.php`, `teng_arginfo.h`
- reached by: P1 (data, option values), P2
- input: `teng_page_string()` / `teng_page_string_from_string()` arguments: `$data` (array or root
  `TengFragment`) and the `$options` array (`skin`, `dict`, `lang`, `config`, `content_type`,
  `encoding`)
- invariants:
  - I1 `content_type` names a type libteng knows, else `ValueError` (libteng would fall back to
    `text/plain`, no escaping). Enforced: `teng.cpp` `readOption`, `isKnownContentType`.
  - I2 `lang` and `skin` contain no `/` and no NUL byte. Enforced: `teng.cpp` `isSafeNamePart`,
    `readOption`.
  - I3 The template path is non-empty and has no NUL byte; `dict` and `config` have no NUL byte.
    Enforced: `teng.cpp` `generatePage`, `readOption` (`OptionKind::Path`).
  - I4 `$data` is an array, null or a root `TengFragment`, else `TypeError` or a warning. Enforced:
    `teng.cpp` `isDataArgValid`, `resolvePageData`.
  - I5 The engine stays alive for the whole call even if user code releases the `Teng` object.
    Enforced: `teng.cpp` `engineOf` (returns a `shared_ptr` copy).
  - I6 After each notice that may run a user error handler, a pending exception stops the call.
    Enforced: `teng.cpp` `reportTemplateErrors`, `generatePage`.
- sinks: libteng `Teng_t::generatePage` (file reads under the template root, escaping by content
  type), `RETURN_STRINGL` of the output

### S2 Data conversion and fragment API
- paths: `teng_data.cpp`, `teng_data.h`, `teng.cpp`
- reached by: P1 (array values and keys), P2 (objects, handles)
- input: PHP arrays given to `teng_create_data_root()`, `teng_add_fragment()` and the page functions;
  `TengFragment` handles
- invariants:
  - I7 Recursive arrays are rejected. Enforced: `teng_data.cpp` `populateNested` (`GC_IS_RECURSIVE`,
    `RecursionGuard`).
  - I8 Data nesting is limited to 256 fragments. Enforced: `teng_data.cpp` `populateNested`
    (`MAX_DATA_DEPTH`).
  - I9 An array stays alive and is not reallocated while it is iterated, even if user code modifies it.
    Enforced: `teng_data.cpp` `ArrayHold`.
  - I10 No pointer into a data tree is held across user code; handles store a path and resolve it on
    each use, returning null once the tree is released. Enforced: `teng_data.cpp`
    `FragmentHandle::resolve`, `teng.cpp` `liveHandleOf`.
  - I11 A fragment joins the tree only after its data is fully converted. Enforced: `teng.cpp`
    `PHP_FUNCTION(teng_add_fragment)`, `teng_data.cpp` `FragmentHandle::addChild`.
  - I12 Only a root handle can be released or rendered. Enforced: `teng.cpp`
    `PHP_FUNCTION(teng_release_data)`, `resolvePageData`.
- sinks: libteng `Fragment_t` / `FragmentList_t` mutation, `zval_try_get_string` (runs `__toString`)

### S3 Dictionary lookup
- paths: `teng.cpp`
- reached by: P1 (`lang`, `key`, assumed), P2
- input: `teng_dict_lookup()` arguments `key`, `dict`, `lang`, `config`
- invariants:
  - I13 `lang` contains no `/` and no NUL byte; `dict` and `config` contain no NUL byte. Enforced:
    `teng.cpp` `PHP_FUNCTION(teng_dict_lookup)` (`isSafeNamePart`, `Z_PARAM_PATH_STR_OR_NULL`).
- sinks: libteng `Teng_t::dictionaryLookup` (dictionary file reads)

### S4 Engine cache and INI configuration
- paths: `teng.cpp`, `php_teng.h`
- reached by: P2 (`teng_init` root, `ini_set`), P4 (php.ini)
- input: the template root of `teng_init()`, `teng.*` INI values
- invariants:
  - I14 The template root is made absolute against PHP's working directory before it keys the engine
    cache or reaches libteng. Enforced: `teng.cpp` `absoluteRoot`, `cachedEngine`.
  - I15 `teng.default_content_type` accepts only known content types. Enforced: `teng.cpp`
    `OnUpdateContentType`.
  - I16 No C++ exception unwinds into the Zend engine. Enforced: `teng.cpp` `guarded`.
- sinks: per-process (per-thread in ZTS) engine cache `TENG_G(engine_cache)`

### S5 Build, CI and release
- paths: `config.m4`, `docker/**`, `scripts/**`, `.github/**`, `composer.json`, `dev.mk`
- reached by: P5; third-party actions and base images
- input: workflow triggers, tags, Docker base images, the libteng repository
- invariants:
  - I17 libteng is built from the tag `v5.0.13` only if it resolves to the pinned commit. Enforced:
    `docker/Dockerfile` (`TENG_COMMIT` check).
  - I18 Third-party actions are pinned to commit SHAs, workflows default to `contents: read`, and
    checkout does not persist credentials. Enforced: `.github/workflows/ci.yml`, `release.yml`.
  - I19 A release is published only for a tag that matches `PHP_TENG_VERSION` and a dated ChangeLog
    entry, after CI passes. Enforced: `.github/workflows/release.yml`, `scripts/release.sh` `check`.
- sinks: GitHub release creation (`contents: write` in the release job only)

## Global invariants
- G1 Every C++ call that can throw runs inside `guarded()`, which turns the exception into a PHP
  warning. Enforced: `teng.cpp` `guarded`.
- G2 After user code may have run (notice, warning, `__toString`), the code checks for a pending
  exception before using results. Enforced: `teng.cpp` `RETURN_THROWS` checks, `teng_data.cpp`
  `exceptionPending`.
