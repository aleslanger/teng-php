--TEST--
teng: data conversion skips numeric keys, rejects recursion and bad lists
--EXTENSIONS--
teng
--FILE--
<?php
$teng = teng_init();
var_dump(teng_page_string_from_string($teng, '${a}', ['a' => 'A', 5 => 'x']));

$r = ['x' => 1];
$r['self'] = [&$r];
var_dump(teng_create_data_root($r));

var_dump(teng_create_data_root(['list' => ['not-an-array']]));

try {
    teng_create_data_root(['o' => new stdClass()]);
} catch (Error $e) {
    echo get_class($e), ': ', $e->getMessage(), "\n";
}

class S { function __toString(): string { return 'str'; } }
var_dump(teng_page_string_from_string($teng, '${o}', ['o' => new S()]));
?>
--EXPECTF--
Notice: teng_page_string_from_string(): Non-associative element '5' in fragment definition, skipping. in %s on line %d
string(1) "A"

Warning: teng_create_data_root(): Recursion found in data tree, aborting. in %s on line %d
bool(false)

Warning: teng_create_data_root(): Cannot initialize fragment from value other than array. in %s on line %d
bool(false)
Error: Object of class stdClass could not be converted to string
string(3) "str"
