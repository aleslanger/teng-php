<?php

/**
 * @generate-class-entries
 * @undocumentable
 * @generate-legacy-arginfo 80100
 */

/**
 * @strict-properties
 * @not-serializable
 */
final class Teng
{
}

/**
 * @strict-properties
 * @not-serializable
 */
final class TengFragment
{
}

function teng_init(?string $template_root = null): Teng|false {}

function teng_release(Teng $teng): bool {}

function teng_create_data_root(array $data = []): TengFragment|false {}

function teng_release_data(TengFragment $data): bool {}

function teng_add_fragment(TengFragment $parent, string $name, array $data = []): TengFragment|false {}

function teng_page_string(
    Teng $teng,
    string $template_path,
    TengFragment|array|null $data = null,
    ?array $options = null
): string|false {}

function teng_page_string_from_string(
    Teng $teng,
    string $template_string,
    TengFragment|array|null $data = null,
    ?array $options = null
): string|false {}

function teng_dict_lookup(
    Teng $teng,
    string $key,
    ?string $dict = null,
    ?string $lang = null,
    ?string $config = null
): string|false {}

/** @return array<string, string> */
function teng_list_content_types(): array {}
