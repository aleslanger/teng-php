<?php
// Ported from teng-lib/tests/frag.cc.
$one = '<?teng frag sample?>content<?teng endfrag?>';
$two = '<?teng frag sample1?>one<?teng endfrag?>'
    . '<?teng frag sample2?>two<?teng endfrag?>';
$nested = '<?teng frag parent?>{<?teng frag child?>'
    . 'child'
    . '<?teng endfrag?>}<?teng endfrag?>';
$absNested = '<?teng frag .parent?>{<?teng frag .parent?>'
    . 'parent'
    . '<?teng endfrag?>}<?teng endfrag?>';

return [
    [
        'name' => 'empty fragment list renders nothing',
        'source' => 'frag.cc:51',
        'template' => $one,
        'data' => ['sample' => []],
        'expect' => '',
    ],
    [
        'name' => 'one fragment without data',
        'source' => 'frag.cc:73',
        'template' => $one,
        'data' => [],
        'expect' => '',
    ],
    [
        'name' => 'one fragment with one item',
        'source' => 'frag.cc:85',
        'template' => $one,
        'data' => ['sample' => [[]]],
        'expect' => 'content',
    ],
    [
        'name' => 'one fragment with two items',
        'source' => 'frag.cc:98',
        'template' => $one,
        'data' => ['sample' => [[], []]],
        'expect' => 'contentcontent',
    ],
    [
        'name' => 'one fragment with parallel fragment data',
        'source' => 'frag.cc:112',
        'template' => $one,
        'data' => ['other' => [[]]],
        'expect' => '',
    ],
    [
        'name' => 'one fragment with variable of same name',
        'source' => 'frag.cc:125',
        'template' => $one,
        'data' => ['sample' => ''],
        'expect' => '',
    ],
    [
        'name' => 'two fragments with data for both',
        'source' => 'frag.cc:186',
        'template' => $two,
        'data' => ['sample1' => [[]], 'sample2' => [[]]],
        'expect' => 'onetwo',
    ],
    [
        'name' => 'two fragments with more data',
        'source' => 'frag.cc:200',
        'template' => $two,
        'data' => ['sample1' => [[], []], 'sample2' => [[]]],
        'expect' => 'oneonetwo',
    ],
    [
        'name' => 'nested fragment with empty parent',
        'source' => 'frag.cc:238',
        'template' => $nested,
        'data' => ['parent' => [[]]],
        'expect' => '{}',
    ],
    [
        'name' => 'nested fragment with one child',
        'source' => 'frag.cc:251',
        'template' => $nested,
        'data' => ['parent' => [['child' => [[]]]]],
        'expect' => '{child}',
    ],
    [
        'name' => 'nested fragment with two children',
        'source' => 'frag.cc:265',
        'template' => $nested,
        'data' => ['parent' => [['child' => [[], []]]]],
        'expect' => '{childchild}',
    ],
    [
        'name' => 'fragment referenced by absolute path',
        'source' => 'frag.cc:327',
        'template' => '<?teng frag .sample?>content<?teng endfrag?>',
        'data' => ['sample' => [[]]],
        'expect' => 'content',
    ],
    [
        'name' => 'nested absolute fragment with empty parent',
        'source' => 'frag.cc:358',
        'template' => $absNested,
        'data' => ['parent' => [[]]],
        'expect' => '{parent}',
    ],
    [
        'name' => 'nested absolute fragment with child of same name',
        'source' => 'frag.cc:371',
        'template' => $absNested,
        'data' => ['parent' => [['parent' => [[]]]]],
        'expect' => '{parent}',
    ],
    [
        'name' => 'misplaced endfrag with garbage',
        'source' => 'frag.cc:394',
        'template' => '{<?teng endfrag ++++ 1 1 + 2?>}',
        'data' => [],
        'expect' => '{}',
        'notice' => 'The <?teng endfrag?> directive closes unopened fragment block',
    ],
    [
        'name' => 'bad name in frag directive',
        'source' => 'frag.cc:420',
        'template' => '{<?teng frag 1?>x<?teng endfrag?>}',
        'data' => [],
        'expect' => '{}',
        'notice' => 'Invalid fragment identifier',
    ],
    [
        'name' => 'unclosed frag directive',
        'source' => 'frag.cc:450',
        'template' => '{<?teng frag sample?>}',
        'data' => ['sample' => [[]]],
        'expect' => '{}',
    ],
    [
        'name' => 'unclosed frag wrapping a closed one',
        'source' => 'frag.cc:478',
        'template' => '<?teng frag sample1?>('
            . '{<?teng frag sample2?>}<?teng endfrag?>'
            . ')',
        'data' => ['sample1' => [['sample2' => [[]]]]],
        'expect' => '({})',
    ],
    [
        'name' => 'fragment after unopened endfrag',
        'source' => 'frag.cc:653',
        'template' => '{<?teng endfrag?>}'
            . '{<?teng frag sample?>x<?teng endfrag?>}',
        'data' => ['sample' => [[]]],
        'expect' => '{}{x}',
    ],
    [
        'name' => 'fragment before unopened endfrag',
        'source' => 'frag.cc:676',
        'template' => '{<?teng frag sample?>x<?teng endfrag?>}'
            . '{<?teng endfrag?>}',
        'data' => ['sample' => [[]]],
        'expect' => '{x}{}',
    ],
    [
        'name' => 'variable path mixing frag and var idents',
        'source' => 'frag.cc:734',
        'template' => '<?frag a.r?><?if _parent.er.r?><?endif?><?endfrag?>',
        'data' => ['a' => [['r' => [[]], 'er' => [[]]]]],
        'expect' => '',
    ],
];
