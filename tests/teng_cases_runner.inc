<?php
/*
 * Runs ported libteng scenarios through the PHP API.
 *
 * A case file returns a list of cases:
 *   name     string  description
 *   source   string  origin in the libteng test suite (file.cc:line)
 *   template string  template source (or)
 *   file     string  template file, relative to tests/teng-fixtures
 *   data     array   data tree in teng_add_fragment() array format
 *   options  array   generation options, merged over the defaults below
 *   expect   string  expected page (or)
 *   contains string[] substrings the page must contain
 *   notice   string  optional substring expected in one of the notices
 *   no_notices bool  optional; the page must render without any notice
 *
 * The defaults mirror g()/gFromFile() in libteng's tests/utils.h.
 */

const TENG_CASE_DEFAULTS = [
    'config' => 'teng.conf',
    'dict' => 'dict.txt',
    'content_type' => 'text/html',
    'encoding' => 'utf-8',
];

function teng_run_cases(string $caseFile): void
{
    $teng = teng_init(__DIR__ . '/teng-fixtures');
    $cases = require $caseFile;
    $failed = 0;

    foreach ($cases as $case) {
        $notices = [];
        set_error_handler(function (int $no, string $msg) use (&$notices) {
            $notices[] = $msg;
            return true;
        });
        $options = ($case['options'] ?? []) + TENG_CASE_DEFAULTS;
        $data = $case['data'] ?? [];
        $out = isset($case['file'])
            ? teng_page_string($teng, $case['file'], $data, $options)
            : teng_page_string_from_string($teng, $case['template'], $data, $options);
        restore_error_handler();

        $problems = [];
        if (array_key_exists('expect', $case) && $out !== $case['expect']) {
            $problems[] = 'expected ' . var_export($case['expect'], true)
                . ', got ' . var_export($out, true);
        }
        foreach ($case['contains'] ?? [] as $needle) {
            if (!is_string($out) || !str_contains($out, $needle)) {
                $problems[] = 'output lacks ' . var_export($needle, true)
                    . ', got ' . var_export($out, true);
            }
        }
        if (!empty($case['no_notices']) && $notices) {
            $problems[] = 'unexpected notices ' . var_export($notices, true);
        }
        if (isset($case['notice']) && !teng_any_contains($notices, $case['notice'])) {
            $problems[] = 'missing notice ' . var_export($case['notice'], true)
                . ', got ' . var_export($notices, true);
        }

        if ($problems) {
            $failed++;
            echo "FAIL {$case['name']} [{$case['source']}]\n";
            foreach ($problems as $problem) {
                echo "     $problem\n";
            }
        }
    }
    echo count($cases), " cases, $failed failed\n";
}

function teng_any_contains(array $haystacks, string $needle): bool
{
    foreach ($haystacks as $haystack) {
        if (str_contains($haystack, $needle)) {
            return true;
        }
    }
    return false;
}
