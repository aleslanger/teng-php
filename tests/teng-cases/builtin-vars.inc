<?php
// Ported from teng-lib/tests/builtin-vars.cc (representative subset).
$absTree = [
    'var' => 'root_var',
    '_this' => 'bad_var_name_this',
    '_parent' => 'bad_var_name_parent',
    'nested_1' => [[
        'var' => 'nested_1_var',
        'nested_2' => [['var' => 'nested_2_var']],
    ]],
];
$relTree = [
    'var' => 'root_var',
    'nested_1' => [[
        'var' => 'nested_1_var',
        '_this' => 'bad_var_name_this_1',
        '_parent' => 'bad_var_name_parent_1',
        'nested_2' => [[
            'var' => 'nested_2_var',
            '_this' => 'bad_var_name_this_2',
            '_parent' => 'bad_var_name_parent_2',
            'nested_3' => [[
                'var' => '3',
                'nested_4' => [['var' => '4']],
            ]],
        ]],
    ]],
];
$inNested12 = function (string $expr): string {
    return '<?teng frag nested_1?>'
        . '<?teng frag nested_2?>'
        . $expr
        . '<?teng endfrag?>'
        . '<?teng endfrag?>';
};
$countVariants = function (string $path): string {
    return '${' . $path . '._count}'
        . '==${.' . $path . '._count}'
        . '==${$$' . $path . '._count}'
        . '==${$$.' . $path . '._count}'
        . '==${repr(' . $path . '._count)}'
        . '==${repr(.' . $path . '._count)}'
        . '==${repr($$' . $path . '._count)}'
        . '==${repr($$.' . $path . '._count)}'
        . '==${count(' . $path . ')}'
        . '==${count(.' . $path . ')}'
        . '==${count($$' . $path . ')}'
        . '==${count($$.' . $path . ')}';
};
$openedVariants = function (string $var): string {
    return '<?teng frag nested?>${' . $var . '}'
        . '==${.nested.' . $var . '}'
        . '==${$$_this.' . $var . '}'
        . '==${$$' . $var . '}'
        . '==${$$.nested.' . $var . '}'
        . '==${repr(' . $var . ')}'
        . '==${repr(.nested.' . $var . ')}'
        . '==${repr($$' . $var . ')}'
        . '==${repr($$.nested.' . $var . ')}'
        . '<?teng endfrag?>';
};
$inNested = function (string $var): string {
    return '<?teng frag nested?>${' . $var . '}<?teng endfrag?>';
};
$three = ['nested' => [[], [], []]];

