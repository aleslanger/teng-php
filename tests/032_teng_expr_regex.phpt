--TEST--
teng library scenarios: expr-regex (ported from libteng tests)
--EXTENSIONS--
teng
--FILE--
<?php
require __DIR__ . '/teng_cases_runner.inc';
teng_run_cases(__DIR__ . '/teng-cases/expr-regex.inc');
?>
--EXPECTF--
%d cases, 0 failed
