<?php
/*
 * Library fixture templates rendered directly as template files
 * (teng_page_string), not only reached through extends/include.
 */
return [
    [
        'name' => 'include relative to the template root succeeds',
        'source' => 'incl.cc:252',
        'file' => 'subdir/include_test_success.html',
        'contains' => ['<html>', '<head><title>Head file</title></head>', '<body></body>'],
        'no_notices' => true,
    ],
    [
        'name' => 'include relative to the including file fails',
        'source' => 'incl.cc:234',
        'file' => 'subdir/include_test_fail.html',
        'contains' => ['<html>', '<body></body>'],
        'notice' => "(file 'subdir/include_test_fail.html', line 2, column 0) "
            . "'Error reading file 'head.html'",
    ],
    [
        'name' => 'override-one.html rendered directly equals the inline extends',
        'source' => 'inheritance.cc:353 (same expected page)',
        'file' => 'override-one.html',
        'expect' => '<htm><head>head</head><body>base</body></html>',
        'no_notices' => true,
    ],
    [
        'name' => 'override-empty.html rendered directly equals the inline extends',
        'source' => 'inheritance.cc:246 (same expected page)',
        'file' => 'override-empty.html',
        'expect' => '<htm><head></head><body>base</body></html>',
        'no_notices' => true,
    ],
];
