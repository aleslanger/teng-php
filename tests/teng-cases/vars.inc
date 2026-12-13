<?php
// Ported from teng-lib/tests/vars.cc (representative subset).
$localTree = [
    'var' => 'root_var',
    '_underscore' => '___',
    '_this' => 'bad_var_name_this',
    '_parent' => 'bad_var_name_parent',
    '_count' => 'bad_var_name_count',
    'nested_1' => [[
        'var' => 'nested_1_var',
        'nested_2' => [['var' => 'nested_2_var']],
    ]],
];
$deepTree = [
    'var' => 'root_var',
    'nested_1' => [[
        'var' => 'nested_1_var',
        'nested_2' => [[
            'var' => 'nested_2_var',
            'nested_3' => [[
                'var' => '3',
                'nested_4' => [['var' => '4']],
            ]],
        ]],
    ]],
];
$absTree = [
    'var' => 'root_var',
    'rav' => 'root_rav',
    'nested_1' => [[
        'var' => 'nested_1_var',
        'nested_2' => [['var' => 'nested_2_var', '_underscore' => '___']],
    ]],
    'other' => [['var' => 'other_var']],
];
$framesTree = [
    'var' => 'root_var',
    'rav' => 'root_rav',
    'nested_1' => [[
        'var' => 'nested_1_var',
        'nested_2' => [['var' => 'nested_2_var']],
        'a' => [['b' => [['c' => [[]]]]]],
    ]],
    'other' => [['var' => 'other_var']],
];
$inNested12 = function (string $expr): string {
    return '<?teng frag nested_1?>'
        . '<?teng frag nested_2?>'
        . $expr
        . '<?teng endfrag?>'
        . '<?teng endfrag?>';
};

