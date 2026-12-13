# Contributing

Thanks for your interest in tengphp. Bug reports, fixes and improvements are
welcome.

## Reporting bugs

Open an [issue](https://github.com/aleslanger/teng-php/issues/new/choose) with
the PHP version (NTS/ZTS), the libteng version, a minimal PHP snippet and the
expected and actual output. Security problems: see [SECURITY.md](SECURITY.md).

## Development

Everything builds and runs in Docker; no local PHP or libteng is needed.

```sh
make -f dev.mk test       # build the image and run the .phpt suite
make -f dev.mk valgrind   # memory checks
make -f dev.mk asan       # AddressSanitizer + UBSan build
make -f dev.mk werror     # -Wall -Wextra -Werror
make -f dev.mk matrix     # PHP 8.1-8.6, NTS and ZTS
make -f dev.mk lint       # actionlint + shellcheck
```

`PHP_VERSION=8.4 PHP_VARIANT=zts make -f dev.mk test` picks one combination.
After changing `teng.stub.php`, regenerate the arginfo with
`make -f dev.mk stub` and commit `teng_arginfo.h`.

## Pull requests

- One topic per pull request; add a `.phpt` test under `tests/` for every
  bug fix or new behaviour.
- `make -f dev.mk ci` must pass (tests, valgrind, -Werror, ASan).
- Follow the style of the surrounding code (C++17, Zend API conventions).
- Commit messages: `<type>: <description>`, where type is one of
  `feat`, `fix`, `refactor`, `docs`, `test`, `chore`, `perf`, `ci`.
- Add a line to `ChangeLog` for user-visible changes.

By contributing you agree that your contribution is licensed under the
project's license (PHP License 4.0 / BSD-3-Clause, see [LICENSE](LICENSE)).
