--TEST--
teng: user code running during data conversion cannot corrupt the data tree
--EXTENSIONS--
teng
--FILE--
<?php
class AddSiblings {
    public function __construct(private TengFragment $root) {}
    public function __toString(): string {
        for ($i = 0; $i < 50; $i++) {
            teng_add_fragment($this->root, 'x', ['k' => "s$i", 'k2' => '-']);
        }
        return 'K';
    }
}
class ReleaseTree {
    public function __construct(private TengFragment $root) {}
    public function __toString(): string {
        var_dump(teng_release_data($this->root));
        return 'K';
    }
}
$teng = teng_init();

// siblings added from __toString while the first fragment is being filled;
// the fragment joins the tree when complete, i.e. after them
$root = teng_create_data_root();
$first = teng_add_fragment($root, 'x', ['k' => new AddSiblings($root), 'k2' => 'v']);
teng_add_fragment($first, 'y', ['z' => 'Z']);
$out = teng_page_string_from_string($teng,
    '<?teng frag x?>${k}|${k2}<?teng frag y?>${z}<?teng endfrag?>;<?teng endfrag?>', $root);
echo substr($out, 0, 25), "\n", substr($out, -11), "\n";
var_dump(substr_count($out, ';'));

// the tree is released from __toString while a child is being filled
$root = teng_create_data_root();
var_dump(teng_add_fragment($root, 'x', ['k' => new ReleaseTree($root)]));

// the list being converted is modified (through a PHP reference) from
// __toString of one of its own rows
class Grow {
    public function __construct(private array &$list) {}
    public function __toString(): string {
        for ($i = 0; $i < 1000; $i++) { $this->list[] = ['v' => "n$i"]; }
        return 'G';
    }
}
$inner = [['v' => 'a'], ['v' => 'b', 'g' => '-']];
$data = ['l' => &$inner];
$inner[0]['g'] = new Grow($inner);
var_dump(teng_page_string_from_string($teng,
    '<?teng frag l?>${v}${g}<?teng endfrag?>', $data));
var_dump(count($inner));
?>
--EXPECTF--
s0|-;s1|-;s2|-;s3|-;s4|-;
s49|-;K|vZ;
int(51)
bool(true)

Warning: teng_add_fragment(): Data tree has been released in %s on line %d
bool(false)
string(4) "aGb-"
int(1002)
