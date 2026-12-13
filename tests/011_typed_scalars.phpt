--TEST--
teng: PHP int and float are passed as numbers, other scalars as strings
--EXTENSIONS--
teng
--FILE--
<?php
$teng = teng_init();
$data = ['i' => 5, 'neg' => -3, 'f' => 1.25, 'whole' => 2.0, 'long' => 0.1234567,
         's' => '5', 't' => true, 'n' => null];
foreach (['${i + 1}', '${i < 10}', '${i * 2}', '${neg - 1}', '${isnumber(i)}',
          '${f * 2}', '${whole}', '${long}', '${isnumber(f)}',
          '${s}', '${isnumber(s)}', '${t}', '[${n}]'] as $tpl) {
    echo $tpl, ' => ', teng_page_string_from_string($teng, $tpl, $data), "\n";
}
// nested fragments get typed values too
echo teng_page_string_from_string($teng,
    '<?teng frag row?>${n + 1};<?teng endfrag?>', ['row' => [['n' => 1], ['n' => 41]]]), "\n";
?>
--EXPECT--
${i + 1} => 6
${i < 10} => 1
${i * 2} => 10
${neg - 1} => -4
${isnumber(i)} => 1
${f * 2} => 2.5
${whole} => 2.0
${long} => 0.123457
${isnumber(f)} => 1
${s} => 5
${isnumber(s)} => 0
${t} => 1
[${n}] => []
2;42;
