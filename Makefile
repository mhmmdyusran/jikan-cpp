# Compiler settings
CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic -I./include -I./third_party
LDFLAGS := -lcurl

# Detect OS for commands
ifeq ($(OS),Windows_NT)
    MKDIR = if not exist "$(subst /,\,$1)" mkdir "$(subst /,\,$1)"
    MKDIRP = if not exist "$(subst /,\,$1)" mkdir "$(subst /,\,$1)"
    RM = if exist "$(subst /,\,$1)" rmdir /s /q "$(subst /,\,$1)"
    RMFILE = if exist "$(subst /,\,$1)" del /q "$(subst /,\,$1)"
    PATHSEP = \\
    EXE = .exe
else
    MKDIR = mkdir -p $1
    MKDIRP = mkdir -p $1
    RM = rm -rf $1
    RMFILE = rm -f $1
    PATHSEP = /
    EXE =
endif

# Build directories
BUILD_DIR := build
OBJ_DIR := $(BUILD_DIR)/obj
LIB_DIR := $(BUILD_DIR)/lib
BIN_DIR := $(BUILD_DIR)/bin

# Source files
SRC_DIR := src
SRCS := $(wildcard $(SRC_DIR)/*.cpp) $(wildcard $(SRC_DIR)/**/*.cpp)
OBJS := $(patsubst $(SRC_DIR)/%.cpp,$(OBJ_DIR)/%.o,$(SRCS))

# Library names
LIB_NAME := jikan-cpp
STATIC_LIB := $(LIB_DIR)/lib$(LIB_NAME).a
SHARED_LIB := $(LIB_DIR)/lib$(LIB_NAME).so

# Test files
TEST_DIR := tests
TEST_SRCS := $(wildcard $(TEST_DIR)/*.cpp)
TEST_BIN := $(BIN_DIR)/run_tests$(EXE)

# Example files
EXAMPLE_DIR := examples
EXAMPLE_SRCS := $(wildcard $(EXAMPLE_DIR)/*.cpp)
EXAMPLE_BINS := $(patsubst $(EXAMPLE_DIR)/%.cpp,$(BIN_DIR)/%$(EXE),$(EXAMPLE_SRCS))

# Build type
ifdef DEBUG
    CXXFLAGS += -g -O0 -DDEBUG
else
    CXXFLAGS += -O2 -DNDEBUG
endif

# Default target
.PHONY: all
all: static

# Create directories
$(BUILD_DIR):
	$(call MKDIRP,$(BUILD_DIR))

$(OBJ_DIR): | $(BUILD_DIR)
	$(call MKDIRP,$(OBJ_DIR))

$(OBJ_DIR)/endpoints: | $(OBJ_DIR)
	$(call MKDIRP,$(OBJ_DIR)/endpoints)

$(LIB_DIR): | $(BUILD_DIR)
	$(call MKDIRP,$(LIB_DIR))

$(BIN_DIR): | $(BUILD_DIR)
	$(call MKDIRP,$(BIN_DIR))

# Compile source files
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR) $(OBJ_DIR)/endpoints
	$(call MKDIRP,$(dir $@))
	$(CXX) $(CXXFLAGS) -fPIC -c $< -o $@

# Static library
.PHONY: static
static: $(STATIC_LIB)

$(STATIC_LIB): $(OBJS) | $(LIB_DIR)
	ar rcs $@ $^
	@echo Built static library: $@

# Shared library
.PHONY: shared
shared: $(SHARED_LIB)

$(SHARED_LIB): $(OBJS) | $(LIB_DIR)
	$(CXX) -shared -o $@ $^ $(LDFLAGS)
	@echo Built shared library: $@

# Tests (requires libcurl)
.PHONY: tests
tests: $(TEST_BIN)
	@echo Running tests...
	@./$(TEST_BIN)

$(TEST_BIN): $(TEST_DIR)/test_main.cpp $(STATIC_LIB) | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $< -o $@ -L$(LIB_DIR) -l$(LIB_NAME) $(LDFLAGS)

# Standalone tests (no libcurl required)
.PHONY: test-standalone
test-standalone: $(BIN_DIR)/test_standalone$(EXE)
	@echo Running standalone tests...
	@./$(BIN_DIR)/test_standalone$(EXE)

$(BIN_DIR)/test_standalone$(EXE): $(TEST_DIR)/test_standalone.cpp | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $< src/rate_limiter.cpp -o $@

# Examples
.PHONY: examples
examples: $(EXAMPLE_BINS)

$(BIN_DIR)/%$(EXE): $(EXAMPLE_DIR)/%.cpp $(STATIC_LIB) | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $< -o $@ -L$(LIB_DIR) -l$(LIB_NAME) $(LDFLAGS)

# Install (Unix only)
.PHONY: install
install: static
	@echo Installing headers...
	@mkdir -p /usr/local/include/jikan
	@cp -r include/jikan/* /usr/local/include/jikan/
	@mkdir -p /usr/local/include/nlohmann
	@cp third_party/nlohmann/json.hpp /usr/local/include/nlohmann/
	@echo Installing library...
	@cp $(STATIC_LIB) /usr/local/lib/
	@ldconfig 2>/dev/null || true
	@echo Installation complete!

# Uninstall (Unix only)
.PHONY: uninstall
uninstall:
	@rm -rf /usr/local/include/jikan
	@rm -rf /usr/local/include/nlohmann
	@rm -f /usr/local/lib/lib$(LIB_NAME).a
	@rm -f /usr/local/lib/lib$(LIB_NAME).so
	@ldconfig 2>/dev/null || true
	@echo Uninstallation complete!

# Clean
.PHONY: clean
clean:
	$(call RM,$(BUILD_DIR))
	@echo Cleaned build directory

# Help
.PHONY: help
help:
	@echo "Jikan C++ Library - Build Targets"
	@echo "=================================="
	@echo "  make          - Build static library"
	@echo "  make static   - Build static library"
	@echo "  make shared   - Build shared library"
	@echo "  make tests    - Build and run tests"
	@echo "  make examples - Build examples"
	@echo "  make install  - Install to /usr/local"
	@echo "  make uninstall- Remove installation"
	@echo "  make clean    - Remove build directory"
	@echo ""
	@echo "Options:"
	@echo "  DEBUG=1       - Enable debug build"

