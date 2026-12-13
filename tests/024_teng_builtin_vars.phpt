--TEST--
teng library scenarios: builtin-vars (ported from libteng tests)
--EXTENSIONS--
teng
--FILE--
<?php
require __DIR__ . '/teng_cases_runner.inc';
teng_run_cases(__DIR__ . '/teng-cases/builtin-vars.inc');
?>
--EXPECTF--
%d cases, 0 failed
