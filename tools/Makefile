TEST_BUILD := 1
TOOLS_BUILD := 1

include ../src/Makefile

CXXFLAGS += -I../src

TOOL_HEADERS := $(wildcard *.h */*.h)
TOOL_SOURCES := $(wildcard *.cpp */*.cpp)
TOOL_OBJECTS := $(patsubst %.cpp, ../.build_tools/%.$(OBJ), $(TOOL_SOURCES))
SRC_OBJECTS := $(filter-out ../$(BUILDPATH)/main.$(OBJ),$(OBJECTS))

T = $(foreach src,$(1),../.build_tools/$(src).$(OBJ))

$(TOOL_OBJECTS): ../.build_tools/%.$(OBJ): %.cpp Makefile
	@mkdir -p $(dir $@)
	$(CXX) -c -o $@ $(CXXFLAGS) $<

../rigtool: $(SRC_OBJECTS) $(call T,rigtool filebrowser filelist scrollbar textbutton label)
	$(CXX) -o $@ $^ $(LDFLAGS)

../.build_tools/Makefile.d: $(TOOL_SOURCES) $(TOOL_HEADERS) ../src/Makefile Makefile
	@rm -f $@
	@mkdir -p $(dir $@)
	$(foreach src, $(TOOL_SOURCES), $(CXX) $(CXXFLAGS) -MT $(patsubst %.cpp, ../.build_tools/%.o, $(src)) -MM -MF - $(src) >> $@;)

-include ../.build_tools/Makefile.d
