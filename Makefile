PROBLEM ?= 1
EXTERNAL_PROBLEM ?= external-problems/kamacoder/course-0014-design-patterns/0001-singleton-shopping-cart

.PHONY: build test sanitize external-build external-test external-sanitize check-final-newline install-vscode-snippets doctor doctor-online

build:
	./scripts/build-c "$(PROBLEM)"

test:
	./scripts/test-c "$(PROBLEM)"

sanitize:
	./scripts/test-c --sanitize "$(PROBLEM)"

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
