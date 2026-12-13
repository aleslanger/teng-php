dnl config.m4 for the teng PHP extension (PHP 8.1+, libteng 5)

PHP_ARG_WITH([teng],
  [for teng support],
  [AS_HELP_STRING([--with-teng@<:@=DIR@:>@],
    [Include Teng support. DIR is the libteng 5 install prefix; without it
    libteng is located with pkg-config on its default path])])

if test "$PHP_TENG" != "no"; then
  if test "$PHP_TENG" != "yes"; then
    dnl Meson installs the .pc file to lib/, lib64/ or a multiarch lib/ subdir
    for teng_pc_dir in "$PHP_TENG"/lib/pkgconfig "$PHP_TENG"/lib64/pkgconfig "$PHP_TENG"/lib/*/pkgconfig; do
      if test -d "$teng_pc_dir"; then
        PKG_CONFIG_PATH="$teng_pc_dir${PKG_CONFIG_PATH:+:$PKG_CONFIG_PATH}"
      fi
    done
    export PKG_CONFIG_PATH
  fi

  PKG_CHECK_MODULES([TENG], [libteng >= 5.0])

  dnl libteng is a static-only library: link its private deps (glib, pcre2) too
  TENG_STATIC_LIBS=`$PKG_CONFIG --static --libs libteng`
  PHP_EVAL_INCLINE([$TENG_CFLAGS])
  PHP_EVAL_LIBLINE([$TENG_STATIC_LIBS], [TENG_SHARED_LIBADD])

  PHP_REQUIRE_CXX()
  PHP_CXX_COMPILE_STDCXX([17], [mandatory], [PHP_TENG_STDCXX])
  PHP_ADD_LIBRARY([stdc++], [1], [TENG_SHARED_LIBADD])
  PHP_SUBST([TENG_SHARED_LIBADD])

  AC_DEFINE([HAVE_TENG], [1], [Whether the teng extension is enabled])

  PHP_NEW_EXTENSION([teng],
    [teng.cpp teng_data.cpp],
    [$ext_shared],,
    [-DZEND_ENABLE_STATIC_TSRMLS_CACHE=1 $PHP_TENG_STDCXX],
    [cxx])
fi
