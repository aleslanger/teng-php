<?php
// Ported from teng-lib/tests/ctype.cc

return [
    [
        'name' => 'ctype block switches to application/x-sh',
        'source' => 'ctype.cc:50',
        'template' => '${danger}<?teng ctype \'application/x-sh\'?>'
            . '${danger}<?teng endctype?>${danger}',
        'data' => ['danger' => '&<>"'],
        'expect' => '&amp;&lt;&gt;&quot;&<>"&amp;&lt;&gt;&quot;',
    ],
    [
        'name' => 'unknown ctype falls back to top content type',
        'source' => 'ctype.cc:70',
        'template' => '${danger}<?teng ctype \'unknown/unknown\'?>'
            . '${danger}<?teng endctype?>${danger}',
        'data' => ['danger' => '&<>"'],
        'expect' => '&amp;&lt;&gt;&quot;'
            . '&amp;&lt;&gt;&quot;&amp;&lt;&gt;&quot;',
        'notice' => 'Invalid content type \'unknown/unknown\'; using top instead',
    ],
    [
        'name' => 'unclosed ctype directive',
        'source' => 'ctype.cc:100',
        'template' => '${amp}<?teng ctype \'application/x-sh\'?>${amp}',
        'data' => ['amp' => '&'],
        'expect' => '&amp;&',
        'notice' => 'The closing directive of this <?teng ctype?> directive is missing',
    ],
    [
        'name' => 'unclosed ctype directive wrapping closed one',
        'source' => 'ctype.cc:128',
        'template' => '<?teng ctype \'text/html\'?>${amp}'
            . '<?teng ctype \'application/x-sh\'?>${amp}<?teng endctype?>'
            . '${amp}',
        'data' => ['amp' => '&'],
        'expect' => '&amp;&&amp;',
    ],
    [
        'name' => 'closed x-sh ctype and next unclosed html ctype',
        'source' => 'ctype.cc:155',
        'template' => '${amp}<?teng ctype \'x-sh\'?>${amp}<?teng endctype?>'
            . '${amp}<?teng ctype \'text/html\'?>${amp}',
        'data' => ['amp' => '&'],
        'expect' => '&amp;&&amp;&amp;',
    ],
    [
        'name' => 'two unclosed ctype blocks',
        'source' => 'ctype.cc:182',
        'template' => '${amp}<?teng ctype \'application/x-sh\'?>${amp}'
            . '<?teng ctype \'text/html\'?>${amp}',
        'data' => ['amp' => '&'],
        'expect' => '&amp;&&amp;',
    ],
    [
        'name' => 'ctype directive without content type',
        'source' => 'ctype.cc:218',
        'template' => '#<?teng ctype?>${amp}<?teng endctype?>#',
        'data' => ['amp' => '&'],
        'expect' => '#&amp;#',
        'notice' => 'The <?teng ctype?> directive must contain content type name',
    ],
    [
        'name' => 'ctype directive with error before name',
        'source' => 'ctype.cc:245',
        'template' => '#<?teng ctype 1 \'application/x-sh\'?>${amp}<?teng endctype?>#',
        'data' => ['amp' => '&'],
        'expect' => '#&amp;#',
        'notice' => 'Invalid or excessive tokens in <?teng ctype?> directive',
    ],
    [
        'name' => 'ctype directive with error after name',
        'source' => 'ctype.cc:271',
        'template' => '#<?teng ctype \'applicaton/x-sh\' 1?>  &  <?teng endctype?>#',
        'data' => ['amp' => '&'],
        'expect' => '#  &  #',
    ],
    [
        'name' => 'endctype with excessive tokens',
        'source' => 'ctype.cc:302',
        'template' => '#<?teng ctype \'application/x-sh\'?>${amp}<?teng endctype 1?>#',
        'data' => ['amp' => '&'],
        'expect' => '#&#',
        'notice' => 'Ignoring invalid excessive tokens in <?teng endctype?> directive',
    ],
    [
        'name' => 'endctype with options',
        'source' => 'ctype.cc:330',
        'template' => '#<?teng ctype \'application/x-sh\'?>'
            . '${amp}'
            . '<?teng endctype a=1?>#',
        'data' => ['amp' => '&'],
        'expect' => '#&#',
        'notice' => 'This directive doesn\'t accept any options; ignoring them',
    ],
    [
        'name' => 'endctype closing unopened block',
        'source' => 'ctype.cc:356',
        'template' => '{<?teng endctype?>}',
        'data' => ['amp' => '&'],
        'expect' => '{}',
        'notice' => 'The <?teng endctype?> directive closes unopened ctype block',
    ],
    [
        'name' => 'ctype after endctype closing unopened block',
        'source' => 'ctype.cc:406',
        'template' => '{<?teng endctype?>${amp}}'
            . '{<?teng ctype \'application/x-sh\'?>${amp}<?teng endctype?>}',
        'data' => ['amp' => '&'],
        'expect' => '{&amp;}{&}',
    ],
    [
        'name' => 'ctype before endctype closing unopened block',
        'source' => 'ctype.cc:429',
        'template' => '{<?teng ctype \'application/x-sh\'?>${amp}<?teng endctype?>}'
            . '{<?teng endctype?>${amp}}',
        'data' => ['amp' => '&'],
        'expect' => '{&}{&amp;}',
    ],
];
