#!/bin/sh
# Runs one CI check inside the build container (see docker/Dockerfile).
#
#   scripts/ci-check.sh test       the .phpt suite
#   scripts/ci-check.sh valgrind   the suite under valgrind
#   scripts/ci-check.sh werror     rebuild with -Wall -Wextra -Werror
#   scripts/ci-check.sh asan       rebuild with ASan + UBSan and run the suite
set -eu

# libteng's PCRE2 JIT code cannot be instrumented by valgrind, which reports
# it as uninitialised reads ("Conditional jump ... uninitialised value" in
# ??? frames). The regex scenarios run in the plain "test" check instead.
VALGRIND_EXCLUDED="tests/032_teng_expr_regex.phpt"
WARNING_FLAGS="-O2 -Wall -Wextra -Werror"
SANITIZER_FLAGS="-O1 -g -fno-omit-frame-pointer -fsanitize=address,undefined -fno-sanitize-recover=undefined"

export NO_INTERACTION=1 REPORT_EXIT_STATUS=1

rebuild() {
    make clean >/dev/null
    make -j"$(nproc)" CFLAGS="$1" CXXFLAGS="$1" LDFLAGS="${2:-}"
}

case "${1:-}" in
test)
    make test
    ;;
valgrind)
    tests=""
    for t in tests/*.phpt; do
        [ "$t" = "$VALGRIND_EXCLUDED" ] || tests="$tests $t"
    done
    make test TESTS="-m$tests"
    ;;
werror)
    rebuild "$WARNING_FLAGS"
    ;;
asan)
    rebuild "$SANITIZER_FLAGS" "-fsanitize=address,undefined"
    # PHP itself is not instrumented: preload the runtime, bypass the Zend
    # allocator so ASan sees every allocation, and leave leak checking to
    # the valgrind job (PHP keeps allocations until shutdown).
    LD_PRELOAD="$(g++ -print-file-name=libasan.so) $(g++ -print-file-name=libubsan.so)"
    USE_ZEND_ALLOC=0 ZEND_DONT_UNLOAD_MODULES=1
    ASAN_OPTIONS=detect_leaks=0:abort_on_error=1
    UBSAN_OPTIONS=print_stacktrace=1:halt_on_error=1
    export LD_PRELOAD USE_ZEND_ALLOC ZEND_DONT_UNLOAD_MODULES ASAN_OPTIONS UBSAN_OPTIONS

    # make sure the instrumented build is the one that gets loaded
    nm -D modules/teng.so | grep -q __asan_report
    php -n -d extension="$PWD/modules/teng.so" \
        -r 'exit(extension_loaded("teng") ? 0 : 1);'
    make test
    ;;
*)
    echo "usage: $0 test|valgrind|werror|asan" >&2
    exit 2
    ;;
esac
