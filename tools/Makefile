ifeq ($(TEST_BUILD),)
	TOOLS_BUILD := 1
	TEST_BUILD := 1
	TOOL_SRC :=
else
	TOOL_SRC := ../tools/
endif

include ../src/Makefile

CXXFLAGS += -I../src
#CXXFLAGS += -fsanitize=address
#LDFLAGS += -fsanitize=address

TOOL_HEADERS := $(wildcard $(TOOL_SRC)*.h $(TOOL_SRC)*/*.h)
TOOL_SOURCES := $(wildcard $(TOOL_SRC)*.cpp $(TOOL_SRC)*/*.cpp)
TOOL_OBJECTS := $(patsubst $(TOOL_SRC)%.cpp,../.build_tools/%.$(OBJ),$(TOOL_SOURCES))
SRC_OBJECTS := $(filter-out ../$(BUILDPATH)/main.$(OBJ),$(OBJECTS))

T = $(foreach src,$(1),../.build_tools/$(src).$(OBJ))
TOOL_MAIN_OBJECTS := $(call T,rigtool)
TOOL_OBJECTS := $(filter-out $(TOOL_MAIN_OBJECTS),$(TOOL_OBJECTS))
TOOL_COMMON := $(call T,scrollbar textbutton textedit menu frame inputdialog)

$(TOOL_MAIN_OBJECTS) $(TOOL_OBJECTS): ../.build_tools/%.$(OBJ): $(TOOL_SRC)%.cpp $(TOOL_SRC)Makefile
	@mkdir -p $(dir $@)
	$(CXX) -c -o $@ $(CXXFLAGS) $<

../rigtool: $(SRC_OBJECTS) $(TOOL_COMMON) $(call T,rigtool filebrowser filelist viewaxes rigwriter)
	$(CXX) -o $@ $^ $(LDFLAGS)

../animpreview: $(SRC_OBJECTS) $(TOOL_COMMON) $(call T,animpreview filebrowser filelist viewaxes)
	$(CXX) -o $@ $^ $(LDFLAGS)

../.build_tools/Makefile.d: $(TOOL_SOURCES) $(TOOL_HEADERS) ../src/Makefile $(TOOL_SRC)Makefile
	@rm -f $@
	@mkdir -p $(dir $@)
	$(foreach src, $(TOOL_SOURCES), $(CXX) $(CXXFLAGS) -MT $(patsubst $(TOOL_SRC)%.cpp, ../.build_tools/%.o, $(src)) -MM -MF - $(src) >> $@;)

-include ../.build_tools/Makefile.d
