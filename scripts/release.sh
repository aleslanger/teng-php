#!/bin/sh
# Release helpers; the version comes from PHP_TENG_VERSION in php_teng.h.
#
#   scripts/release.sh version          print the extension version
#   scripts/release.sh check TAG        TAG must be v<version>, and the
#                                       ChangeLog must start with a dated
#                                       entry for that version
#   scripts/release.sh notes            print the newest ChangeLog entry
#   scripts/release.sh dist [DIR]       write DIR/php_teng-<version>-src.tgz
#                                       from HEAD (git archive)
set -eu
cd "$(dirname "$0")/.."

version() {
    sed -n 's/^#define PHP_TENG_VERSION "\(.*\)"$/\1/p' php_teng.h
}

# ChangeLog entries: "<version>", "Released: <date>", text, blank line.
changelog_head() {
    awk 'NR == 1, /^$/' ChangeLog
}

fail() {
    echo "release: $*" >&2
    exit 1
}

case "${1:-}" in
version)
    version
    ;;
check)
    tag="${2:?usage: $0 check TAG}"
    v="$(version)"
    [ -n "$v" ] || fail "PHP_TENG_VERSION not found in php_teng.h"
    [ "$tag" = "v$v" ] || fail "tag $tag does not match PHP_TENG_VERSION $v"
    [ "$(sed -n 1p ChangeLog)" = "$v" ] || fail "ChangeLog does not start with $v"
    sed -n 2p ChangeLog | grep -Eq '^Released: [0-9]{4}-[0-9]{2}-[0-9]{2}$' \
        || fail "ChangeLog entry $v has no release date (Released: YYYY-MM-DD)"
    echo "release $v: ok"
    ;;
notes)
    changelog_head | sed '1,2d;/^$/d'
    ;;
dist)
    dir="${2:-.}"
    v="$(version)"
    out="$dir/php_teng-$v-src.tgz"
    git archive --format=tar.gz --prefix="php_teng-$v/" -o "$out" HEAD
    echo "$out"
    ;;
*)
    echo "usage: $0 version|check TAG|notes|dist [DIR]" >&2
    exit 2
    ;;
esac
