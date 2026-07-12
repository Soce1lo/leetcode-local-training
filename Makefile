PROBLEM ?= 1

.PHONY: build test sanitize doctor doctor-online

build:
	./scripts/build-c "$(PROBLEM)"

test:
	./scripts/test-c "$(PROBLEM)"

sanitize:
	./scripts/test-c --sanitize "$(PROBLEM)"

doctor:
	./scripts/doctor

doctor-online:
	./scripts/doctor --online
