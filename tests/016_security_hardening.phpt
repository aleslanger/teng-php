--TEST--
teng: content type, skin, data depth and template root hardening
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
$dir = sys_get_temp_dir() . '/teng016_' . getmypid();
mkdir("$dir/root/tpl", 0777, true);
file_put_contents("$dir/root/tpl/page.html", 'PAGE');
file_put_contents("$dir/outside.html", 'LEAK');
$teng = teng_init("$dir/root/tpl");
$xss = ['x' => '<b>'];

echo "--- an unknown content type must not disable escaping\n";
attempt(fn() => teng_page_string_from_string($teng, '${x}', $xss, ['content_type' => 'bogus']));
attempt(fn() => teng_page_string_from_string($teng, '${x}', $xss, ['content_type' => '']));
attempt(fn() => teng_page_string_from_string($teng, '${x}', $xss,
    ['content_type' => 'text/html; charset=utf-8']));
attempt(fn() => teng_page_string_from_string($teng, '${x}', $xss, ['content_type' => "text/html\0"]));
attempt(fn() => teng_page_string_from_string($teng, '${x}', $xss, ['content_type' => 'TEXT/HTML']));
attempt(fn() => teng_page_string_from_string($teng, '${x}', $xss, ['content_type' => 'html']));
attempt(fn() => teng_page_string_from_string($teng, '${x}', $xss, ['content_type' => 'text/plain']));
var_dump(ini_set('teng.default_content_type', 'bogus'));
var_dump(ini_get('teng.default_content_type'));
var_dump(ini_set('teng.default_content_type', 'application/json'));
var_dump(ini_set('teng.default_content_type', 'text/html'));

echo "--- skin must not leave the template directory\n";
attempt(fn() => teng_page_string($teng, 'page.html', [],
    ['skin' => '/' . str_repeat('../', 4) . 'outside']));
attempt(fn() => teng_page_string($teng, 'page.html', [], ['skin' => "m\0"]));

echo "--- deeply nested data is rejected instead of exhausting the stack\n";
$deep = [];
for ($i = 0; $i < 300; $i++) $deep = ['f' => [$deep]];
attempt(fn() => teng_create_data_root($deep));
attempt(fn() => teng_page_string_from_string($teng, 'x', $deep));
$ok = [];
for ($i = 0; $i < 200; $i++) $ok = ['f' => [$ok]];
attempt(fn() => teng_page_string_from_string($teng, 'ok', $ok));

echo "--- a relative template root follows PHP's working directory\n";
chdir("$dir/root");
attempt(fn() => teng_page_string(teng_init('tpl'), 'page.html'));
?>
--CLEAN--
<?php
$dir = sys_get_temp_dir() . '/teng016_' . getmypid();
@unlink("$dir/root/tpl/page.html");
@unlink("$dir/outside.html");
@rmdir("$dir/root/tpl");
@rmdir("$dir/root");
@rmdir($dir);
?>
--EXPECTF--
--- an unknown content type must not disable escaping
ValueError: teng_page_string_from_string(): Argument #4 ($options) option "content_type" must be a content type supported by Teng
ValueError: teng_page_string_from_string(): Argument #4 ($options) option "content_type" must be a content type supported by Teng
ValueError: teng_page_string_from_string(): Argument #4 ($options) option "content_type" must be a content type supported by Teng
ValueError: teng_page_string_from_string(): Argument #4 ($options) option "content_type" must be a content type supported by Teng
string(9) "&lt;b&gt;"
string(9) "&lt;b&gt;"
string(3) "<b>"
bool(false)
string(9) "text/html"
string(9) "text/html"
string(16) "application/json"
--- skin must not leave the template directory
ValueError: teng_page_string(): Argument #4 ($options) option "skin" must not contain "/" or null bytes
ValueError: teng_page_string(): Argument #4 ($options) option "skin" must not contain "/" or null bytes
--- deeply nested data is rejected instead of exhausting the stack

Warning: teng_create_data_root(): Data nested deeper than 256 levels, aborting. in %s on line %d
bool(false)

Warning: teng_page_string_from_string(): Data nested deeper than 256 levels, aborting. in %s on line %d
bool(false)
string(2) "ok"
--- a relative template root follows PHP's working directory
string(4) "PAGE"
