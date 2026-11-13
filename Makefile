PORT ?= 8000

piptower:
	@mkdir -p .build
	$(MAKE) -C src

piptower_d:
	@mkdir -p .build_debug
	$(MAKE) -C src BUILDPATH=.build_debug DEBUG=1 ../piptower_d

emscripten:
	@mkdir -p .build_emscripten
	@mkdir -p wasm
	$(MAKE) -C src BUILDPATH=.build_emscripten EMSCRIPTEN=1 ../wasm/piptower.html

clean:
	rm -rf .build .build_debug .build_emscripten piptower piptower_d wasm

serve: emscripten
	@python -m http.server $(PORT) -d $(CURDIR)/wasm/

.PHONY: piptower piptower_d emscripten clean
