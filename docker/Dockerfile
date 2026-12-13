# Builds libteng 5 and the teng PHP extension; runs the .phpt suite by default.
#
#   docker build -f docker/Dockerfile --build-arg PHP_VERSION=8.6 -t tengphp:8.6 .
#   docker build -f docker/Dockerfile --build-arg PHP_VARIANT=zts -t tengphp:8.6-zts .
#
# PHP_VARIANT selects the official image flavour: cli (NTS) or zts.
ARG PHP_VERSION=8.6
ARG PHP_VARIANT=cli
FROM php:${PHP_VERSION}-${PHP_VARIANT}

RUN apt-get update \
 && apt-get install -y --no-install-recommends \
        meson ninja-build flex bison pkg-config python3 git ca-certificates \
        g++ libglib2.0-dev libpcre2-dev valgrind \
 && rm -rf /var/lib/apt/lists/*

# libteng is a static-only library; it must be PIC to link into teng.so.
# The tag is checked against its commit, so that a moved tag fails the build
# (libteng's meson.build runs `git describe`, which needs the tag itself).
ARG TENG_REPO=https://github.com/seznam/teng.git
ARG TENG_REF=v5.0.13
ARG TENG_COMMIT=c4660af6845c068ec3c69401d2c9c56a80350568
RUN git clone -q --depth 1 --branch "${TENG_REF}" "${TENG_REPO}" /usr/src/teng \
 && test "$(git -C /usr/src/teng rev-parse HEAD)" = "${TENG_COMMIT}" \
 && meson setup /usr/src/teng/build /usr/src/teng \
        --prefix=/usr/local --buildtype=release -Db_staticpic=true \
 && meson compile -C /usr/src/teng/build \
 && meson install -C /usr/src/teng/build

WORKDIR /usr/src/tengphp
COPY . .

RUN phpize \
 && ./configure --with-teng \
 && make -j"$(nproc)" \
 && make install \
 && docker-php-ext-enable teng

ENV NO_INTERACTION=1 REPORT_EXIT_STATUS=1
CMD ["scripts/ci-check.sh", "test"]
