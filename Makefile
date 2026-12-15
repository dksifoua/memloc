.PHONY: ci clean configure build report/environment report/validation test workflow
.DEFAULT_GOAL := ci

PRESET ?= debug

REPORT_DIR := reports

ci: clean configure workflow

clean:
	rm -rf build/

configure:
	cmake --preset $(PRESET)

build: configure
	cmake --build --preset $(PRESET)

report/environment: build
	bash scripts/environment.sh "$(REPORT_DIR)"
	bash scripts/probes.sh "$(PRESET)" "$(REPORT_DIR)"

report/validation: build
	bash scripts/object-representation.sh "$(PRESET)" "$(REPORT_DIR)"
	bash scripts/checked-arithmetic.sh "$(PRESET)" "$(REPORT_DIR)"

test: build
	ctest --preset $(PRESET)

workflow:
	cmake --workflow --preset $(PRESET)
