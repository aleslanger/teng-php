--TEST--
teng: failure paths of the PHP API
--EXTENSIONS--
teng
--FILE--
<?php
function attempt(callable $fn): void {
    try {
        var_dump($fn());
    } catch (Throwable $e) {
        echo get_class($e), ': ', $e->getMessage(), "\n";
    }
}
$teng = teng_init();

echo "--- classes cannot be instantiated directly\n";
attempt(fn() => new Teng());
attempt(fn() => new TengFragment());

echo "--- a nested fragment is not a valid data root\n";
$root = teng_create_data_root();
$child = teng_add_fragment($root, 'x', ['a' => 'A']);
attempt(fn() => teng_page_string_from_string($teng, '${a}', $child));
attempt(fn() => teng_release_data($child));

echo "--- NUL bytes in path options\n";
foreach (['dict', 'config', 'skin'] as $option) {
    attempt(fn() => teng_page_string($teng, 'page.html', [], [$option => "a\0b"]));
}

echo "--- an exception thrown while the page data is converted\n";
class Thrower {
    public function __toString(): string { throw new RuntimeException('boom'); }
}
attempt(fn() => teng_page_string_from_string($teng, '${v}', ['v' => new Thrower()]));

echo "--- the engine released from user code during conversion\n";
class ReleaseEngine {
    public function __construct(private Teng $teng) {}
    public function __toString(): string {
        var_dump(teng_release($this->teng));
        return 'V';
    }
}
$engine = teng_init();
attempt(fn() => teng_page_string_from_string($engine, '[${v}]', ['v' => new ReleaseEngine($engine)]));
attempt(fn() => teng_page_string_from_string($engine, '[${v}]', ['v' => 'x']));

echo "--- an option that is not a string\n";
attempt(fn() => teng_page_string_from_string($teng, 'x', [], ['content_type' => []]));
?>
--EXPECTF--
--- classes cannot be instantiated directly
Error: Cannot directly construct Teng, use teng_init() instead
Error: Cannot directly construct TengFragment, use teng_create_data_root() instead
--- a nested fragment is not a valid data root

Warning: teng_page_string_from_string(): Data argument is not a root resource in %s on line %d
bool(false)

Warning: teng_release_data(): Not a data root resource. in %s on line %d
bool(false)
--- NUL bytes in path options
ValueError: teng_page_string(): Argument #4 ($options) option "dict" must not contain any null bytes
ValueError: teng_page_string(): Argument #4 ($options) option "config" must not contain any null bytes
ValueError: teng_page_string(): Argument #4 ($options) option "skin" must not contain "/" or null bytes
--- an exception thrown while the page data is converted
RuntimeException: boom
--- the engine released from user code during conversion
bool(true)
string(3) "[V]"

Warning: teng_page_string_from_string(): Teng engine has been released in %s on line %d
bool(false)
--- an option that is not a string

Warning: Array to string conversion in %s on line %d
ValueError: teng_page_string_from_string(): Argument #4 ($options) option "content_type" must be a content type supported by Teng
