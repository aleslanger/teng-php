--TEST--
teng: dictionary lookup hit, language fallback, miss and empty dictionary (as in PHP 5)
--EXTENSIONS--
teng
--INI--
teng.default_dict=
--FILE--
<?php
$teng = teng_init(__DIR__ . '/fixtures');
var_dump(teng_dict_lookup($teng, 'greeting', 'dict.txt'));
var_dump(teng_dict_lookup($teng, 'greeting', 'dict.txt', 'cs'));
var_dump(teng_dict_lookup($teng, 'nope', 'dict.txt', 'cs'));
var_dump(teng_dict_lookup($teng, 'greeting'));
ini_set('teng.default_dict', 'dict.txt');
ini_set('teng.default_lang', 'cs');
var_dump(teng_dict_lookup($teng, 'greeting'));
?>
--EXPECTF--
string(11) "hello world"
string(10) "ahoj svete"

Notice: teng_dict_lookup(): Dictionary lookup failed, dict='dict.txt', lang='cs', key='nope'. in %s on line %d
bool(false)

Notice: teng_dict_lookup(): Dictionary lookup failed, dict='', lang='', key='greeting'. in %s on line %d
bool(false)
string(10) "ahoj svete"
