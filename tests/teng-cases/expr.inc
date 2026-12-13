<?php
// Ported from teng-lib/tests/expr-{int,real,string,tern,case,other}.cc (regex: expr-regex.inc)

$caseNested = '${case('
    . 'n, '
    . '1: case(m, 1: \'aa\', 2: \'ab\', 3,4: \'ac\', *: \'az\'),'
    . '2,3: case(m, 1: \'ba\', 2: \'bb\', 3,4: \'bc\', *: \'bz\'),'
    . '4: case(m,'
    . '1: \'ca\','
    . '2: \'cb\','
    . '3,4: case(o, 1: \'cca\', *: \'ccz\'),'
    . '*: \'cz\'),'
    . '*: \'z\')}';

return [
    // expr-int.cc
    [
        'name' => 'int: print MAX_INT',
        'source' => 'expr-int.cc:54',
        'template' => '${max_int}',
        'data' => ['two' => 2, 'three' => 3, 'tri' => 3, 'max_int' => PHP_INT_MAX],
        'expect' => '9223372036854775807',
    ],
    [
        'name' => 'int: == on equal variables',
        'source' => 'expr-int.cc:65',
        'template' => '${three == tri}',
        'data' => ['two' => 2, 'three' => 3, 'tri' => 3],
        'expect' => '1',
    ],
    [
        'name' => 'int: != variable and literal',
        'source' => 'expr-int.cc:154',
        'template' => '${three != 2}',
        'data' => ['two' => 2, 'three' => 3, 'tri' => 3],
        'expect' => '1',
    ],
    [
        'name' => 'int: >= literal and variable',
        'source' => 'expr-int.cc:199',
        'template' => '${4 >= three}',
        'data' => ['two' => 2, 'three' => 3, 'tri' => 3],
        'expect' => '1',
    ],
    [
        'name' => 'int: < variables',
        'source' => 'expr-int.cc:244',
        'template' => '${two < three}',
        'data' => ['two' => 2, 'three' => 3, 'tri' => 3],
        'expect' => '1',
    ],
    [
        'name' => 'int: logic OR returns operand value',
        'source' => 'expr-int.cc:423',
        'template' => '${0 || three}',
        'data' => ['zero' => 0, 'nula' => 0, 'three' => 3],
        'expect' => '3',
    ],
    [
        'name' => 'int: logic AND returns last operand',
        'source' => 'expr-int.cc:490',
        'template' => '${three && 2}',
        'data' => ['zero' => 0, 'nula' => 0, 'three' => 3],
        'expect' => '2',
    ],
    [
        'name' => 'int: bit OR literals',
        'source' => 'expr-int.cc:534',
        'template' => '${98 | 77}',
        'data' => ['zero' => 0, 'three' => 3],
        'expect' => '111',
    ],
    [
        'name' => 'int: bit XOR literals',
        'source' => 'expr-int.cc:578',
        'template' => '${98 ^ 77}',
        'data' => ['zero' => 0, 'three' => 3],
        'expect' => '47',
    ],
    [
        'name' => 'int: bit AND literals',
        'source' => 'expr-int.cc:622',
        'template' => '${98 & 77}',
        'data' => ['zero' => 0, 'three' => 3],
        'expect' => '64',
    ],
    [
        'name' => 'int: plus with negative variable',
        'source' => 'expr-int.cc:667',
        'template' => '${2 + minus_three}',
        'data' => ['zero' => 0, 'three' => 3, 'minus_three' => -3],
        'expect' => '-1',
    ],
    [
        'name' => 'int: concat operator',
        'source' => 'expr-int.cc:734',
        'template' => '${zero ++ three}',
        'data' => ['zero' => 0, 'three' => 3],
        'expect' => '03',
    ],
    [
        'name' => 'int: integer division truncates',
        'source' => 'expr-int.cc:814',
        'template' => '${three / two}',
        'data' => ['zero' => 0, 'two' => 2, 'three' => 3, 'minus_three' => -3],
        'expect' => '1',
    ],
    [
        'name' => 'int: division by zero gives undefined',
        'source' => 'expr-int.cc:847',
        'template' => '${2 / zero}',
        'data' => ['zero' => 0, 'two' => 2, 'three' => 3, 'minus_three' => -3],
        'expect' => 'undefined',
        'notice' => 'Runtime: Right operand of / division operator is zero',
    ],
    [
        'name' => 'int: modulo of negative number',
        'source' => 'expr-int.cc:886',
        'template' => '${minus_three % two}',
        'data' => ['zero' => 0, 'two' => 2, 'three' => 3, 'minus_three' => -3],
        'expect' => '-1',
    ],
    [
        'name' => 'int: bit NOT',
        'source' => 'expr-int.cc:999',
        'template' => '${~67}',
        'data' => ['zero' => 0],
        'expect' => '-68',
    ],
    [
        'name' => 'int: double unary minus in expression',
        'source' => 'expr-int.cc:1066',
        'template' => '${4 * --three}',
        'data' => ['zero' => 0, 'three' => 3, 'minus_three' => -3],
        'expect' => '12',
    ],

    // expr-real.cc
    [
        'name' => 'real: print MAX_REAL',
        'source' => 'expr-real.cc:56',
        'template' => '${max_real}',
        'data' => ['two' => 2.1, 'three' => 3.1, 'tri' => 3.1, 'max_real' => PHP_FLOAT_MAX],
        'expect' => '179769313486231570814527423731704356798070'
            . '5675258449965989174768031572607800285387605'
            . '8955863276687817154045895351438246423432132'
            . '6889464182768467546703537516986049910576551'
            . '2820762454900903893289440758685084551339423'
            . '0458323690322294816580855933212334827479782'
            . '6204144723168738177180919299881250404026184'
            . '124858368.0',
    ],
    [
        'name' => 'real: print MIN_REAL',
        'source' => 'expr-real.cc:74',
        'template' => '${min_real}',
        'data' => ['min_real' => PHP_FLOAT_MIN],
        'expect' => '0.0',
    ],
    [
        'name' => 'real: == literal and variable',
        'source' => 'expr-real.cc:125',
        'template' => '${3.1 == three}',
        'data' => ['two' => 2.1, 'three' => 3.1, 'tri' => 3.1],
        'expect' => '1',
    ],
    [
        'name' => 'real: logic OR of zeros',
        'source' => 'expr-real.cc:439',
        'template' => '${zero || nula}',
        'data' => ['zero' => 0.0, 'nula' => 0.0, 'three' => 3.3],
        'expect' => '0.0',
    ],
    [
        'name' => 'real: bit OR is error',
        'source' => 'expr-real.cc:550',
        'template' => '${zero | three}',
        'data' => ['zero' => 0.0, 'three' => 3.3],
        'expect' => 'undefined',
        'notice' => 'Runtime: The left operand of | numeric operator is a real but an integer is expected',
    ],
    [
        'name' => 'real: plus',
        'source' => 'expr-real.cc:643',
        'template' => '${2.2 + three}',
        'data' => ['zero' => 0.0, 'three' => 3.3, 'minus_three' => -3.3],
        'expect' => '5.5',
    ],
    [
        'name' => 'real: concat',
        'source' => 'expr-real.cc:721',
        'template' => '${zero ++ three}',
        'data' => ['zero' => 0.0, 'three' => 3.3],
        'expect' => '0.03.3',
    ],
    [
        'name' => 'real: multiply negatives',
        'source' => 'expr-real.cc:755',
        'template' => '${minus_three * minus_three}',
        'data' => ['zero' => 0.0, 'three' => 3.3, 'minus_three' => -3.3],
        'expect' => '10.89',
    ],
    [
        'name' => 'real: division rounding',
        'source' => 'expr-real.cc:823',
        'template' => '${2.2 / three}',
        'data' => ['zero' => 0.0, 'two' => 2.2, 'three' => 3.3, 'minus_three' => -3.3],
        'expect' => '0.666667',
    ],
    [
        'name' => 'real: negative division gives -1.0',
        'source' => 'expr-real.cc:812',
        'template' => '${minus_three / three}',
        'data' => ['zero' => 0.0, 'two' => 2.2, 'three' => 3.3, 'minus_three' => -3.3],
        'expect' => '-1.0',
    ],
    [
        'name' => 'real: modulo converts to int',
        'source' => 'expr-real.cc:862',
        'template' => '${three % two}',
        'data' => ['zero' => 0, 'two' => 2, 'three' => 3.3, 'minus_three' => -3.3],
        'expect' => '1',
    ],
    [
        'name' => 'real: unary minus of zero',
        'source' => 'expr-real.cc:1002',
        'template' => '${-zero}',
        'data' => ['zero' => 0.0, 'three' => 3.1, 'minus_three' => -3.1],
        'expect' => '-0.0',
    ],
    [
        'name' => 'real: unary plus in expression',
        'source' => 'expr-real.cc:1113',
        'template' => '${4.1 * +(+three)}',
        'data' => ['zero' => 0.0, 'three' => 3.1, 'minus_three' => -3.1],
        'expect' => '12.71',
    ],

    // expr-string.cc
    [
        'name' => 'string: == compares strings',
        'source' => 'expr-string.cc:50',
        'template' => '${three == \'(three)\'}',
        'data' => ['three' => '(three)'],
        'expect' => '1',
    ],
    [
        'name' => 'string: bit OR is error',
        'source' => 'expr-string.cc:116',
        'template' => '${three | \'(three)\'}',
        'data' => ['three' => '(three)'],
        'expect' => 'undefined',
        'notice' => 'Runtime: Left operand of | numeric operator is string_ref',
    ],
    [
        'name' => 'string: =~ on different values',
        'source' => 'expr-string.cc:187',
        'template' => '${three =~ two}',
        'data' => ['two' => '(two)', 'three' => '(three)', 'tri' => '(three)'],
        'expect' => '0',
    ],
    [
        'name' => 'string: !~ variable and literal',
        'source' => 'expr-string.cc:265',
        'template' => '${three !~ \'(two)\'}',
        'data' => ['two' => '(two)', 'three' => '(three)', 'tri' => '(three)'],
        'expect' => '1',
    ],
    [
        'name' => 'string: logic OR with empty literal',
        'source' => 'expr-string.cc:310',
        'template' => '${\'\' || three}',
        'data' => ['zero' => '', 'nula' => '', 'three' => '(three)'],
        'expect' => '(three)',
    ],
    [
        'name' => 'string: plus concatenates strings',
        'source' => 'expr-string.cc:399',
        'template' => '${zero + three}',
        'data' => ['zero' => '0', 'three' => '3'],
        'expect' => '03',
    ],
    [
        'name' => 'string: minus is error',
        'source' => 'expr-string.cc:421',
        'template' => '${zero - three}',
        'data' => ['zero' => '0', 'three' => '3'],
        'expect' => 'undefined',
        'notice' => 'Runtime: Left operand of - numeric operator is string_ref',
    ],
    [
        'name' => 'string: repeat operator',
        'source' => 'expr-string.cc:558',
        'template' => '${zero ** three}',
        'data' => ['zero' => '0', 'three' => 3],
        'expect' => '000',
    ],
    [
        'name' => 'string: NOT of empty string',
        'source' => 'expr-string.cc:596',
        'template' => '${!empty}',
        'data' => ['empty' => '', 'three' => '3'],
        'expect' => '1',
    ],
    [
        'name' => 'string: html escaping of variable',
        'source' => 'expr-string.cc:703',
        'template' => '${html}',
        'data' => ['html' => '<>&"'],
        'expect' => '&lt;&gt;&amp;&quot;',
    ],
    [
        'name' => 'string: valid escape sequences in literal',
        'source' => 'expr-string.cc:723',
        'template' => '%{\'[\\\'][\\n][\\t][\\"]\'}',
        'expect' => "['][\n][\t][\"]",
    ],
    [
        'name' => 'string: unknown escape sequences in literal',
        'source' => 'expr-string.cc:734',
        'template' => '${\'[\\e][\\g]\'}',
        'expect' => '[e][g]',
    ],
    [
        'name' => 'string: print optimization',
        'source' => 'expr-string.cc:770',
        'template' => 'before${!\'value\'}after',
        'expect' => 'before0after',
    ],
    [
        'name' => 'string: escaped dict value between raw text',
        'source' => 'expr-string.cc:823',
        'template' => '<b>#{html_small}</b>',
        'expect' => '<b>&amp;&lt;b&gt;</b>',
    ],

    // expr-tern.cc
    [
        'name' => 'ternary: false condition',
        'source' => 'expr-tern.cc:50',
        'template' => '${0? 1: 2}',
        'data' => ['three' => 3],
        'expect' => '2',
    ],
    [
        'name' => 'ternary: variable condition',
        'source' => 'expr-tern.cc:74',
        'template' => '${three? 1: 2}',
        'data' => ['three' => 3],
        'expect' => '1',
    ],
    [
        'name' => 'ternary: missing colon',
        'source' => 'expr-tern.cc:121',
        'template' => '${0?1}',
        'data' => ['three' => 3],
        'expect' => 'undefined',
        'notice' => 'Unexpected token: name=SHORT_END, view=}',
    ],
    [
        'name' => 'ternary: precedence with comparison',
        'source' => 'expr-tern.cc:292',
        'template' => '${0==1? \'a\': \'b\'}',
        'data' => ['three' => 3],
        'expect' => 'b',
    ],
    [
        'name' => 'ternary: nested in true branch',
        'source' => 'expr-tern.cc:375',
        'template' => '${$true? $false ? \'a\': \'b\': \'c\'}',
        'data' => ['false' => 0, 'true' => 1],
        'expect' => 'b',
    ],
    [
        'name' => 'ternary: two consecutive',
        'source' => 'expr-tern.cc:428',
        'template' => 'before${a? 1: 2}between${b? 3: 4}after',
        'data' => ['a' => 1, 'b' => 0],
        'expect' => 'before1between4after',
    ],

    // expr-case.cc
    [
        'name' => 'case: matching string branch',
        'source' => 'expr-case.cc:51',
        'template' => '${case($aaa, \'(aaa)\': \'aaa == (aaa)\', *: \'(xxx)\')}',
        'data' => ['aaa' => '(aaa)', 'bbb' => '(bbb)'],
        'expect' => 'aaa == (aaa)',
    ],
    [
        'name' => 'case: second of three branches',
        'source' => 'expr-case.cc:88',
        'template' => '${case(n, 1: \'a\', 2: \'b\', 3: \'c\', *: \'z\')}',
        'data' => ['aaa' => '(aaa)', 'bbb' => '(bbb)', 'n' => 2],
        'expect' => 'b',
    ],
    [
        'name' => 'case: no default branch',
        'source' => 'expr-case.cc:114',
        'template' => '${case(n, 1: \'a\', 2: \'b\', 3: \'c\')}',
        'data' => ['aaa' => '(aaa)', 'bbb' => '(bbb)', 'n' => 4],
        'expect' => 'undefined',
    ],
    [
        'name' => 'case: complex expressions',
        'source' => 'expr-case.cc:127',
        'template' => '${case(n - m, -1: \'n\' ++ \'m\', *: \'\')}',
        'data' => ['aaa' => '(aaa)', 'bbb' => '(bbb)', 'n' => 3, 'm' => 4],
        'expect' => 'nm',
    ],
    [
        'name' => 'case: nested case in default option',
        'source' => 'expr-case.cc:191',
        'template' => '${case(bbb, \'(aaa)\': \'xxx\', *: case(bbb, \'(aaa)\': \'AAA\', *: \'yyy\'))}',
        'data' => ['aaa' => '(aaa)', 'bbb' => '(bbb)'],
        'expect' => 'yyy',
    ],
    [
        'name' => 'case: multi-value nested case n=3 m=4',
        'source' => 'expr-case.cc:573',
        'template' => $caseNested,
        'data' => ['n' => 3, 'm' => 4, 'o' => 1],
        'expect' => 'bc',
    ],
    [
        'name' => 'case: multi-value nested case n=4 m=3 o=2',
        'source' => 'expr-case.cc:695',
        'template' => $caseNested,
        'data' => ['n' => 4, 'm' => 3, 'o' => 2],
        'expect' => 'ccz',
    ],
    [
        'name' => 'case: missing closing paren',
        'source' => 'expr-case.cc:958',
        'template' => '${case(}',
        'data' => ['aaa' => '(aaa)', 'bbb' => '(bbb)'],
        'expect' => 'undefined',
        'notice' => 'Unexpected token: name=SHORT_END, view=}',
    ],
    [
        'name' => 'case: two consecutive cases',
        'source' => 'expr-case.cc:996',
        'template' => 'before${case($a, \'A\': \'a\', *: \'N1\')}between${case($b, \'B\': \'b\', *: \'N2\')}after',
        'data' => ['a' => '1', 'b' => '2'],
        'expect' => 'beforeN1betweenN2after',
    ],

    // expr-other.cc
    [
        'name' => 'other: invalid expression in utf-8 template',
        'source' => 'expr-other.cc:50',
        'template' => 'žžž${fail+^+fail}ššš',
        'expect' => 'žžžundefinedššš',
        'notice' => 'Unexpected token: name=BITXOR, view=^',
    ],
    [
        'name' => 'other: operator precedence',
        'source' => 'expr-other.cc:146',
        'template' => '${2 - 3 * 2}',
        'expect' => '-4',
    ],
    [
        'name' => 'other: undefined propagates through parentheses',
        'source' => 'expr-other.cc:167',
        'template' => '${(\'a\' - \'b\') + \'c\'}',
        'expect' => 'undefinedc',
    ],
    [
        'name' => 'other: unterminated comment in short expression',
        'source' => 'expr-other.cc:258',
        'template' => '${1/*1}hi',
        'expect' => '1hi',
        'notice' => 'Unterminated comment',
    ],
    [
        'name' => 'other: two consecutive binary operators',
        'source' => 'expr-other.cc:358',
        'template' => 'before${a || \'A\'}between${b || \'B\'}after',
        'data' => ['a' => 0, 'b' => 2],
        'expect' => 'beforeAbetween2after',
    ],
];
