<?php
// Ported from teng-lib/tests/expr-regex.cc. Kept apart from expr.inc: libteng
// runs regexes through PCRE2 JIT code, which valgrind reports as
// uninitialised reads, so a valgrind run flags only this file.

return [
    [
        'name' => 'regex: double division',
        'source' => 'expr-regex.cc:49',
        'template' => '${1.0 / 2.0 / 3.0}',
        'expect' => '0.166667',
    ],
    [
        'name' => 'regex: =~ matches',
        'source' => 'expr-regex.cc:69',
        'template' => '${\'ahoj\' =~ /.*/}',
        'expect' => '1',
    ],
    [
        'name' => 'regex: !~ without spaces (digraph)',
        'source' => 'expr-regex.cc:91',
        'template' => '${"str18"!~/./}',
        'expect' => '0',
    ],
    [
        'name' => 'regex: regex_replace with g flag',
        'source' => 'expr-regex.cc:123',
        'template' => '${regex_replace(\'foo bar\', /\\w+/g, \'($0)\')}',
        'expect' => '(foo) (bar)',
    ],
    [
        'name' => 'regex: regex-like text outside expression',
        'source' => 'expr-regex.cc:144',
        'template' => '/\\w\\n\\t\\s/',
        'expect' => '/\\w\\n\\t\\s/',
    ],
];
