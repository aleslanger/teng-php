--TEST--
teng: argument types, content types, clone and serialization
--EXTENSIONS--
teng
--FILE--
<?php
$teng = teng_init();
$root = teng_create_data_root();

$calls = [
    fn() => teng_page_string_from_string($teng, 'x', 'string'),
    fn() => teng_page_string_from_string($teng, 'x', $teng),
    fn() => teng_page_string('not-teng', 'x'),
    fn() => teng_add_fragment($teng, 'x'),
    fn() => teng_init([]),
    fn() => clone $teng,
    fn() => clone $root,
    fn() => serialize($teng),
    fn() => serialize($root),
];
foreach ($calls as $call) {
    try {
        $call();
        echo "no error\n";
    } catch (Throwable $e) {
        echo get_class($e), ': ', $e->getMessage(), "\n";
    }
}

$types = teng_list_content_types();
var_dump(is_array($types), isset($types['text/html']), is_string($types['text/html']));
?>
--EXPECT--
TypeError: teng_page_string_from_string(): Argument #3 ($data) must be of type TengFragment|array|null, string given
TypeError: teng_page_string_from_string(): Argument #3 ($data) must be of type TengFragment|array|null, Teng given
TypeError: teng_page_string(): Argument #1 ($teng) must be of type Teng, string given
TypeError: teng_add_fragment(): Argument #1 ($parent) must be of type TengFragment, Teng given
TypeError: teng_init(): Argument #1 ($template_root) must be of type ?string, array given
Error: Trying to clone an uncloneable object of class Teng
Error: Trying to clone an uncloneable object of class TengFragment
Exception: Serialization of 'Teng' is not allowed
Exception: Serialization of 'TengFragment' is not allowed
bool(true)
bool(true)
bool(true)
