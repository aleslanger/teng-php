--TEST--
teng library scenarios: library fixtures rendered as template files
--EXTENSIONS--
teng
--FILE--
<?php
require __DIR__ . '/teng_cases_runner.inc';
teng_run_cases(__DIR__ . '/teng-cases/files.inc');
?>
--EXPECTF--
%d cases, 0 failed
