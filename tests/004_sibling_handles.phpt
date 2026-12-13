--TEST--
teng: fragment handles stay valid when siblings are added later
--EXTENSIONS--
teng
--FILE--
<?php
$teng = teng_init(__DIR__ . '/fixtures');
$root = teng_create_data_root();
$rows = [];
for ($i = 0; $i < 50; $i++) {
    $rows[] = teng_add_fragment($root, 'row', ['name' => "r$i"]);
}
// add children to the first rows after the list has grown (vector reallocated)
teng_add_fragment($rows[0], 'cell', ['value' => 'x']);
teng_add_fragment($rows[0], 'cell', ['value' => 'y']);
teng_add_fragment($rows[1], 'cell', ['value' => 'z']);
$out = teng_page_string($teng, 'rows.html', $root);
echo substr($out, 0, 21), "\n";
var_dump(substr_count($out, ';'));
?>
--EXPECT--
r0:[x][y];r1:[z];r2:;
int(50)
