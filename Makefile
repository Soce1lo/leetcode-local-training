PROBLEM ?= 1
IMPL ?=
IMPL_ARG = $(if $(strip $(IMPL)),--lang "$(IMPL)")
EXTERNAL_PROBLEM ?= external-problems/kamacoder/course-0014-design-patterns/0001-singleton-shopping-cart

.PHONY: build test sanitize list show index check test-practice external-build external-test external-sanitize check-final-newline install-vscode-snippets doctor doctor-online

build:
	./scripts/practice build "$(PROBLEM)" $(IMPL_ARG)

test:
	./scripts/practice test "$(PROBLEM)" $(IMPL_ARG)

sanitize:
	./scripts/practice test "$(PROBLEM)" $(IMPL_ARG) --sanitize

list:
	./scripts/practice list

show:
	./scripts/practice show "$(PROBLEM)"

index:
	./scripts/practice index

check:
	./scripts/practice check

test-practice:
	python3 tests/test-practice.py

external-build:
	./scripts/build-external-c "$(EXTERNAL_PROBLEM)"

external-test:
	./scripts/test-external-c "$(EXTERNAL_PROBLEM)"

external-sanitize:
	./scripts/test-external-c --sanitize "$(EXTERNAL_PROBLEM)"

check-final-newline:
	./scripts/check-final-newline

install-vscode-snippets:
	./scripts/install-vscode-snippets

doctor:
	./scripts/doctor

doctor-online:
	./scripts/doctor --online
