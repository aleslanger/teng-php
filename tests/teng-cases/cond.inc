<?php
// Ported from teng-lib/tests/cond.cc

$nested = '<?teng format space=\'nospace\'?>'
    . '<?teng if o1?>'
    . '    <?teng if a1?>'
    . '        aaa-first-branch'
    . '    <?teng elif a2?>'
    . '        aaa-second-branch'
    . '    <?teng else?>'
    . '        aaa-third-branch'
    . '    <?teng endif?>'
    . '<?teng elif o2?>'
    . '    <?teng if b1?>'
    . '        bbb-first-branch'
    . '    <?teng elif b2?>'
    . '        bbb-second-branch'
    . '    <?teng else?>'
    . '        bbb-third-branch'
    . '    <?teng endif?>'
    . '<?teng else?>'
    . '    <?teng if c1?>'
    . '        ccc-first-branch'
    . '    <?teng elif c2?>'
    . '        ccc-second-branch'
    . '    <?teng else?>'
    . '        ccc-third-branch'
    . '    <?teng endif?>'
    . '<?teng endif?>'
    . '<?teng endformat?>';

$twoIfs = 'before'
    . '<?teng if $f?>'
    . '    1-true-branch'
    . '<?teng else?>'
    . '    1-false-branch'
    . '<?teng endif?>'
    . 'between'
    . '<?teng if $s?>'
    . '    2-true-branch'
    . '<?teng endif?>'
    . 'after';

$twoIfsElif = 'before'
    . '<?teng if $ff?>'
    . '    1-true-branch'
    . '<?teng elif fs?>'
    . '    1-elif-branch'
    . '<?teng endif?>'
    . 'between'
    . '<?teng if $s?>'
    . '    2-true-branch'
    . '<?teng endif?>'
    . 'after';

