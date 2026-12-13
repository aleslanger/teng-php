--TEST--
teng: extension exposes its functions and final, non-constructible classes
--EXTENSIONS--
teng
--FILE--
<?php
foreach (['teng_init', 'teng_release', 'teng_create_data_root',
          'teng_release_data', 'teng_add_fragment', 'teng_page_string',
          'teng_page_string_from_string', 'teng_dict_lookup',
          'teng_list_content_types'] as $f) {
    var_dump(function_exists($f));
}
foreach (['Teng', 'TengFragment'] as $class) {
    $rc = new ReflectionClass($class);
    var_dump($rc->isFinal());
    try {
        new $class();
    } catch (Error $e) {
        echo get_class($e), ': ', $e->getMessage(), "\n";
    }
}
?>
--EXPECT--
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
Error: Cannot directly construct Teng, use teng_init() instead
bool(true)
Error: Cannot directly construct TengFragment, use teng_create_data_root() instead
