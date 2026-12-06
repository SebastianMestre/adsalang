
CXX := clang++

SOURCE_DIR := src
BIN_DIR := bin
BUILD_DIR := build
TEST_DIR := test

CXXFLAGS := -std=c++20 -Wall -g

COMMON_MODULES := \
	ast \
	ast_dump \
	bytecode \
	bytecode_compile \
	lexer \
	parser \
	token \

COMMON_OBJECTS := $(COMMON_MODULES:%=$(BUILD_DIR)/%.o)

ALL_OBJECTS := $(COMMON_OBJECTS)

DEPS := $(ALL_OBJECTS:%.o=%.d)
include $(DEPS)

$(BIN_DIR)/libasdalang.a: $(COMMON_OBJECTS)
	@echo "Building archive"
	@mkdir -p $(dir $@)
	@rm -f $@
	@ar rcs $@ $^

.PHONY: archive
archive: $(BIN_DIR)/libasdalang.a

.PHONY: test
test: archive
	@echo "Running tests"
	@$(TEST_DIR)/run.sh

.PHONY: clean
clean:
	rm -rf $(BUILD_DIR)
	rm -rf $(BIN_DIR)
	rm -f $(TEST_DIR)/*.o

$(BUILD_DIR)/%.o: $(SOURCE_DIR)/%.cpp
	@printf "%-15s%s\n" "[ $(CXX) ]" $@
	@mkdir -p $(dir $@)
	@$(CXX) $(CXXFLAGS) -fPIC -c -o $@ $<

$(BUILD_DIR)/%.d: $(SOURCE_DIR)/%.cpp
	@mkdir -p $(dir $@)
	@set -e; rm -f $@; \
	$(CXX) -MM $(CPPFLAGS) $< > $@.$$$$; \
	sed 's,\($(*F)\)\.o[ :]*,$(BUILD_DIR)/$*.o $@ : ,g' < $@.$$$$ > $@; \
	rm -f $@.$$$$
