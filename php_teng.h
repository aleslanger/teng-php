/*
 * Teng PHP extension -- bindings for the Teng templating engine.
 *
 * Copyright (c) 1997-2002 The PHP Group
 * Copyright (c) 2017-2026 Aleš Langer
 *
 * Authors: Ondrej Prochazka <ondra@firma.seznam.cz> (original extension),
 *          Aleš Langer (co-author: PHP 5.6 version tengphp5, PHP 8 and
 *          libteng 5 port)
 *
 * Licensed under the PHP License, version 4 (Modified BSD License),
 * see the LICENSE file.
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef PHP_TENG_H
#define PHP_TENG_H

extern zend_module_entry teng_module_entry;
#define phpext_teng_ptr &teng_module_entry

#define PHP_TENG_VERSION "2.0.0"

#ifdef ZTS
#include "TSRM.h"
#endif

ZEND_BEGIN_MODULE_GLOBALS(teng)
    char *template_root;
    char *default_dict;
    char *default_lang;
    char *default_config;
    char *default_skin;
    char *default_content_type;
    char *default_encoding;
    /* per-process (per-thread in ZTS) cache of engines keyed by template
     * root, so compiled templates survive across requests; owned by
     * teng.cpp, created in GINIT and destroyed in GSHUTDOWN */
    void *engine_cache;
ZEND_END_MODULE_GLOBALS(teng)

ZEND_EXTERN_MODULE_GLOBALS(teng)

#define TENG_G(v) ZEND_MODULE_GLOBALS_ACCESSOR(teng, v)

#if defined(ZTS) && defined(COMPILE_DL_TENG)
ZEND_TSRMLS_CACHE_EXTERN()
#endif

#endif /* PHP_TENG_H */
