--TEST--
teng library scenarios: frag (ported from libteng tests)
--EXTENSIONS--
teng
--FILE--
<?php
require __DIR__ . '/teng_cases_runner.inc';
teng_run_cases(__DIR__ . '/teng-cases/frag.inc');
?>
--EXPECTF--
%d cases, 0 failed
