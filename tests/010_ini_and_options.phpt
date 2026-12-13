--TEST--
teng: ini defaults and per-call options (dict, lang)
--EXTENSIONS--
teng
--FILE--
<?php
ini_set('teng.template_root', __DIR__ . '/fixtures');
$teng = teng_init();
echo teng_page_string($teng, 'hello.html', ['fragment' => [['variable' => 'ini']]]);

echo teng_page_string_from_string($teng, '#{greeting}', null, ['dict' => 'dict.txt']), "\n";
echo teng_page_string_from_string($teng, '#{greeting}', null,
    ['dict' => 'dict.txt', 'lang' => 'cs']), "\n";
echo teng_page_string_from_string($teng, '${a}', ['a' => '<b>'],
    ['content_type' => 'text/plain']), "\n";
echo teng_page_string_from_string($teng, '${a}', ['a' => '<b>']), "\n";
?>
--EXPECT--
<h1>ini</h1>

hello world
ahoj svete
<b>
&lt;b&gt;
