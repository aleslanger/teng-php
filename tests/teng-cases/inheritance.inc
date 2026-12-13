<?php
// Ported from teng-lib/tests/inheritance.cc. The C++ suite renders inline
// templates that extend the fixture files (base.html, override-*.html,
// base-nested-define.html); it never renders those files directly.
return [
    [
        'name' => 'define block without extends is rendered in place',
        'source' => 'inheritance.cc:49',
        'template' => '<?format space=\'nospace\'?>'
            . 'before'
            . '<?define block body?>'
            . 'some-data'
            . '<?enddefine block?>'
            . 'after'
            . '<?endformat?>',
        'data' => [],
        'expect' => 'beforesome-dataafter',
    ],
    [
        'name' => 'both blocks overridden by simple text',
        'source' => 'inheritance.cc:77',
        'template' => '<?format space=\'nospace\'?>'
            . '<?extends file=\'base.html\'?>'
            . '    <?override block body?>'
            . '        overriden'
            . '    <?endoverride block?>'
            . '    <?override block head?>'
            . '        <meta>'
            . '    <?endoverride block?>'
            . '<?endextends?>'
            . '<?endformat?>',
        'data' => [],
        'expect' => '<htm><head><meta></head><body>overriden</body></html>',
    ],
    [
        'name' => 'both blocks overridden by expressions',
        'source' => 'inheritance.cc:100',
        'template' => '<?format space=\'nospace\'?>'
            . '<?extends file=\'base.html\'?>'
            . '    <?override block body?>'
            . '        <?expr\'overr\'?>${\'iden\'}'
            . '    <?endoverride block?>'
            . '    <?override block head?>'
            . '        %{\'<meta>\'}'
            . '    <?endoverride block?>'
            . '<?endextends?>'
            . '<?endformat?>',
        'data' => [],
        'expect' => '<htm><head><meta></head><body>overriden</body></html>',
    ],
    [
        'name' => 'only one block overridden, base used for the other',
        'source' => 'inheritance.cc:123',
        'template' => '<?format space=\'nospace\'?>'
            . '<?extends file=\'base.html\'?>'
            . '    <?override block head?>'
            . '        <meta>'
            . '    <?endoverride block?>'
            . '<?endextends?>'
            . '<?endformat?>',
        'data' => [],
        'expect' => '<htm><head><meta></head><body>base</body></html>',
    ],
    [
        'name' => 'overriding block with escaped text',
        'source' => 'inheritance.cc:143',
        'template' => '<?format space=\'nospace\'?>'
            . '<?extends file=\'base.html\'?>'
            . '    <?override block body?><\\?aaa?\\><?endoverride block?>'
            . '<?endextends?>'
            . '<?endformat?>',
        'data' => [],
        'expect' => '<htm><head></head><body><?aaa?></body></html>',
    ],
    [
        'name' => 'both overridden blocks call super block',
        'source' => 'inheritance.cc:170',
        'template' => '<?format space=\'nospace\'?>'
            . '<?extends file=\'base.html\'?>'
            . '    <?override block body?>'
            . '        ==<?super block?>=='
            . '    <?endoverride block?>'
            . '    <?override block head?>'
            . '        ==<?super block?>=='
            . '    <?endoverride block?>'
            . '<?endextends?>'
            . '<?endformat?>',
        'data' => [],
        'expect' => '<htm><head>====</head><body>==base==</body></html>',
    ],
    [
        'name' => 'super block called twice',
        'source' => 'inheritance.cc:216',
        'template' => '<?format space=\'nospace\'?>'
            . '<?extends file=\'base.html\'?>'
            . '    <?override block body?>'
            . '        ==<?super block?>=='
            . '        ==<?super block?>=='
            . '    <?endoverride block?>'
            . '<?endextends?>'
            . '<?endformat?>',
        'data' => [],
        'expect' => '<htm><head></head><body>==base====base==</body></html>',
    ],
    [
        'name' => 'chain through override-empty.html without overrides',
        'source' => 'inheritance.cc:246',
        'template' => '<?format space=\'nospace\'?>'
            . '<?extends file=\'override-empty.html\'?>'
            . '<?endextends?>'
            . '<?endformat?>',
        'data' => [],
        'expect' => '<htm><head></head><body>base</body></html>',
    ],
    [
        'name' => 'chain through override-empty.html with super',
        'source' => 'inheritance.cc:306',
        'template' => '<?format space=\'nospace\'?>'
            . '<?extends file=\'override-empty.html\'?>'
            . '    <?override block head?>'
            . '        ==<?super?>=='
            . '    <?endoverride block?>'
            . '<?endextends?>'
            . '<?endformat?>',
        'data' => [],
        'expect' => '<htm><head>====</head><body>base</body></html>',
    ],
    [
        'name' => 'chain through override-one.html without overrides',
        'source' => 'inheritance.cc:353',
        'template' => '<?format space=\'nospace\'?>'
            . '<?extends file=\'override-one.html\'?>'
            . '<?endextends?>'
            . '<?endformat?>',
        'data' => [],
        'expect' => '<htm><head>head</head><body>base</body></html>',
    ],
    [
        'name' => 'chain through override-one.html with super calls direct predecessor',
        'source' => 'inheritance.cc:413',
        'template' => '<?format space=\'nospace\'?>'
            . '<?extends file=\'override-one.html\'?>'
            . '    <?override block head?>'
            . '        ==<?super?>=='
            . '    <?endoverride block?>'
            . '<?endextends?>'
            . '<?endformat?>',
        'data' => [],
        'expect' => '<htm><head>==head==</head><body>base</body></html>',
    ],
    [
        'name' => 'chain through override-two.html without overrides',
        'source' => 'inheritance.cc:460',
        'template' => '<?format space=\'nospace\'?>'
            . '<?extends file=\'override-two.html\'?>'
            . '<?endextends?>'
            . '<?endformat?>',
        'data' => [],
        'expect' => '<htm><head>head</head><body>body</body></html>',
    ],
    [
        'name' => 'chain through override-two.html, both blocks call super',
        'source' => 'inheritance.cc:540',
        'template' => '<?format space=\'nospace\'?>'
            . '<?extends file=\'override-two.html\'?>'
            . '    <?override block head?>'
            . '        ==<?super?>=='
            . '    <?endoverride block?>'
            . '    <?override block body?>'
            . '        ==<?super?>=='
            . '    <?endoverride block?>'
            . '<?endextends?>'
            . '<?endformat?>',
        'data' => [],
        'expect' => '<htm><head>==head==</head><body>==body==</body></html>',
    ],
    [
        'name' => 'chain through override-super.html without overrides',
        'source' => 'inheritance.cc:567',
        'template' => '<?format space=\'nospace\'?>'
            . '<?extends file=\'override-super.html\'?>'
            . '<?endextends?>'
            . '<?endformat?>',
        'data' => [],
        'expect' => '<htm><head>head</head><body>--base--</body></html>',
    ],
    [
        'name' => 'chain through override-super.html, both blocks call super',
        'source' => 'inheritance.cc:647',
        'template' => '<?format space=\'nospace\'?>'
            . '<?extends file=\'override-super.html\'?>'
            . '    <?override block head?>'
            . '        ==<?super?>=='
            . '    <?endoverride block?>'
            . '    <?override block body?>'
            . '        ==<?super?>=='
            . '    <?endoverride block?>'
            . '<?endextends?>'
            . '<?endformat?>',
        'data' => [],
        'expect' => '<htm><head>==head==</head><body>==--base--==</body></html>',
    ],
    [
        'name' => 'base with nested defines, no overrides',
        'source' => 'inheritance.cc:679',
        'template' => '<?format space=\'nospace\'?>'
            . '<?extends file=\'base-nested-define.html\'?>'
            . '<?endextends?>'
            . '<?endformat?>',
        'data' => [],
        'expect' => '<htm><head>=TITLE=</head><body></body></html>',
    ],
    [
        'name' => 'base with nested defines, nested block overridden',
        'source' => 'inheritance.cc:696',
        'template' => '<?format space=\'nospace\'?>'
            . '<?extends file=\'base-nested-define.html\'?>'
            . '    <?override block title?>'
            . '        nice-title'
            . '    <?endoverride block?>'
            . '<?endextends?>'
            . '<?endformat?>',
        'data' => [],
        'expect' => '<htm><head>=nice-title=</head><body></body></html>',
    ],
    [
        'name' => 'base with nested defines, outer and nested overridden',
        'source' => 'inheritance.cc:736',
        'template' => '<?format space=\'nospace\'?>'
            . '<?extends file=\'base-nested-define.html\'?>'
            . '    <?override block head?>'
            . '        that\'s head'
            . '    <?endoverride block?>'
            . '    <?override block title?>'
            . '        hidden-title'
            . '    <?endoverride block?>'
            . '<?endextends?>'
            . '<?endformat?>',
        'data' => [],
        'expect' => '<htm><head>that\'shead</head><body></body></html>',
    ],
    [
        'name' => 'middle template defines new block, no overrides',
        'source' => 'inheritance.cc:763',
        'template' => '<?format space=\'nospace\'?>'
            . '<?extends file=\'override-define.html\'?>'
            . '<?endextends?>'
            . '<?endformat?>',
        'data' => [],
        'expect' => '<htm><head><title>unknown</title></head><body>base</body></html>',
    ],
    [
        'name' => 'middle template defines new block, top-level overrides it',
        'source' => 'inheritance.cc:780',
        'template' => '<?format space=\'nospace\'?>'
            . '<?extends file=\'override-define.html\'?>'
            . '    <?override block title?>'
            . '        nice-title'
            . '    <?endoverride block?>'
            . '<?endextends?>'
            . '<?endformat?>',
        'data' => [],
        'expect' => '<htm><head><title>nice-title</title></head><body>base</body></html>',
    ],
    [
        'name' => 'nested extends block is reported and ignored',
        'source' => 'inheritance.cc:852',
        'template' => '<?format space=\'nospace\'?>'
            . '<?extends file=\'base.html\'?>'
            . '    <?extends file=\'base.html\'?>'
            . '    <?endextends?>'
            . '<?endextends?>'
            . '<?endformat?>',
        'data' => [],
        'expect' => '<htm><head></head><body>base</body></html>',
        'notice' => 'There is already open extends block',
    ],
    [
        'name' => 'unclosed extends block renders nothing',
        'source' => 'inheritance.cc:903',
        'template' => '<?format space=\'nospace\'?>'
            . '<?extends file=\'base.html\'?>'
            . '    <?override block head?>'
            . '        that\'s head'
            . '    <?endoverride block?>'
            . '<?endformat?>',
        'data' => [],
        'expect' => '',
        'notice' => 'The unclosed <?teng extends?>; ignoring it',
    ],
    [
        'name' => 'override block outside of extends is reported',
        'source' => 'inheritance.cc:1021',
        'template' => '<?format space=\'nospace\'?>'
            . '<?extends file=\'base.html\'?>'
            . '<?endextends?>'
            . '<?override block head?>'
            . '<?endoverride block?>'
            . '<?endformat?>',
        'data' => [],
        'expect' => '<htm><head></head><body>base</body></html>',
        'notice' => 'The misplaced OVERRIDE_BLOCK token',
    ],
];
