BUILDPATH ?= .build
OBJ ?= o

CXXFLAGS = -std=c++23 -I$(CURDIR)
ifeq ($(DEBUG),)
	CXXFLAGS += -O2 -DNDEBUG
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
	CXXFLAGS += -msimd128 -fwasm-exceptions
	LDFLAGS += -msimd128 -fwasm-exceptions
	#CXXFLAGS += -fsanitize=address
	#LDFLAGS += -fsanitize=address
	#LDFLAGS += -sSAFE_HEAP=1
	# Start by allocating 256MB of RAM
	LDFLAGS += -sALLOW_MEMORY_GROWTH=1 -sINITIAL_MEMORY=268435456
	LDFLAGS += -sASSERTIONS=2 -sSTACK_OVERFLOW_CHECK=2
	LDFLAGS += -sMIN_WEBGL_VERSION=2 -sMAX_WEBGL_VERSION=2
	LDFLAGS += -sMODULARIZE -sEXPORT_ES6 -sUSE_GLFW=3
	LDFLAGS += -Og -gsource-map
	# LDFLAGS += -pthread -sGROWABLE_ARRAYBUFFERS=0 -sPTHREAD_POOL_SIZE=2
else
	CXXFLAGS += -DNANOVG_GLES3 $(shell pkg-config --cflags glfw3 glesv2) -pthread
	LDFLAGS += $(shell pkg-config --libs glfw3 glesv2)
endif

ifeq ($(TEST_BUILD),)
	CXXFLAGS += -DTEST_BUILD
	SRC :=
else
	SRC := ../src/
ifeq ($(TOOLS_BUILD),)
	BEAR_TARGET := piptower_tests
else
	BEAR_TARGET := piptower_tools
endif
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
	$(foreach src, $(SOURCES), $(CXX) $(CXXFLAGS) -MT $(patsubst $(SRC)%.cpp, ../$(BUILDPATH)/%.$(OBJ), $(src)) -MM -MF - $(src) >> $@;)

-include ../$(BUILDPATH)/Makefile.d
