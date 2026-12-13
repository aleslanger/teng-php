# tengphp

[![CI](https://github.com/aleslanger/teng-php/actions/workflows/ci.yml/badge.svg)](https://github.com/aleslanger/teng-php/actions/workflows/ci.yml)
[![License: BSD-3-Clause](https://img.shields.io/badge/license-BSD--3--Clause-blue.svg)](LICENSE)

PHP 8 extension for **[Teng](https://github.com/seznam/teng)**, the general
purpose C++ templating engine developed by [Seznam.cz](https://github.com/seznam).

tengphp exposes libteng to PHP through a small procedural API: build a data
tree from PHP arrays, render a template file or string, look up dictionary
entries. It is based on [tengphp5](https://github.com/aleslanger/tengphp5),
the extension adapted for PHP 5.6, and ports it to the modern Zend API and
to libteng 5.

| | |
|---|---|
| **PHP** | 8.1 – 8.6, NTS and ZTS (each combination tested in CI) |
| **libteng** | 5.x (tested with [v5.0.13](https://github.com/seznam/teng/releases/tag/v5.0.13)) |
| **Extension version** | 2.0.0 |
| **Platform** | Linux |

## Contents

- [Quick start](#quick-start)
- [Installation](#installation)
- [Configuration](#configuration)
- [API reference](#api-reference)
- [Passing data to templates](#passing-data-to-templates)
- [Error handling](#error-handling)
- [Upgrading from the PHP 5 extension](#upgrading-from-the-php-5-extension)
- [Security](#security)
- [Known limitations](#known-limitations)
- [Development and tests](#development-and-tests)
- [History and credits](#history-and-credits)
- [License](#license)

## Quick start

`templates/hello.html`:

```html
<h1>Hello ${name}!</h1>
<ul>
<?teng frag item?>    <li>${_number + 1}. ${title} – ${numformat(price, 2, ",", " ")} Kč</li>
<?teng endfrag?></ul>
```

`hello.php`:

```php
<?php
$teng = teng_init(__DIR__ . '/templates');

echo teng_page_string($teng, 'hello.html', [
    'name' => 'World',
    'item' => [
        ['title' => 'Book', 'price' => 299.0],
        ['title' => 'Pen',  'price' => 12.5],
    ],
]);
```

Output:

```html
<h1>Hello World!</h1>
<ul>
    <li>1. Book – 299,00 Kč</li>
    <li>2. Pen – 12,50 Kč</li>
</ul>
```

`${...}` escapes the value for the page's content type (HTML by default),
`%{...}` prints it raw. The template language itself (fragments, conditions,
expressions, functions, dictionaries, template inheritance) is libteng's;
see the [Teng repository](https://github.com/seznam/teng) and its
[test templates](https://github.com/seznam/teng/tree/master/tests) for the
syntax. A runnable gallery of examples lives in the companion project
[tengphp-example](../tengphp-example).

## Installation

### 1. Build libteng

libteng 5 is built with Meson and installed as a static library, so it must
be compiled as position independent code to be linked into a PHP extension:

```sh
git clone --branch v5.0.13 https://github.com/seznam/teng.git
meson setup teng/build teng --prefix=/usr/local --buildtype=release -Db_staticpic=true
meson compile -C teng/build
sudo meson install -C teng/build
```

Build dependencies (Debian/Ubuntu): `meson ninja-build flex bison pkg-config
g++ libglib2.0-dev libpcre2-dev`.

### 2a. Install with PIE

[PIE](https://github.com/php/pie), the PHP Installer for Extensions, builds
and installs the extension from source in one step (libteng from step 1 is
still required). PIE itself needs `unzip` (or the PHP `zip` extension) and
`libtool`; on Debian/Ubuntu: `apt-get install unzip libtool`.

```sh
pie install aleslanger/tengphp
pie install aleslanger/tengphp --with-teng=/opt/teng   # libteng in a custom prefix
```

### 2b. Build the extension manually

```sh
phpize
./configure --with-teng            # finds libteng through pkg-config
make
make test
sudo make install
```

If libteng is installed in a non-standard prefix, pass it to configure:
`./configure --with-teng=/opt/teng`.

Enable the extension in `php.ini`:

```ini
extension=teng
```

### Docker

The bundled Dockerfile builds libteng and the extension on top of the
official PHP image and runs the test suite:

```sh
docker build -f docker/Dockerfile --build-arg PHP_VERSION=8.6 -t tengphp:8.6 .
docker build -f docker/Dockerfile --build-arg PHP_VARIANT=zts -t tengphp:8.6-zts .
docker run --rm tengphp:8.6                       # the test suite
```

libteng is built from the v5.0.13 tag, verified against its commit hash.

## Configuration

All settings are `PHP_INI_ALL` and serve as defaults for the corresponding
options of `teng_page_string()`.

| Directive | Default | Meaning |
|---|---|---|
| `teng.template_root` | `""` | Template root used by `teng_init()` without an argument |
| `teng.default_dict` | `""` | Dictionary file (relative to the template root) |
| `teng.default_lang` | `""` | Dictionary language: `dict.txt` + `cs` loads `dict.cs.txt` |
| `teng.default_config` | `""` | Teng configuration file |
| `teng.default_skin` | `""` | Template skin: `page.html` + `mobile` loads `page.mobile.html` |
| `teng.default_content_type` | `text/html` | Content type that drives `${...}` escaping; unknown types are rejected |
| `teng.default_encoding` | `utf-8` | Output encoding |

## API reference

```php
teng_init(?string $template_root = null): Teng|false
teng_release(Teng $teng): bool

teng_create_data_root(array $data = []): TengFragment|false
teng_add_fragment(TengFragment $parent, string $name, array $data = []): TengFragment|false
teng_release_data(TengFragment $root): bool

teng_page_string(Teng $teng, string $template_path,
                 TengFragment|array|null $data = null, ?array $options = null): string|false
teng_page_string_from_string(Teng $teng, string $template,
                 TengFragment|array|null $data = null, ?array $options = null): string|false

teng_dict_lookup(Teng $teng, string $key, ?string $dict = null,
                 ?string $lang = null, ?string $config = null): string|false
teng_list_content_types(): array
```

**`teng_init()`** returns an engine bound to a template root (the
`teng.template_root` setting when omitted). Engines are cached per template
root for the lifetime of the process, so calling it on every request is cheap.

**`teng_page_string()`** renders a template file, **`teng_page_string_from_string()`**
renders template source given as a string. `$data` is either a plain array or
a data tree built with the fragment API. `$options` may contain:

| Option | Meaning |
|---|---|
| `dict` | Dictionary file |
| `lang` | Dictionary language |
| `config` | Teng configuration file |
| `skin` | Template skin (file templates only); must not contain `/` |
| `content_type` | Content type, see `teng_list_content_types()`; also `text/plain` and libteng's short aliases (`html`, `js`, `json`, …) |
| `encoding` | Output encoding |

Options left out fall back to the `teng.default_*` settings.

**`teng_create_data_root()` / `teng_add_fragment()`** build a data tree
incrementally, which is handy when the data come from an iterator or a
database cursor:

```php
$root = teng_create_data_root(['title' => 'Orders']);
foreach ($orders as $order) {
    $o = teng_add_fragment($root, 'order', ['id' => $order->id]);
    foreach ($order->items as $item) {
        teng_add_fragment($o, 'item', ['name' => $item->name, 'qty' => $item->qty]);
    }
}
echo teng_page_string($teng, 'orders.html', $root);
```

**`teng_release()` / `teng_release_data()`** free an engine or a data tree
early. Both are optional; objects are freed automatically when they go out
of scope.

**`teng_dict_lookup()`** returns a dictionary entry, or `false` with a notice
when the key does not exist.

**`teng_list_content_types()`** returns the content types supported by
libteng as `name => description`.

## Passing data to templates

| PHP value | In the template |
|---|---|
| `string` | string |
| `int` | integer |
| `float` | real number |
| `bool`, `null` | string `"1"` / `""` |
| array of arrays | list of fragments (`<?teng frag name?>`) |
| object with `__toString()` | string |

Rules worth knowing:

- Each element of a fragment list must itself be an associative array. A list
  of scalars has to be wrapped: `array_map(fn($t) => ['value' => $t], $tags)`.
- Integer keys inside a fragment are skipped with a notice.
- Numeric strings stay strings, as libteng 5 does not convert them. Cast
  database values in PHP (`(int) $row['qty']`) or use `int()` in the template
  before doing arithmetic.
- Floats are formatted by libteng: `2.0` prints as `2.0`, `0.1234567` as
  `0.123457`. Use `numformat()` or `round()` for presentation.
- Recursive arrays are detected and rejected with a warning, and so is data
  nested deeper than 256 fragments.

## Error handling

| Situation | Result |
|---|---|
| Error in a template (syntax, unknown variable, …) | `E_NOTICE` per error, the page is still rendered |
| Template file missing or unreadable | `E_NOTICE` with the file name, an empty string is returned |
| Released engine or data tree | `E_WARNING` and `false` |
| Argument of a wrong type | `TypeError` |
| NUL byte in a template path, the template root, `dict`, `config` or `skin` | `ValueError` |
| Empty template path | `ValueError` |
| `lang` or `skin` containing `/` or a NUL byte | `ValueError` |
| Unknown `content_type` | `ValueError` (an unknown `teng.default_content_type` is refused by `ini_set()`) |
| Data nested deeper than 256 fragments | `E_WARNING` and `false` |
| Internal libteng exception | `E_WARNING` "Teng failure: …" and `false` |

Template notices have the form
`Teng error (file 'page.html', line 3, column 7) '...'`. In development it is
useful to turn them into exceptions with an error handler; an exception thrown
from the handler stops further reporting and propagates out of the call.

## Upgrading from the PHP 5 extension

The function names and arguments are unchanged. The differences:

- `teng_init()` returns a `Teng` object and `teng_create_data_root()` /
  `teng_add_fragment()` return `TengFragment` objects instead of resources.
  Replace `is_resource()` checks with `instanceof Teng` / `instanceof
  TengFragment`. Both classes are final and cannot be created with `new`,
  cloned or serialized.
- Arguments are type-checked; a wrong type throws `TypeError`.
- Using a released engine or data tree emits a warning and returns `false`.
- PHP `int` and `float` values are passed as numbers, everything else as
  strings. libteng 3 converted numeric strings to numbers, libteng 5 does not,
  so `${a + 1}` needs numeric data.
- Warnings and notices carry the usual `function_name(): ` prefix.
- Template error notices are emitted also when page generation fails.
- Invalid paths throw `ValueError`: NUL bytes in paths, an empty template
  path, and a `lang` or `skin` containing `/` (both become part of a file
  name and must not leave its directory).
- An unknown `content_type` throws `ValueError`; libteng would fall back to
  `text/plain` and print `${...}` unescaped.
- A relative template root is resolved against PHP's working directory
  when `teng_init()` is called.
- A fragment is added to the tree only after its data has been converted
  successfully, so a failed `teng_add_fragment()` leaves nothing behind.
  Consequently, fragments added by user code that runs during the
  conversion (`__toString()`, an error handler) precede the new fragment.
- The `definition` option is still accepted and, as before, ignored.

## Security

Report vulnerabilities privately, see [SECURITY.md](SECURITY.md).

**Templates are code.** Render only templates you trust, from files or
strings you control:

- `<?teng include?>` and `<?teng extends?>` read any file the PHP process
  can read (absolute paths and `..` are not confined to the template root).
- Malformed template source can crash the PHP process inside libteng
  5.0.13's parser, e.g. `<?teng frag?><?teng <??>`.
- Template, dictionary and configuration paths (`$template_path`, `dict`,
  `config`) must never come from user input; a configuration with
  `%enable debug` lets `<?teng debug?>` dump the data and configuration.
  `lang` and `skin` may: they are validated so that they cannot leave the
  template directory.

**Data is safe to come from users:** it is never parsed as template code,
and `${...}` escapes it for the page's content type. Choose the escaping
for the context the value is printed in:

| Context | Use | Note |
|---|---|---|
| HTML text, double-quoted attribute | `text/html` (default) | `'` is **not** escaped: never print into single-quoted or unquoted attributes |
| URL parameter | `${urlescape(x)}` | |
| JavaScript string inside `<script>` | `application/x-javascript` | escapes `'`, `"` and `/` (so `</script>`); not backticks, never print into template literals |
| JavaScript inside a double-quoted HTML attribute | `jshtml` | |
| JSON | `application/json` | |
| raw output | `%{x}` | only for trusted values |

`quoted-string` does not escape `</script>`; do not use it in inline
scripts.

**Resource limits.** libteng runs outside the Zend VM: `max_execution_time`
is checked only after a page is generated, and data trees, compiled
templates and template output live on the C++ heap, outside
`memory_limit`. Expensive templates (large loops, regular expressions,
`"x" ** n` with a large `n` taken from data) and huge data are not stopped
by PHP's limits; bound the input sizes in the application and rely on
process limits (php-fpm `request_terminate_timeout`, cgroups) as well.

**Notices** may contain file paths and template text: keep
`display_errors` off in production.

## Known limitations

- A PHP fatal error raised while the extension runs (`memory_limit`,
  `max_execution_time`) unwinds with `longjmp` and skips C++ destructors; the
  C++ memory held at that moment leaks until the process ends.
- Data trees and cached engines live on the C++ heap, outside
  `memory_limit`. The engine cache (one engine per template root, per process
  or thread) is unbounded, as in the PHP 5 extension.
- Template, dictionary and configuration files are read by libteng itself,
  so `open_basedir` and PHP stream wrappers do not apply to them, and an
  absolute path or `..` is not confined to the template root. See
  [Security](#security).
- Adding a fragment under a name that holds a plain value replaces the value.
- libteng 5.0.13 does not process `%include` in dictionary files.

## Development and tests

Contributions are welcome, see [CONTRIBUTING.md](CONTRIBUTING.md).

After `phpize && ./configure`:

```sh
make test                      # all tests
make test TESTS=tests/012*     # a single test
```

Everything else runs in Docker through `dev.mk` (`phpize` owns the
`Makefile`), so no PHP headers or libteng are needed locally:

| Command | What it does |
|---|---|
| `make -f dev.mk test` | the test suite (`PHP_VERSION=8.4 PHP_VARIANT=zts` to choose the build) |
| `make -f dev.mk valgrind` | the suite under valgrind |
| `make -f dev.mk werror` | build with `-Wall -Wextra -Werror` |
| `make -f dev.mk asan` | build with AddressSanitizer + UBSan and run the suite |
| `make -f dev.mk ci` | the four checks above |
| `make -f dev.mk matrix` | the suite on PHP 8.1 – 8.6, NTS and ZTS |
| `make -f dev.mk lint` | actionlint and shellcheck |
| `make -f dev.mk stub` | regenerate `teng_arginfo.h` from `teng.stub.php` |

GitHub Actions run the same checks (`scripts/ci-check.sh`) on every push
and pull request.

- `tests/0[01]*.phpt` cover the PHP API: data conversion, fragment handles,
  releasing, error reporting, re-entrant error handlers, INI settings.
- `tests/0[23]*_teng_*.phpt` run 337 scenarios ported from libteng's own test
  suite (inheritance, includes, dictionaries, fragments, expressions, regular
  expressions, functions, content types, formatting) through the PHP API.
  Templates are in `tests/teng-fixtures`, cases in `tests/teng-cases`.

The valgrind check skips `032_teng_expr_regex.phpt`: libteng's PCRE2 JIT
code cannot be instrumented by valgrind, which reports it as uninitialised
reads in `???` frames. The test runs in all other checks.

### Releasing

1. Set `PHP_TENG_VERSION` in `php_teng.h` and start `ChangeLog` with the new
   version and `Released: YYYY-MM-DD`.
2. Check with `make -f dev.mk release-check TAG=vX.Y.Z`, commit, then push
   the tag `vX.Y.Z`.
3. The release workflow verifies the tag, runs CI and publishes a GitHub
   release with the ChangeLog entry and `php_teng-X.Y.Z-src.tgz`.

## History and credits

- **Original extension** for PHP 4 and 5: Ondrej Prochazka (Seznam.cz).
- **[tengphp5](https://github.com/aleslanger/tengphp5)**: the extension
  adapted for PHP 5.6 by co-author Aleš Langer
  ([@aleslanger](https://github.com/aleslanger)), 2017.
- **tengphp 2.0**: port of tengphp5 to PHP 8.1+ and libteng 5 by Aleš Langer.

Authors: Ondrej Prochazka (original author), Aleš Langer (co-author).

## License

The extension is distributed under the
[PHP License, version 4](https://www.php.net/license/), the Modified BSD
License (SPDX `BSD-3-Clause`), see [LICENSE](LICENSE). The original
extension was released under the PHP License, version 2.02, whose section 4
allows its use under any later version of the license.

libteng is © Seznam.cz, a.s., and is licensed under the
[GNU LGPL 2.1 or later](https://github.com/seznam/teng/blob/master/COPYING);
the test fixtures in `tests/teng-fixtures` are taken from libteng and keep
its license.
