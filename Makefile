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
