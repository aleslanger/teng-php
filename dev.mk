# Development tasks. phpize generates the Makefile in this directory, so the
# tasks live here instead:  make -f dev.mk <target>
#
# Docker based (no local PHP headers or libteng needed):
#   image       build the test image (PHP_VERSION, PHP_VARIANT=cli|zts)
#   test        run the .phpt suite
#   valgrind    run the suite under valgrind
#   werror      build with -Wall -Wextra -Werror
#   asan        build with ASan + UBSan and run the suite
#   ci          all four checks above
#   matrix      the suite on every supported PHP version, NTS and ZTS
#   lint        actionlint and shellcheck on workflows and scripts
#   stub        regenerate teng_arginfo.h from teng.stub.php
# Release:
#   dist        source archive php_teng-<version>-src.tgz of HEAD
#   release-check TAG=vX.Y.Z

PHP_VERSION ?= 8.6
PHP_VARIANT ?= cli
PHP_VERSIONS ?= 8.1 8.2 8.3 8.4 8.5 8.6
PHP_VARIANTS ?= cli zts
IMAGE = tengphp:$(PHP_VERSION)-$(PHP_VARIANT)
DOCKER ?= docker
ACTIONLINT_IMAGE ?= rhysd/actionlint:1.7.12
SHELLCHECK_IMAGE ?= koalaman/shellcheck:v0.12.0

.PHONY: image test valgrind werror asan ci matrix lint stub dist release-check

image:
	$(DOCKER) build -f docker/Dockerfile \
		--build-arg PHP_VERSION=$(PHP_VERSION) \
		--build-arg PHP_VARIANT=$(PHP_VARIANT) -t $(IMAGE) .

test valgrind werror asan: image
	$(DOCKER) run --rm $(IMAGE) scripts/ci-check.sh $@

ci: image
	for check in test valgrind werror asan; do \
		$(DOCKER) run --rm $(IMAGE) scripts/ci-check.sh $$check || exit 1; \
	done

matrix:
	for version in $(PHP_VERSIONS); do \
		for variant in $(PHP_VARIANTS); do \
			$(MAKE) -f dev.mk test PHP_VERSION=$$version PHP_VARIANT=$$variant \
				|| exit 1; \
		done; \
	done

lint:
	$(DOCKER) run --rm -v "$(CURDIR):/repo" -w /repo $(ACTIONLINT_IMAGE) -color
	$(DOCKER) run --rm -v "$(CURDIR):/mnt" $(SHELLCHECK_IMAGE) scripts/*.sh

stub: image
	$(DOCKER) run --rm --user "$$(id -u):$$(id -g)" -v "$(CURDIR):/src" -w /src \
		$(IMAGE) php /usr/local/lib/php/build/gen_stub.php teng.stub.php

dist:
	scripts/release.sh dist

release-check:
	scripts/release.sh check "$(TAG)"
