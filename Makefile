REPORT_DIR := reports/environment

.PHONY: configure probes/build probes/run probes/report

configure:
	cmake -S . -B build

probes/build: configure
	cmake --build build --target checked language

probes/report: probes/build
	bash scripts/environment.sh "$(REPORT_DIR)"
	bash scripts/probes.sh "$(REPORT_DIR)"