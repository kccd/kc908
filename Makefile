.PHONY: all v15 verify apps doctor test
all: v15

v15:
	python3 -B user-test/build_v15.py

verify:
	python3 -B user-test/build_v15.py --verify

apps:
	python3 -B user-test/build_v15.py --apps

doctor:
	python3 -B user-test/build_v15.py --doctor

test:
	python3 -B -m unittest discover -s user-test -p 'test_*.py'
