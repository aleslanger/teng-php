# Security policy

## Supported versions

| Version | Supported |
|---------|-----------|
| 2.x     | yes       |
| 1.x (PHP 5, tengphp5) | no |

## Reporting a vulnerability

Please do **not** open a public issue for a security problem.

Report it privately through GitHub:
[Security → Report a vulnerability](https://github.com/aleslanger/teng-php/security/advisories/new).
Include the PHP version (NTS/ZTS), the libteng version, a minimal PHP snippet
and the observed result (crash, wrong escaping, file read, ...).

You can expect a first reply within 7 days. Fixed issues are published as a
GitHub security advisory together with a new release.

## Scope

What counts as a vulnerability in this extension, and what is a documented
limitation, is described in [THREAT-MODEL.md](THREAT-MODEL.md) and in the
[Security](README.md#security) section of the README. In short:

- In scope: memory safety bugs, crashes or wrong escaping caused by template
  **data** (the `$data` array) or by the `lang` and `skin` options.
- Out of scope: behaviour that needs attacker-controlled template source,
  template paths, `dict` or `config` (templates are code), and resource
  exhaustion inside libteng.

Bugs in libteng itself belong to the upstream project
[seznam/teng](https://github.com/seznam/teng); if unsure, report here and we
will forward it.
