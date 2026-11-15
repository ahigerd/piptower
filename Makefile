PORT ?= 8000

piptower: compile_commands.json
	@mkdir -p .build
	$(MAKE) -C src ../piptower

debug: compile_commands.json
	@mkdir -p .build_debug
	$(MAKE) -C src BUILDPATH=.build_debug DEBUG=1 ../piptower_d

piptower_tests: compile_commands.json
	$(MAKE) -C tests BUILDPATH=.build_debug DEBUG=1 ../piptower_tests

test: piptower_tests
	./piptower_tests

wasm:
	@mkdir -p .build_wasm
	@mkdir -p wasm
	$(MAKE) -C src BUILDPATH=.build_wasm EMSCRIPTEN=1 ../compile_commands.json
	$(MAKE) -C src BUILDPATH=.build_wasm EMSCRIPTEN=1 ../wasm/piptower.html

clean:
	rm -rf .build .build_debug .build_tests .build_wasm piptower piptower_d piptower_tests wasm

serve: wasm
	@python serve.py $(PORT)

compile_commands.json: $(wildcard src/* src/*/* tests/* tests/*/*) Makefile
	@-rm -f .compile_commands.json.* src/.compile_commands.json.* tests/.compile_commands.json.*
	-$(MAKE) -B -n -C tests BUILDPATH=.build_debug DEBUG=1 ../piptower_tests | bear parse-sh -o $@

.PHONY: piptower piptower_d piptower_tests piptower wasm clean