return [
    [
        'name' => 'if with true condition',
        'source' => 'cond.cc:50',
        'template' => '<?teng if 1?>true-branch<?teng endif?>',
        'expect' => 'true-branch',
    ],
    [
        'name' => 'if with false condition',
        'source' => 'cond.cc:62',
        'template' => '<?teng if 0?>true-branch<?teng endif?>',
        'expect' => '',
    ],
    [
        'name' => 'if/else with true condition',
        'source' => 'cond.cc:84',
        'template' => '<?teng if 1?>true-branch<?teng else?>false-branch<?teng endif?>',
        'expect' => 'true-branch',
    ],
    [
        'name' => 'if/else with false condition',
        'source' => 'cond.cc:96',
        'template' => '<?teng if 0?>true-branch<?teng else?>false-branch<?teng endif?>',
        'expect' => 'false-branch',
    ],
    [
        'name' => 'if/elif both true',
        'source' => 'cond.cc:119',
        'template' => '<?teng if 1?>first-branch<?teng elif 1?>second-branch<?teng endif?>',
        'expect' => 'first-branch',
    ],
    [
        'name' => 'if/elif second true',
        'source' => 'cond.cc:143',
        'template' => '<?teng if 0?>first-branch<?teng elif 1?>second-branch<?teng endif?>',
        'expect' => 'second-branch',
    ],
    [
        'name' => 'if/elif none true',
        'source' => 'cond.cc:155',
        'template' => '<?teng if 0?>first-branch<?teng elif 0?>second-branch<?teng endif?>',
        'expect' => '',
    ],
    [
        'name' => 'if/elif/elif third true',
        'source' => 'cond.cc:251',
        'template' => '<?teng if 0?>first-branch<?teng elif 0?>second-branch<?teng elif 1?>third-branch<?teng endif?>',
        'expect' => 'third-branch',
    ],
    [
        'name' => 'if/elif/elif second and third true',
        'source' => 'cond.cc:203',
        'template' => '<?teng if 0?>first-branch<?teng elif 1?>second-branch<?teng elif 1?>third-branch<?teng endif?>',
        'expect' => 'second-branch',
    ],
    [
        'name' => 'if/elif/else second true',
        'source' => 'cond.cc:311',
        'template' => '<?teng if 0?>first-branch<?teng elif 1?>second-branch<?teng else?>third-branch<?teng endif?>',
        'expect' => 'second-branch',
    ],
    [
        'name' => 'if/elif/else none true',
        'source' => 'cond.cc:323',
        'template' => '<?teng if 0?>first-branch<?teng elif 0?>second-branch<?teng else?>third-branch<?teng endif?>',
        'expect' => 'third-branch',
    ],
    [
        'name' => 'nested if: o1 true, a1 and a2 true',
        'source' => 'cond.cc:375',
        'template' => $nested,
        'data' => ['o1' => 1, 'o2' => 0, 'a1' => 1, 'a2' => 1],
        'expect' => 'aaa-first-branch',
    ],
    [
        'name' => 'nested if: o1 true, a2 true',
        'source' => 'cond.cc:388',
        'template' => $nested,
        'data' => ['o1' => 1, 'o2' => 0, 'a1' => 0, 'a2' => 1],
        'expect' => 'aaa-second-branch',
    ],
    [
        'name' => 'nested if: o2 true, none of nested true',
        'source' => 'cond.cc:472',
        'template' => $nested,
        'data' => ['o1' => 0, 'o2' => 1, 'b1' => 0, 'b2' => 0],
        'expect' => 'bbb-third-branch',
    ],
    [
        'name' => 'nested if: o1 and o2 false, c2 true',
        'source' => 'cond.cc:504',
        'template' => $nested,
        'data' => ['o1' => 0, 'o2' => 0, 'c1' => 0, 'c2' => 1],
        'expect' => 'ccc-second-branch',
    ],
    [
        'name' => 'nested if: o1 and o2 true, none of nested true',
        'source' => 'cond.cc:588',
        'template' => $nested,
        'data' => ['o1' => 1, 'o2' => 1, 'a1' => 0, 'a2' => 0],
        'expect' => 'aaa-third-branch',
    ],
    [
        'name' => 'if without condition takes else branch',
        'source' => 'cond.cc:613',
        'template' => '<?teng if ?>true-branch<?teng else?>false-branch<?teng endif?>',
        'expect' => 'false-branch',
        'notice' => 'Unexpected token: name=END, view=?>',
    ],
    [
        'name' => 'if with invalid expression takes else branch',
        'source' => 'cond.cc:638',
        'template' => '<?teng if **^**?>true-branch<?teng else?>false-branch<?teng endif?>',
        'expect' => 'false-branch',
        'notice' => 'Unexpected token: name=REPEAT, view=**',
    ],
    [
        'name' => 'elif without condition takes else branch',
        'source' => 'cond.cc:729',
        'template' => '<?teng if 0?>first-branch<?teng elif ?>second-branch<?teng else?>third-branch<?teng endif?>',
        'expect' => 'third-branch',
        'notice' => 'Unexpected token: name=END, view=?>',
    ],
    [
        'name' => 'unterminated if is discarded',
        'source' => 'cond.cc:843',
        'template' => '<?teng if 1?>true-branch',
        'expect' => '',
        'notice' => 'Missing <?teng endif?> closing directive',
    ],
    [
        'name' => 'if block crossing frag block is discarded',
        'source' => 'cond.cc:1079',
        'template' => '<?teng frag a?><?teng if 1?>true-branch<?teng endfrag?>a<?teng endif?>b',
        'data' => ['a' => [[]]],
        'expect' => 'ab',
        'notice' => 'The <?teng if?> block crosses the parent fragment block',
    ],
    [
        'name' => 'else before elif discards whole if',
        'source' => 'cond.cc:1317',
        'template' => '<?teng if 1?>true-branch<?teng else?>false-branch'
            . '<?teng elif 1?>elif-branch<?teng endif?>',
        'expect' => '',
        'notice' => 'Disordered elif/else branches',
    ],
    [
        'name' => 'excessive tokens in else are ignored',
        'source' => 'cond.cc:1485',
        'template' => '<?teng if 0?>true-branch<?teng else 1 ?>false-branch<?teng endif?>',
        'expect' => 'false-branch',
        'notice' => 'Ignoring invalid excessive tokens in <?teng else?>',
    ],
    [
        'name' => 'excessive tokens in endif are ignored',
        'source' => 'cond.cc:1510',
        'template' => '<?teng if 1?>true-branch<?teng endif 1?>',
        'expect' => 'true-branch',
        'notice' => 'Ignoring invalid excessive tokens in <?teng endif?>',
    ],
    [
        'name' => 'two consecutive ifs: f false, s true',
        'source' => 'cond.cc:1567',
        'template' => $twoIfs,
        'data' => ['f' => 0, 's' => 1],
        'expect' => 'before    1-false-branchbetween    2-true-branchafter',
    ],
    [
        'name' => 'two consecutive ifs: f true, s false',
        'source' => 'cond.cc:1587',
        'template' => $twoIfs,
        'data' => ['f' => 1, 's' => 0],
        'expect' => 'before    1-true-branchbetweenafter',
    ],
    [
        'name' => 'consecutive ifs with elif: all false',
        'source' => 'cond.cc:1904',
        'template' => $twoIfsElif,
        'data' => ['ff' => 0, 'fs' => 0, 's' => 0],
        'expect' => 'beforebetweenafter',
    ],
    [
        'name' => 'consecutive ifs with elif: elif branch',
        'source' => 'cond.cc:1938',
        'template' => $twoIfsElif,
        'data' => ['ff' => 0, 'fs' => 1, 's' => 1],
        'expect' => 'before    1-elif-branchbetween    2-true-branchafter',
    ],
];
