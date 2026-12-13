--TEST--
teng: page from string with nested arrays mapped to fragment lists
--EXTENSIONS--
teng
--FILE--
<?php
$teng = teng_init();
$data = [
    'title' => 'T',
    'row' => [
        ['name' => 'a', 'cell' => [['value' => 1], ['value' => 2]]],
        ['name' => 'b'],
    ],
];
$tpl = '${title}|<?teng frag row?>${name}:<?teng frag cell?>[${value}]'
     . '<?teng endfrag?>;<?teng endfrag?>';
var_dump(teng_page_string_from_string($teng, $tpl, $data));
var_dump(teng_page_string_from_string($teng, 'static'));
var_dump(teng_page_string_from_string($teng, 'n=${a}', null));
// the caller's array must not be modified by the conversion
$scalars = ['i' => 42, 'f' => 1.5, 't' => true, 'n' => null];
var_dump(teng_page_string_from_string($teng, '${i},${f},${t},${n}.', $scalars));
var_dump($scalars['i']);
?>
--EXPECTF--
string(14) "T|a:[1][2];b:;"
string(6) "static"

Notice: teng_page_string_from_string(): Teng error '%s'. in %s on line %d
string(%d) "n=%s"
string(10) "42,1.5,1,."
int(42)
