BUILDPATH ?= .build
OBJ ?= o

CXXFLAGS = -std=c++23
ifeq ($(DEBUG),)
	CXXFLAGS += -O2
else
	CXXFLAGS += -Og -g
endif
LDFLAGS =

ifneq ($(EMSCRIPTEN),)
	BEAR_TARGET := emscripten
ifeq ($(origin CC),default)
	CC := emcc
endif
ifeq ($(origin CXX),default)
	CXX := em++
endif
	OBJ := wasm
	# CXXFLAGS += -fsanitize=address
	# LDFLAGS += -fsanitize=address
	LDFLAGS += -sSAFE_HEAP=1 -sASSERTIONS=2 -sSTACK_OVERFLOW_CHECK=2
	LDFLAGS += -sMIN_WEBGL_VERSION=2 -sMAX_WEBGL_VERSION=2
	LDFLAGS += -sMODULARIZE -sEXPORT_ES6 -sUSE_GLFW=3
else
	CXXFLAGS += -DNANOVG_GLES3 $(shell pkg-config --cflags glfw3 glesv2)
	LDFLAGS += $(shell pkg-config --libs glfw3 glesv2)
endif

ifeq ($(TEST_BUILD),)
	SRC :=
else
	SRC := ../src/
	BEAR_TARGET := piptower_tests
endif

HEADERS := $(wildcard $(SRC)*.h $(SRC)*/*.h)
SOURCES := $(wildcard $(SRC)*.cpp $(SRC)*/*.cpp)
OBJECTS := $(patsubst $(SRC)%.cpp,../$(BUILDPATH)/%.$(OBJ),$(SOURCES))

$(OBJECTS): ../$(BUILDPATH)/%.$(OBJ): $(SRC)%.cpp $(SRC)Makefile
	@mkdir -p $(dir $@)
	$(CXX) -c -o $@ $(CXXFLAGS) $<

../piptower ../piptower_d: $(OBJECTS)
	$(CXX) -o $@ $(OBJECTS) $(LDFLAGS)

../wasm/piptower.html: $(OBJECTS) $(wildcard ../res/* ../res/*/*)
	$(CXX) -o $@ $(OBJECTS) $(LDFLAGS) --preload-file ../res@/res

../$(BUILDPATH)/Makefile.d: $(SOURCES) $(HEADERS) $(SRC)Makefile
	@mkdir -p $(dir $@)
	@rm -f $@
	$(foreach src, $(SOURCES), $(CXX) $(CXXFLAGS) -MT $(patsubst %.cpp, ../$(BUILDPATH)/%.o, $(src)) -MM -MF - $(src) >> $@;)

ifeq ($(RUN_BEAR),)
$(OBJECTS): | ../compile_commands.json

../piptower ../piptower_d ../wasm/piptower.html: ../compile_commands.json

../compile_commands.json: $(SOURCES) $(HEADERS) $(SRC)Makefile
	@-rm -f .compile_commands.json.*
	-$(MAKE) -C .. -B -n $(BEAR_TARGET) RUN_BEAR=1 | bear parse-sh -o $@
endif

-include ../$(BUILDPATH)/Makefile.d
