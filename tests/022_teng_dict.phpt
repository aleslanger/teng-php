--TEST--
teng library scenarios: dict (ported from libteng tests)
--EXTENSIONS--
teng
--FILE--
<?php
require __DIR__ . '/teng_cases_runner.inc';
teng_run_cases(__DIR__ . '/teng-cases/dict.inc');
?>
--EXPECTF--
%d cases, 0 failed