return [
    [
        'name' => 'absolute ._this resolves to variable named _this',
        'source' => 'builtin-vars.cc:56',
        'template' => '${._this}',
        'data' => $absTree,
        'expect' => 'bad_var_name_this',
        'notice' => 'The \'_this\' identifier is reserved',
    ],
    [
        'name' => 'root variable via _this',
        'source' => 'builtin-vars.cc:108',
        'template' => '${_this.var}',
        'data' => $absTree,
        'expect' => 'root_var',
    ],
    [
        'name' => 'root variable via root boundary violating _parent',
        'source' => 'builtin-vars.cc:119',
        'template' => '${._parent.var}',
        'data' => $absTree,
        'expect' => 'root_var',
        'notice' => 'The _parent violates the root boundary',
    ],
    [
        'name' => 'root variable via .nested_1._parent',
        'source' => 'builtin-vars.cc:154',
        'template' => '${.nested_1._parent.var}',
        'data' => $absTree,
        'expect' => 'root_var',
    ],
    [
        'name' => 'nested_1 variable via _parent from nested_2',
        'source' => 'builtin-vars.cc:165',
        'template' => $inNested12('${_parent.var}'),
        'data' => $absTree,
        'expect' => 'nested_1_var',
    ],
    [
        'name' => 'root variable via _parent._parent from nested_2',
        'source' => 'builtin-vars.cc:181',
        'template' => $inNested12('${_parent._parent.var}'),
        'data' => $absTree,
        'expect' => 'root_var',
    ],
    [
        'name' => '_parent inside relative path',
        'source' => 'builtin-vars.cc:303',
        'template' => $inNested12('${nested_2._parent.var}'),
        'data' => $relTree,
        'expect' => 'nested_2_var',
    ],
    [
        'name' => 'relative nested_2._this resolves to variable named _this',
        'source' => 'builtin-vars.cc:319',
        'template' => $inNested12('${nested_2._this}'),
        'data' => $relTree,
        'expect' => 'bad_var_name_this_2',
    ],
    [
        'name' => '_first in root fragment',
        'source' => 'builtin-vars.cc:370',
        'template' => '${_first}',
        'data' => [],
        'expect' => '1',
    ],
    [
        'name' => '_last in root fragment',
        'source' => 'builtin-vars.cc:382',
        'template' => '${_last}',
        'data' => [],
        'expect' => '1',
    ],
    [
        'name' => '_inner in root fragment',
        'source' => 'builtin-vars.cc:394',
        'template' => '${_inner}',
        'data' => [],
        'expect' => '0',
    ],
    [
        'name' => '_index in root fragment',
        'source' => 'builtin-vars.cc:406',
        'template' => '${_index}',
        'data' => [],
        'expect' => '0',
    ],
    [
        'name' => '_count in root fragment',
        'source' => 'builtin-vars.cc:418',
        'template' => '${_count}',
        'data' => [],
        'expect' => '1',
    ],
    [
        'name' => '_first in nested fragment without data',
        'source' => 'builtin-vars.cc:439',
        'template' => $inNested('_first'),
        'data' => [],
        'expect' => '',
    ],
    [
        'name' => '_first in two fragments',
        'source' => 'builtin-vars.cc:570',
        'template' => $inNested('_first'),
        'data' => ['nested' => [[], []]],
        'expect' => '10',
    ],
    [
        'name' => '_last in two fragments',
        'source' => 'builtin-vars.cc:582',
        'template' => $inNested('_last'),
        'data' => ['nested' => [[], []]],
        'expect' => '01',
    ],
    [
        'name' => '_count in two fragments',
        'source' => 'builtin-vars.cc:618',
        'template' => $inNested('_count'),
        'data' => ['nested' => [[], []]],
        'expect' => '22',
    ],
    [
        'name' => '_inner in three fragments',
        'source' => 'builtin-vars.cc:661',
        'template' => $inNested('_inner'),
        'data' => $three,
        'expect' => '010',
    ],
    [
        'name' => '_index in three fragments',
        'source' => 'builtin-vars.cc:673',
        'template' => $inNested('_index'),
        'data' => $three,
        'expect' => '012',
    ],
    [
        'name' => '_count of root fragment in all syntaxes',
        'source' => 'builtin-vars.cc:704',
        'template' => '${_count}'
            . '==${._count}'
            . '==${$$_count}'
            . '==${$$._count}'
            . '==${repr(_count)}'
            . '==${repr(._count)}'
            . '==${repr($$_count)}'
            . '==${repr($$._count)}'
            . '==${count(_this)}'
            . '==${count(._this)}'
            . '==${count($$_this)}'
            . '==${count($$._this)}',
        'data' => [],
        'expect' => '1==1==1==1==1==1==1==1==1==1==1==1',
    ],
    [
        'name' => '_count of empty fragment list in all syntaxes',
        'source' => 'builtin-vars.cc:965',
        'template' => $countVariants('nested'),
        'data' => ['nested' => []],
        'expect' => '0==0==0==0==0==0==0==0==0==0==0==0',
    ],
    [
        'name' => '_count of two-item fragment list in all syntaxes',
        'source' => 'builtin-vars.cc:1066',
        'template' => $countVariants('nested'),
        'data' => ['nested' => [[], []]],
        'expect' => '2==2==2==2==2==2==2==2==2==2==2==2',
    ],
    [
        'name' => '_count of opened nested fragment in all syntaxes',
        'source' => 'builtin-vars.cc:1118',
        'template' => '<?teng frag nested?>'
            . '${_count}'
            . '==${.nested._count}'
            . '==${$$_this._count}'
            . '==${$$_count}'
            . '==${$$.nested._count}'
            . '==${repr(_count)}'
            . '==${repr(.nested._count)}'
            . '==${repr($$_count)}'
            . '==${repr($$.nested._count)}'
            . '==${count(.nested)}'
            . '==${count($$.nested)}'
            . '<?teng endfrag?>',
        'data' => ['nested' => [[]]],
        'expect' => '1==1==1==1==1==1==1==1==1==1==1',
    ],
    [
        'name' => '_first in three opened fragments in all syntaxes',
        'source' => 'builtin-vars.cc:1169',
        'template' => $openedVariants('_first'),
        'data' => $three,
        'expect' => '1==1==1==1==undefined==1==1==1==undefined'
            . '0==0==0==0==undefined==0==0==0==undefined'
            . '0==0==0==0==undefined==0==0==0==undefined',
    ],
    [
        'name' => '_first of two-item fragment list is undefined',
        'source' => 'builtin-vars.cc:1517',
        'template' => '${nested._first}'
            . '==${.nested._first}'
            . '==${$$nested._first}'
            . '==${$$.nested._first}'
            . '==${repr(nested._first)}'
            . '==${repr(.nested._first)}'
            . '==${repr($$nested._first)}'
            . '==${repr($$.nested._first)}',
        'data' => ['nested' => [[], []]],
        'expect' => 'undefined==undefined==undefined==undefined'
            . '==undefined==undefined==undefined==undefined',
        'notice' => 'references fragment list of 2 fragments; _first variable is undefined',
    ],
    [
        'name' => '_last in three opened fragments in all syntaxes',
        'source' => 'builtin-vars.cc:1603',
        'template' => $openedVariants('_last'),
        'data' => $three,
        'expect' => '0==0==0==0==undefined==0==0==0==undefined'
            . '0==0==0==0==undefined==0==0==0==undefined'
            . '1==1==1==1==undefined==1==1==1==undefined',
    ],
    [
        'name' => '_inner in three opened fragments in all syntaxes',
        'source' => 'builtin-vars.cc:2389',
        'template' => $openedVariants('_inner'),
        'data' => $three,
        'expect' => '0==0==0==0==undefined==0==0==0==undefined'
            . '1==1==1==1==undefined==1==1==1==undefined'
            . '0==0==0==0==undefined==0==0==0==undefined',
    ],
    [
        'name' => '_index in three opened fragments in all syntaxes',
        'source' => 'builtin-vars.cc:2812',
        'template' => $openedVariants('_index'),
        'data' => $three,
        'expect' => '0==0==0==0==undefined==0==0==0==undefined'
            . '1==1==1==1==undefined==1==1==1==undefined'
            . '2==2==2==2==undefined==2==2==2==undefined',
    ],
    [
        'name' => '_count in the middle of path ignores fragment named _count',
        'source' => 'builtin-vars.cc:2964',
        'template' => '${$$first._count.var}==${$first._count.var}',
        'data' => ['first' => [['_count' => [['var' => 'invalid_value']]]]],
        'expect' => 'undefined==undefined',
    ],
    [
        'name' => '_error fragment column in the middle of path',
        'source' => 'builtin-vars.cc:3016',
        'template' => '${missing}'
            . '${$$first._error.column}==${$first._error.column}',
        'data' => ['first' => [['_count' => [['var' => 'invalid_value']]]]],
        'options' => ['config' => 'teng.debug.conf'],
        'expect' => 'undefined2==2',
        'notice' => 'Variable \'.missing\' is undefined',
    ],
];
