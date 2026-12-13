--TEST--
teng: released engines and data trees cannot be used anymore
--EXTENSIONS--
teng
--FILE--
<?php
$teng = teng_init();
$root = teng_create_data_root(['a' => 'A']);
$child = teng_add_fragment($root, 'f', ['b' => 'B']);

var_dump(teng_release_data($child));
var_dump(teng_release_data($root));
var_dump(teng_add_fragment($child, 'g'));
var_dump(teng_add_fragment($root, 'g'));
var_dump(teng_page_string_from_string($teng, 'x', $root));
var_dump(teng_release_data($root));

var_dump(teng_page_string_from_string($teng, 'x', $child));

var_dump(teng_release($teng));
var_dump(teng_page_string_from_string($teng, 'x'));
var_dump(teng_release($teng));

// a fresh teng_init() still works after releasing a handle to the same root
var_dump(teng_page_string_from_string(teng_init(), 'ok'));
?>
--EXPECTF--
Warning: teng_release_data(): Not a data root resource. in %s on line %d
bool(false)
bool(true)

Warning: teng_add_fragment(): Data tree has been released in %s on line %d
bool(false)

Warning: teng_add_fragment(): Data tree has been released in %s on line %d
bool(false)

Warning: teng_page_string_from_string(): Data tree has been released in %s on line %d
bool(false)

Warning: teng_release_data(): Data tree has been released in %s on line %d
bool(false)

Warning: teng_page_string_from_string(): Data tree has been released in %s on line %d
bool(false)
bool(true)

Warning: teng_page_string_from_string(): Teng engine has been released in %s on line %d
bool(false)

Warning: teng_release(): Teng engine has been released in %s on line %d
bool(false)
string(2) "ok"
