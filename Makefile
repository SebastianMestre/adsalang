
CXX := clang++
CXXFLAGS := -std=c++20 -Wall -g

SRC := src
BIN := bin
BUILD := build
TEST := test

COMMON_MODULES := \
	ast \
	ast_dump \
	bytecode \
	bytecode_compile \
	bytecode_run \
	lexer \
	parser \
	runtime \
	token \

COMMON_OBJECTS := $(COMMON_MODULES:%=$(BUILD)/%.o)

INTERPRETER_ENTRY := main
INTERPRETER_ENTRY_OBJECT = $(INTERPRETER_ENTRY:%=$(BUILD)/%.o)

ALL_OBJECTS := \
	$(COMMON_OBJECTS) \
	$(INTERPRETER_ENTRY_OBJECT)

DEPS := $(ALL_OBJECTS:%.o=%.d)
include $(DEPS)

$(BIN)/adsai: $(COMMON_OBJECTS) $(INTERPRETER_ENTRY_OBJECT)
	@echo "Building interpreter"
	@mkdir -p $(@D)
	@$(CXX) $^ -o $@

.PHONY: interpreter
interpreter: $(BIN)/adsai

$(BIN)/libasdalang.a: $(COMMON_OBJECTS)
	@echo "Building archive"
	@mkdir -p $(@D)
	@rm -f $@
	@ar rcs $@ $^

.PHONY: archive
archive: $(BIN)/libasdalang.a

.PHONY: test
test: archive
	@echo "Running tests"
	@$(TEST)/run.sh

.PHONY: clean
clean:
	rm -rf $(BUILD)
	rm -rf $(BIN)
	rm -f $(TEST)/*.o

$(BUILD)/%.o: $(SRC)/%.cpp
	@printf "%-15s%s\n" "[ $(CXX) ]" $@
	@mkdir -p $(@D)
	@$(CXX) $(CXXFLAGS) -fPIC -c -o $@ $<

$(BUILD)/%.d: $(SRC)/%.cpp
	@printf "%-15s%s\n" "[ $(CXX) ]" $@
	@mkdir -p $(@D)
	@$(CXX) -MM $(CPPFLAGS) -MT $(BUILD)/$*.o -MT $@ -MF $@ $<
