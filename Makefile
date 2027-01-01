PORT ?= 8000

piptower: build_release compile_commands.json

build_release:
	@mkdir -p .build
	$(MAKE) -C src ../piptower

debug: build_debug compile_commands.json

build_debug:
	@mkdir -p .build_debug
	$(MAKE) -C src BUILDPATH=.build_debug DEBUG=1 ../piptower_d

piptower_tests: build_tests compile_commands.json

build_tests:
	$(MAKE) -C tests BUILDPATH=.build_debug DEBUG=1 ../piptower_tests

test: piptower_tests
	@./piptower_tests

tools: rigtool animpreview

rigtool animpreview:
	@mkdir -p .build_tools
	$(MAKE) -C tools BUILDPATH=.build_debug DEBUG=1 ../$@

wasm:
	@mkdir -p .build_wasm
	@mkdir -p wasm
	EMCC_TEMP_DIR=$(CURDIR)/.build_wasm $(MAKE) -C src BUILDPATH=.build_wasm EMSCRIPTEN=1 ../wasm/piptower.html

clean:
	rm -rf .build .build_debug .build_tests .build_wasm piptower piptower_d piptower_tests rigtool animpreview wasm

serve: wasm
	@python serve.py $(PORT)

compile_commands.json: src tests $(wildcard src/*/) Makefile src/Makefile tests/Makefile
	@-rm -f .compile_commands.json.* src/.compile_commands.json.* tests/.compile_commands.json.*
	-$(MAKE) -B -n -C tests BUILDPATH=.build_debug DEBUG=1 ../piptower_tests | bear parse-sh -o $@

.PHONY: piptower piptower_d piptower_tests tools rigtool animpreview wasm clean build_release build_debug build_tests
