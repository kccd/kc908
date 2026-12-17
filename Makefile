# VERSION names the firmware here, but the kernel uses it for its major
# version. Keep it out of both the environment and recursive make flags.
unexport VERSION
MAKEOVERRIDES := $(filter-out VERSION=%,$(MAKEOVERRIDES))

.PHONY: all package verify apps doctor test test-sdk
all: package

package: export KC908_PACKAGE_VERSION := $(value VERSION)
package:
	@test -n "$$KC908_PACKAGE_VERSION" || { echo "Specify a firmware version: make VERSION=1.2.3" >&2; exit 2; }
	python3 -B user-test/build.py --version "$$KC908_PACKAGE_VERSION"

verify:
	python3 -B user-test/build.py --verify

apps:
	python3 -B user-test/build.py --apps

doctor:
	python3 -B user-test/build.py --doctor

test:
	python3 -B -m unittest discover -s user-test -p 'test_*.py'

test-sdk:
	python3 -B user-test/sdk_smoke.py

.PHONY: board package-board
board:
	sh user-test/build_board.sh

package-board: export KC908_PACKAGE_VERSION := $(value VERSION)
package-board:
	@test -n "$$KC908_PACKAGE_VERSION" || { echo "Specify VERSION" >&2; exit 2; }
	python3 -B user-test/build.py --build-board --version "$$KC908_PACKAGE_VERSION"

# Only a command-line setting can select hardware overrides.
override KC908_CUSTOM_FLAG :=
ifeq ($(origin CUSTOM_FIRMWARE),command line)
ifeq ($(CUSTOM_FIRMWARE),1)
override KC908_CUSTOM_FLAG := --custom-firmware
ifneq ($(MAKECMDGOALS),package-github)
$(error CUSTOM_FIRMWARE=1 requires package-github)
endif
else ifneq ($(CUSTOM_FIRMWARE),0)
$(error CUSTOM_FIRMWARE must be 0 or 1)
endif
endif
unexport CUSTOM_FIRMWARE
MAKEOVERRIDES := $(filter-out CUSTOM_FIRMWARE=%,$(MAKEOVERRIDES))

.PHONY: package-github
package-github: export KC908_PACKAGE_VERSION := $(value VERSION)
package-github:
	@test -n "$$KC908_PACKAGE_VERSION" || { echo "Specify VERSION" >&2; exit 2; }
	python3 -B user-test/build.py --github $(KC908_CUSTOM_FLAG) --version "$$KC908_PACKAGE_VERSION"

.PHONY: package-test
package-test: export KC908_PACKAGE_VERSION := $(value VERSION)
package-test:
	python3 -B user-test/build.py --development --version "$${KC908_PACKAGE_VERSION:-0.0.1-test}"
