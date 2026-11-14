TEST_BUILD := 1

include ../src/Makefile

CXXFLAGS += -I../src

TESTS := $(wildcard *.cpp)
TEST_HEADERS := $(wildcard *.h)
TEST_OBJECTS := $(patsubst %.cpp, ../.build_tests/%.$(OBJ), $(TESTS))

$(TEST_OBJECTS): ../.build_tests/%.$(OBJ): %.cpp Makefile
	@mkdir -p $(dir $@)
	$(CXX) -c -o $@ $(CXXFLAGS) $<

../piptower_tests: $(OBJECTS) $(TEST_OBJECTS)
	$(CXX) -o $@ $(filter-out ../$(BUILDPATH)/main.$(OBJ),$(OBJECTS)) $(TEST_OBJECTS) $(LDFLAGS)

../.build_tests/Makefile.d: $(TESTS) $(TEST_HEADERS) ../src/Makefile Makefile
	@rm -f $@
	$(foreach src, $(TESTS), $(CXX) $(CXXFLAGS) -MT $(patsubst %.cpp, ../$(BUILDPATH)/%.o, $(src)) -MM -MF - $(src) >> $@;)

-include ../.build_tests/Makefile.d
