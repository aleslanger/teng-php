<?php
// Ported from teng-lib/tests/incl.cc.
$errorLine = "here is missing variable before include "
    . "undefined;some\nundefined\ntext\n;"
    . "and here, after the include undefined;";

return [
    [
        'name' => 'include of empty file renders nothing',
        'source' => 'incl.cc:49',
        'template' => '<?teng include file=\'empty.txt\'?>',
        'data' => [],
        'expect' => '',
    ],
    [
        'name' => 'include of text.txt without data',
        'source' => 'incl.cc:65',
        'template' => '<?teng include file=\'text.txt\'?>',
        'data' => [],
        'expect' => "some text undefined\n",
        'notice' => 'Variable \'.var\' is undefined',
    ],
    [
        'name' => 'include of text.txt with variable defined',
        'source' => 'incl.cc:82',
        'template' => '<?teng include file=\'text.txt\'?>',
        'data' => ['var' => '(var)'],
        'expect' => "some text (var)\n",
    ],
    [
        'name' => 'include with ignored extra options',
        'source' => 'incl.cc:99',
        'template' => '<?teng include file=\'text.txt\' some=\'ignored\'?>',
        'data' => ['var' => '(var)'],
        'expect' => "some text (var)\n",
    ],
    [
        'name' => 'include of empty file in fragment without data',
        'source' => 'incl.cc:123',
        'template' => '<?teng frag sample?>{'
            . '<?teng include file=\'empty.txt\'?>'
            . '}<?teng endfrag?>',
        'data' => [],
        'expect' => '',
    ],
    [
        'name' => 'include of empty file in one fragment',
        'source' => 'incl.cc:135',
        'template' => '<?teng frag sample?>{'
            . '<?teng include file=\'empty.txt\'?>'
            . '}<?teng endfrag?>',
        'data' => ['sample' => [[]]],
        'expect' => '{}',
    ],
    [
        'name' => 'include of text.txt in fragment without data',
        'source' => 'incl.cc:154',
        'template' => '<?teng frag sample?>{'
            . '<?teng include file=\'text.txt\'?>'
            . '}<?teng endfrag?>',
        'data' => [],
        'expect' => '',
    ],
    [
        'name' => 'include of text.txt in fragment without variable',
        'source' => 'incl.cc:166',
        'template' => '<?teng frag sample?>{'
            . '<?teng include file=\'text.txt\'?>'
            . '}<?teng endfrag?>',
        'data' => ['sample' => [[]]],
        'expect' => "{some text undefined\n}",
        'notice' => 'Variable \'.sample.var\' is undefined',
    ],
    [
        'name' => 'include of text.txt in fragment with variable',
        'source' => 'incl.cc:184',
        'template' => '<?teng frag sample?>{'
            . '<?teng include file=\'text.txt\'?>'
            . '}<?teng endfrag?>',
        'data' => ['sample' => [['var' => '(var)']]],
        'expect' => "{some text (var)\n}",
    ],
    [
        'name' => 'include of missing file',
        'source' => 'incl.cc:207',
        'template' => '<?teng include file=\'missing.txt\'?>',
        'data' => [],
        'expect' => '',
        'notice' => 'Error reading file \'missing.txt\'',
    ],
    [
        'name' => 'include with number as option name',
        'source' => 'incl.cc:269',
        'template' => '<?teng include 1=\'test.include.txt\'?>',
        'data' => [],
        'expect' => '',
        'notice' => 'Invalid or excessive tokens in <?teng include?>',
    ],
    [
        'name' => 'include with premature end of directive',
        'source' => 'incl.cc:294',
        'template' => '<?teng include file=?>',
        'data' => [],
        'expect' => '',
        'notice' => 'Premature end of <?teng include?> directive',
    ],
    [
        'name' => 'duplicate errors across included file in four fragments',
        'source' => 'incl.cc:328',
        'template' => '<?teng frag sample?>'
            . 'here is missing variable before include ${before};'
            . '<?teng include file=\'incl.error.txt\'?>;'
            . 'and here, after the include ${after};'
            . '<?teng endfrag?>',
        'data' => ['sample' => [[], [], [], []]],
        'expect' => str_repeat($errorLine, 4),
        'notice' => 'The 1 other error message(s) for this source code position have been ignored',
    ],
];
