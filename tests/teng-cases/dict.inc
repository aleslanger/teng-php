<?php
// Ported from teng-lib/tests/dict.cc.
$htmlKey = ['a' => 'html_value'];
$helloKeys = ['a' => 'hello_world', 'b' => 'hello_world_missing'];
$escaped = '&amp;&lt;b&gt;some &lt;i&gt;HTML&lt;/i&gt; text&lt;/b&gt;&amp;';
$raw = '&<b>some <i>HTML</i> text</b>&';
$noEscape = ['config' => 'teng.no-print-escape.conf'];

return [
    [
        'name' => 'regular dict lookup is escaped',
        'source' => 'dict.cc:52',
        'template' => '#{html_value}',
        'data' => $htmlKey,
        'expect' => $escaped,
    ],
    [
        'name' => 'dict lookup with raw print',
        'source' => 'dict.cc:64',
        'template' => '%{#html_value}',
        'data' => $htmlKey,
        'expect' => $raw,
    ],
    [
        'name' => 'dict lookup with escaping print',
        'source' => 'dict.cc:76',
        'template' => '${#html_value}',
        'data' => $htmlKey,
        'expect' => $escaped,
    ],
    [
        'name' => 'variable dict lookup with raw print',
        'source' => 'dict.cc:88',
        'template' => '%{@a}',
        'data' => $htmlKey,
        'expect' => $raw,
    ],
    [
        'name' => 'variable dict lookup with escaping print',
        'source' => 'dict.cc:100',
        'template' => '${@a}',
        'data' => $htmlKey,
        'expect' => $escaped,
    ],
    [
        'name' => 'regular dict lookup with print escaping disabled',
        'source' => 'dict.cc:123',
        'template' => '#{html_value}',
        'data' => $htmlKey,
        'options' => $noEscape,
        'expect' => $raw,
    ],
    [
        'name' => 'raw print is plain text with print escaping disabled',
        'source' => 'dict.cc:135',
        'template' => '%{#html_value}',
        'data' => $htmlKey,
        'options' => $noEscape,
        'expect' => '%{#html_value}',
    ],
    [
        'name' => 'escaping print is raw with print escaping disabled',
        'source' => 'dict.cc:147',
        'template' => '${#html_value}',
        'data' => $htmlKey,
        'options' => $noEscape,
        'expect' => $raw,
    ],
    [
        'name' => 'regular lookup without language',
        'source' => 'dict.cc:194',
        'template' => '#{hello_world}',
        'data' => $helloKeys,
        'expect' => 'hello world',
    ],
    [
        'name' => 'missing key without language is replaced by key name',
        'source' => 'dict.cc:218',
        'template' => '${#hello_world_missing}',
        'data' => $helloKeys,
        'expect' => 'hello_world_missing',
        'notice' => 'Dictionary item \'hello_world_missing\' was not found',
    ],
    [
        'name' => 'variable lookup of missing key without language',
        'source' => 'dict.cc:247',
        'template' => '${@b}',
        'data' => $helloKeys,
        'expect' => 'hello_world_missing',
    ],
    [
        'name' => 'regular lookup in English dictionary',
        'source' => 'dict.cc:275',
        'template' => '#{hello_world}',
        'data' => $helloKeys,
        'options' => ['lang' => 'en'],
        'expect' => 'Hello world!',
    ],
    [
        'name' => 'missing key in English dictionary',
        'source' => 'dict.cc:299',
        'template' => '${#hello_world_missing}',
        'data' => $helloKeys,
        'options' => ['lang' => 'en'],
        'expect' => 'hello_world_missing',
    ],
    [
        'name' => 'regular lookup in Czech dictionary',
        'source' => 'dict.cc:351',
        'template' => '#{hello_world}',
        'data' => $helloKeys,
        'options' => ['lang' => 'cs'],
        'expect' => 'Ahoj svete!',
    ],
    [
        'name' => 'variable lookup in Czech dictionary',
        'source' => 'dict.cc:392',
        'template' => '${@a}',
        'data' => $helloKeys,
        'options' => ['lang' => 'cs'],
        'expect' => 'Ahoj svete!',
    ],
    [
        'name' => 'regular lookup of missing key',
        'source' => 'dict.cc:430',
        'template' => '#{hello_world_missing}',
        'data' => [],
        'expect' => 'hello_world_missing',
    ],
    [
        'name' => 'missing key guarded by dictexist() in if',
        'source' => 'dict.cc:447',
        'template' => '<?teng if dictexist(\'hello_world_missing\')?>'
            . '#{hello_world_missing}'
            . '<?teng else?>fallback<?teng endif?>',
        'data' => [],
        'expect' => 'fallback',
    ],
    [
        'name' => 'missing key guarded by dictexist() in ternary',
        'source' => 'dict.cc:461',
        'template' => '${dictexist(\'hello_world_missing\')'
            . ' ? #hello_world_missing: \'fallback\'}',
        'data' => [],
        'expect' => 'fallback',
    ],
    [
        'name' => 'existing key guarded by dictexist()',
        'source' => 'dict.cc:474',
        'template' => '<?teng if dictexist(\'hello_world\')?>'
            . '#{hello_world}'
            . '<?teng else?>fallback<?teng endif?>',
        'data' => [],
        'expect' => 'hello world',
    ],
    [
        'name' => 'dictionary item with nested item is expanded',
        'source' => 'dict.cc:497',
        'template' => '#{text_version}',
        'data' => [],
        'expect' => 'version is 1.1.1!',
    ],
];
