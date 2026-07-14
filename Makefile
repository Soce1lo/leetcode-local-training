PROBLEM ?= 1

.PHONY: build test sanitize check-final-newline install-vscode-snippets doctor doctor-online

build:
	./scripts/build-c "$(PROBLEM)"

test:
	./scripts/test-c "$(PROBLEM)"

sanitize:
	./scripts/test-c --sanitize "$(PROBLEM)"

check-final-newline:
	./scripts/check-final-newline

install-vscode-snippets:
	./scripts/install-vscode-snippets

doctor:
	./scripts/doctor

doctor-online:
	./scripts/doctor --online