return [
    [
        'name' => 'regular root variable',
        'source' => 'vars.cc:58',
        'template' => '${var}',
        'data' => $localTree,
        'expect' => 'root_var',
    ],
    [
        'name' => 'regular nested_1 variable',
        'source' => 'vars.cc:69',
        'template' => '<?teng frag nested_1?>${var}<?teng endfrag?>',
        'data' => $localTree,
        'expect' => 'nested_1_var',
    ],
    [
        'name' => 'regular nested_2 variable',
        'source' => 'vars.cc:81',
        'template' => '<?teng frag nested_1?>'
            . '<?teng frag nested_2?>${var}<?teng endfrag?>'
            . '<?teng endfrag?>',
        'data' => $localTree,
        'expect' => 'nested_2_var',
    ],
    [
        'name' => 'variable starting with underscore',
        'source' => 'vars.cc:95',
        'template' => '${_underscore}',
        'data' => $localTree,
        'expect' => '___',
        'notice' => 'The variable names starting with an underscore are reserved',
    ],
    [
        'name' => 'plain _this in nested fragment prints $frag$',
        'source' => 'vars.cc:128',
        'template' => '<?teng frag nested_1?>${_this}<?teng endfrag?>',
        'data' => $localTree,
        'expect' => '$frag$',
        'notice' => 'Variable is a fragment, not a scalar value',
    ],
    [
        'name' => '_count wins over variable named _count',
        'source' => 'vars.cc:181',
        'template' => '${_count}',
        'data' => $localTree,
        'expect' => '1',
    ],
    [
        'name' => 'relative nested_1 variable',
        'source' => 'vars.cc:243',
        'template' => '<?teng frag nested_1?>'
            . '${nested_1.var}'
            . '<?teng endfrag?>',
        'data' => $deepTree,
        'expect' => 'nested_1_var',
    ],
    [
        'name' => 'invalid relative nested variable',
        'source' => 'vars.cc:289',
        'template' => $inNested12('${invalid.nested_2.var}'),
        'data' => $deepTree,
        'expect' => 'undefined',
        'notice' => 'This fragment doesn\'t contain any value for key \'invalid\'',
    ],
    [
        'name' => 'relative variables in four nested fragments',
        'source' => 'vars.cc:333',
        'template' => '<?teng frag nested_1?>'
            . '<?teng frag nested_2?>'
            . '<?teng frag nested_3?>'
            . '<?teng frag nested_4?>'
            . '${nested_2.nested_3.var}'
            . '${nested_3.var}'
            . '${nested_1.var}'
            . '${nested_1.nested_2.var}'
            . '${nested_2.nested_3.nested_4.var}'
            . '${nested_4.var}'
            . '<?teng endfrag?>'
            . '<?teng endfrag?>'
            . '<?teng endfrag?>'
            . '<?teng endfrag?>',
        'data' => $deepTree,
        'expect' => '33nested_1_varnested_2_var44',
    ],
    [
        'name' => 'absolute root variable',
        'source' => 'vars.cc:377',
        'template' => '${.var}',
        'data' => $absTree,
        'expect' => 'root_var',
    ],
    [
        'name' => 'absolute variables from two frames',
        'source' => 'vars.cc:440',
        'template' => '<?teng frag nested_1?>'
            . '<?teng frag .other?>'
            . '${.nested_1.var}'
            . '${.other.var}'
            . '<?teng endfrag?>'
            . '<?teng endfrag?>',
        'data' => $absTree,
        'expect' => 'nested_1_varother_var',
    ],
    [
        'name' => 'absolute missing variable',
        'source' => 'vars.cc:479',
        'template' => $inNested12('${.nested_1.nested_2.missing}'),
        'data' => $absTree,
        'expect' => 'undefined',
        'notice' => 'Variable \'.nested_1.nested_2.missing\' is undefined',
    ],
    [
        'name' => 'root variable without data',
        'source' => 'vars.cc:531',
        'template' => '${var}',
        'data' => [],
        'expect' => 'undefined',
        'notice' => 'Variable \'.var\' is undefined',
    ],
    [
        'name' => 'root variable with fragment of same name',
        'source' => 'vars.cc:579',
        'template' => '${var}',
        'data' => ['var' => [[]]],
        'expect' => '$list$',
        'notice' => 'Variable is a fragment list, not a scalar value',
    ],
    [
        'name' => 'nested variable with fragment of same name',
        'source' => 'vars.cc:675',
        'template' => '<?teng frag sample?>${var}<?teng endfrag?>',
        'data' => ['sample' => [['var' => [[]]]]],
        'expect' => '$list$',
    ],
    [
        'name' => 'set root variable from root',
        'source' => 'vars.cc:711',
        'template' => '<?teng set .var_set = \'root_var_set\'?>${.var_set}',
        'data' => $deepTree,
        'expect' => 'root_var_set',
    ],
    [
        'name' => 'set variable is undefined after frag is reopened',
        'source' => 'vars.cc:852',
        'template' => '<?teng frag nested_1?>'
            . '<?teng set var_set = \'nested_1_var_set\'?>${var_set}'
            . '<?teng endfrag?>'
            . '<?teng frag nested_1?>'
            . '${var_set}'
            . '<?teng endfrag?>',
        'data' => $deepTree,
        'expect' => 'nested_1_var_setundefined',
    ],
    [
        'name' => 'variable set by application cannot be rewritten',
        'source' => 'vars.cc:901',
        'template' => '<?teng set var = \'root_var_set\'?>${.var}',
        'data' => ['var' => 'root_var'],
        'expect' => 'root_var',
        'notice' => 'Cannot rewrite variable \'.var\' which is already set by the application',
    ],
    [
        'name' => 'transitively set string is escaped once',
        'source' => 'vars.cc:1113',
        'template' => '<?teng set .q = \'"kaktus&<>"\'?>'
            . '<?teng set .r = $.q?>'
            . '<?teng set .s = $.r?>'
            . '<?teng set .t = $.s?>'
            . '${.t}',
        'data' => [],
        'expect' => '&quot;kaktus&amp;&lt;&gt;&quot;',
    ],
    [
        'name' => 'len() of string with dangerous characters',
        'source' => 'vars.cc:1128',
        'template' => '${len(.var) + len(.var)}',
        'data' => ['var' => '"&"'],
        'expect' => '6',
    ],
    [
        'name' => 'absolute variable from previous frame on different offset',
        'source' => 'vars.cc:1200',
        'template' => '<?teng frag nested_1?>'
            . '<?teng frag nested_2?>'
            . '${.rav}'
            . '<?teng frag .other?>'
            . '${.rav}'
            . '<?teng endfrag?>'
            . '<?teng endfrag?>'
            . '<?teng endfrag?>',
        'data' => $framesTree,
        'expect' => 'root_ravroot_rav',
    ],
    [
        'name' => 'root variable set in previous frame',
        'source' => 'vars.cc:1219',
        'template' => '<?teng frag nested_1?>'
            . '<?teng frag nested_2?>'
            . '<?teng set .__some_var = 131?>'
            . '${.__some_var}'
            . '<?teng frag .other?>'
            . '${.__some_var}'
            . '<?teng endfrag?>'
            . '<?teng endfrag?>'
            . '<?teng endfrag?>',
        'data' => $framesTree,
        'expect' => '131131',
    ],
    [
        'name' => 'variable set in one iteration of fragment list',
        'source' => 'vars.cc:1329',
        'template' => '<?frag dog?>'
            . '<?if _index == 1 ?><?set var_set = \'var_set\'?><?endif?>'
            . '${var_set};'
            . '<?endfrag?>',
        'data' => ['dog' => [[], [], []]],
        'expect' => 'undefined;var_set;undefined;',
    ],
];
