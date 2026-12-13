<?php
// Ported from teng-lib/tests/format.cc

return [
    [
        'name' => 'format nowhite',
        'source' => 'format.cc:50',
        'template' => " { \t <?teng format space='nowhite'?>"
            . " a  b  c <?teng endformat?> \t } ",
        'expect' => " { \t abc \t } ",
    ],
    [
        'name' => 'format onespace',
        'source' => 'format.cc:67',
        'template' => " { \t <?teng format space='onespace'?>"
            . " a  b  c <?teng endformat?> \t } ",
        'expect' => " { \t  a b c  \t } ",
    ],
    [
        'name' => 'format striplines',
        'source' => 'format.cc:84',
        'template' => " { \t <?teng format space='striplines'?>"
            . " a \n b \n c <?teng endformat?> \t } ",
        'expect' => " { \t  a\nb\nc  \t } ",
    ],
    [
        'name' => 'format joinlines',
        'source' => 'format.cc:101',
        'template' => " { \t <?teng format space='joinlines'?>"
            . " a \n b \n c <?teng endformat?> \t } ",
        'expect' => " { \t  a b c  \t } ",
    ],
    [
        'name' => 'format nowhitelines',
        'source' => 'format.cc:118',
        'template' => " { \t <?teng format space='nowhitelines'?>"
            . " a \n\n b \n  \n c <?teng endformat?> \t } ",
        'expect' => " { \t  a \n b \n c  \t } ",
    ],
    [
        'name' => 'unclosed format directive',
        'source' => 'format.cc:139',
        'template' => '{<?teng format space=\'onespace\'?>  }  ',
        'expect' => '{ } ',
        'notice' => 'The closing directive of this <?teng format?> directive is missing',
    ],
    [
        'name' => 'unclosed format directive wrapping closed one',
        'source' => 'format.cc:166',
        'template' => '<?teng format space=\'nospace\'?>  (  '
            . '{<?teng format space=\'onespace\'?>  }  <?teng endformat?>'
            . '  )  ',
        'expect' => '({ } )',
    ],
    [
        'name' => 'closed and next unclosed format directive',
        'source' => 'format.cc:192',
        'template' => '<?teng format space=\'nospace\'?>  (  <?teng endformat?>  )  '
            . '{<?teng format space=\'onespace\'?>  }  ',
        'expect' => '(  )  { } ',
    ],
    [
        'name' => 'two unclosed format blocks',
        'source' => 'format.cc:218',
        'template' => '<?teng format space=\'nospace\'?>  (    )  '
            . '{<?teng format space=\'onespace\'?>  }  ',
        'expect' => '(){ } ',
    ],
    [
        'name' => 'format directive without options is ignored',
        'source' => 'format.cc:253',
        'template' => '#<?teng format?>  &  <?teng endformat?>#',
        'expect' => '#  &  #',
        'notice' => 'The <?teng format?> directive must contain at least one option',
    ],
    [
        'name' => 'format directive with error before options is ignored',
        'source' => 'format.cc:279',
        'template' => '#<?teng format 1 space=\'nospace\'?>  &  <?teng endformat?>#',
        'expect' => '#  &  #',
        'notice' => 'Invalid excessive tokens in <?teng format?> directive found',
    ],
    [
        'name' => 'format directive with non-string space option',
        'source' => 'format.cc:329',
        'template' => '#<?teng format space=1?>  &  <?teng endformat?>#',
        'expect' => '#  &  #',
        'notice' => 'Formatting block has no effect; option \'space\' is not string',
    ],
    [
        'name' => 'endformat with excessive tokens',
        'source' => 'format.cc:380',
        'template' => '#<?teng format space=\'nospace\'?>  &  <?teng endformat 1?>#',
        'expect' => '#&#',
        'notice' => 'Ignoring invalid excessive tokens in <?teng endformat?> directive',
    ],
    [
        'name' => 'endformat with options',
        'source' => 'format.cc:405',
        'template' => '#<?teng format space=\'nospace\'?>  &  <?teng endformat a=1?>#',
        'expect' => '#&#',
        'notice' => 'This directive doesn\'t accept any options; ignoring them',
    ],
    [
        'name' => 'endformat closing unopened block',
        'source' => 'format.cc:430',
        'template' => '{<?teng endformat?>}',
        'expect' => '{}',
        'notice' => 'The <?teng endformat?> directive closes unopened format block',
    ],
    [
        'name' => 'format after endformat closing unopened block',
        'source' => 'format.cc:478',
        'template' => '{<?teng endformat?>}'
            . '{  <?teng format space=\'nospace\'?>  <?teng endformat?>  }',
        'expect' => '{}{    }',
    ],
    [
        'name' => 'format before endformat closing unopened block',
        'source' => 'format.cc:500',
        'template' => '{  <?teng format space=\'nospace\'?>  <?teng endformat?>  }'
            . '{<?teng endformat?>}',
        'expect' => '{    }{}',
    ],
];
