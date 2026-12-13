--TEST--
teng: rejected inputs (lang, empty path, NUL in root) and failed fragments
--EXTENSIONS--
teng
--FILE--
<?php
$dir = sys_get_temp_dir() . '/teng014_' . getmypid();
mkdir("$dir/root/d", 0777, true);
file_put_contents("$dir/root/d/dict.txt", "k\tbase\n");
file_put_contents("$dir/root/d/dict.cs.txt", "k\tcesky\n");
file_put_contents("$dir/secret.txt", "k\tSECRET\n");
$teng = teng_init("$dir/root");

function attempt(callable $fn): void {
    try {
        var_dump($fn());
    } catch (Throwable $e) {
        echo get_class($e), ': ', $e->getMessage(), "\n";
    }
}

echo "--- lang must not leave the dictionary directory\n";
attempt(fn() => teng_dict_lookup($teng, 'k', 'd/dict.txt', '/../../../secret'));
attempt(fn() => teng_dict_lookup($teng, 'k', 'd/dict.txt', "cs\0x"));
attempt(fn() => teng_page_string_from_string($teng, '#{k}', [],
    ['dict' => 'd/dict.txt', 'lang' => '/../../../secret']));
attempt(fn() => teng_page_string_from_string($teng, '#{k}', [],
    ['dict' => 'd/dict.txt', 'lang' => "cs\0x"]));
attempt(fn() => teng_dict_lookup($teng, 'k', 'd/dict.txt', 'cs'));
attempt(fn() => teng_page_string_from_string($teng, '#{k}', [],
    ['dict' => 'd/dict.txt', 'lang' => 'cs']));

echo "--- empty template path\n";
attempt(fn() => teng_page_string($teng, ''));
attempt(fn() => teng_page_string_from_string($teng, ''));

echo "--- NUL in the template root\n";
attempt(fn() => teng_init("$dir/root\0x"));

echo "--- a failed teng_add_fragment leaves no empty fragment behind\n";
class Thrower {
    public function __toString(): string { throw new RuntimeException('boom'); }
}
$root = teng_create_data_root();
attempt(fn() => teng_add_fragment($root, 'x', ['list' => ['scalar']]));
attempt(fn() => teng_add_fragment($root, 'x', ['v' => new Thrower()]));
attempt(fn() => teng_page_string_from_string($teng,
    '[<?teng frag x?>row<?teng endfrag?>]', $root));
teng_add_fragment($root, 'x', ['v' => 'ok']);
attempt(fn() => teng_page_string_from_string($teng,
    '[<?teng frag x?>${v}/${_count}<?teng endfrag?>]', $root));
?>
--CLEAN--
<?php
$dir = sys_get_temp_dir() . '/teng014_' . getmypid();
@unlink("$dir/root/d/dict.txt");
@unlink("$dir/root/d/dict.cs.txt");
@unlink("$dir/secret.txt");
@rmdir("$dir/root/d");
@rmdir("$dir/root");
@rmdir($dir);
?>
--EXPECTF--
--- lang must not leave the dictionary directory
ValueError: teng_dict_lookup(): Argument #4 ($lang) must not contain "/" or null bytes
ValueError: teng_dict_lookup(): Argument #4 ($lang) must not contain "/" or null bytes
ValueError: teng_page_string_from_string(): Argument #4 ($options) option "lang" must not contain "/" or null bytes
ValueError: teng_page_string_from_string(): Argument #4 ($options) option "lang" must not contain "/" or null bytes
string(5) "cesky"
string(5) "cesky"
--- empty template path
ValueError: teng_page_string(): Argument #2 ($template_path) cannot be empty
string(0) ""
--- NUL in the template root
ValueError: teng_init(): Argument #1 ($template_root) must not contain any null bytes
--- a failed teng_add_fragment leaves no empty fragment behind

Warning: teng_add_fragment(): Cannot initialize fragment from value other than array. in %s on line %d
bool(false)
RuntimeException: boom
string(2) "[]"
string(6) "[ok/1]"
