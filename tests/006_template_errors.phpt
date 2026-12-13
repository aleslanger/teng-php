--TEST--
teng: template errors are reported as notices with file, line and column
--EXTENSIONS--
teng
--FILE--
<?php
$teng = teng_init(__DIR__ . '/fixtures');
$out = teng_page_string($teng, 'broken.html');
var_dump(is_string($out));
$out = teng_page_string($teng, 'does-not-exist.html');
var_dump($out);
?>
--EXPECTF--
Notice: teng_page_string(): Teng error (file 'broken.html', line 2, column 2) 'Runtime: Variable '.missing_var' is undefined%s'. in %s on line %d
bool(true)

Notice: teng_page_string(): Teng error 'Error reading file 'does-not-exist.html'%s'. in %s on line %d
string(0) ""
