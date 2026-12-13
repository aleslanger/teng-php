--TEST--
teng: README example renders a fragment from a data root
--EXTENSIONS--
teng
--FILE--
<?php
$teng = teng_init(__DIR__ . '/fixtures');
var_dump($teng instanceof Teng);
$data = teng_create_data_root();
var_dump($data instanceof TengFragment);
$frag = teng_add_fragment($data, 'fragment', ['variable' => 'Hello World!']);
var_dump($frag instanceof TengFragment);
echo teng_page_string($teng, 'hello.html', $data,
    ['content_type' => 'text/html', 'encoding' => 'utf-8']);
var_dump(teng_release_data($data));
var_dump(teng_release($teng));
?>
--EXPECT--
bool(true)
bool(true)
bool(true)
<h1>Hello World!</h1>

bool(true)
bool(true)
