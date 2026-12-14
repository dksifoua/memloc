.PHONY: build configure probe/build probe/report test
.DEFAULT_GOAL := ci

PRESET ?= debug

REPORT_DIR := reports

ci: clean configure workflow

clean:
	rm -rf build/

configure:
	cmake --preset $(PRESET)

probe/build: configure
	cmake --build --preset $(PRESET) --target checked language layout

probe/report: probe/build
	bash scripts/environment.sh "$(REPORT_DIR)"
	bash scripts/probes.sh "$(PRESET)" "$(REPORT_DIR)"
	bash scripts/layout.sh "$(PRESET)" "$(REPORT_DIR)"

build: configure
	cmake --build --preset $(PRESET)

test: build
	ctest --preset $(PRESET)

workflow:
	cmake --workflow --preset $(PRESET)
