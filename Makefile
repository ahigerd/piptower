PORT ?= 8000

piptower:
	@mkdir -p .build
	$(MAKE) -C src ../piptower

debug:
	@mkdir -p .build_debug
	$(MAKE) -C src BUILDPATH=.build_debug DEBUG=1 ../piptower_d

piptower_tests:
	$(MAKE) -C tests BUILDPATH=.build_debug DEBUG=1 ../piptower_tests

test: piptower_tests
	./piptower_tests

emscripten:
	@mkdir -p .build_emscripten
	@mkdir -p wasm
	$(MAKE) -C src BUILDPATH=.build_emscripten EMSCRIPTEN=1 ../wasm/piptower.html

clean:
	rm -rf .build .build_debug .build_tests .build_emscripten piptower piptower_d piptower_tests wasm

serve: emscripten
	@python -m http.server $(PORT) -d $(CURDIR)/wasm/

.PHONY: piptower piptower_d piptower_tests piptower emscripten clean
