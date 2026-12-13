--TEST--
teng: an exception thrown from the error handler stops processing
--EXTENSIONS--
teng
--FILE--
<?php
set_error_handler(function (int $no, string $msg) { throw new ErrorException($msg, 0, $no); });
$teng = teng_init();
$calls = [
    'numeric key'    => fn() => teng_create_data_root([5 => 'x', 'a' => 'b']),
    'template error' => fn() => teng_page_string_from_string($teng, '${missing}'),
    'null byte path' => fn() => teng_page_string($teng, "a.html\0../x"),
    'null byte dict' => fn() => teng_dict_lookup($teng, 'k', "d.txt\0x"),
];
foreach ($calls as $label => $call) {
    try {
        var_dump($call());
    } catch (Throwable $e) {
        echo "$label: ", get_class($e), ': ', $e->getMessage(), "\n";
    }
}
?>
--EXPECT--
numeric key: ErrorException: teng_create_data_root(): Non-associative element '5' in fragment definition, skipping.
template error: ErrorException: teng_page_string_from_string(): Teng error 'Runtime: Variable '.missing' is undefined [open_frags=., iteration=0/1]'.
null byte path: ValueError: teng_page_string(): Argument #2 ($template_path) must not contain any null bytes
null byte dict: ValueError: teng_dict_lookup(): Argument #3 ($dict) must not contain any null bytes
