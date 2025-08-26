# Makefile for Conveyer C++ Project
# Author: Generated for debugging and development

# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -fsanitize=address -fsanitize=undefined
DEBUG_FLAGS = -g -O0 -DDEBUG=2 -fno-omit-frame-pointer -fno-inline -fno-inline-functions
RELEASE_FLAGS = -O2 -DNDEBUG
COVERAGE_FLAGS = -fprofile-arcs -ftest-coverage
LCOV_FLAGS = --rc lcov_branch_coverage=1

# Google Test flags (you may need to install gtest: brew install googletest)
# Use ARM64 Homebrew installation for Apple Silicon Macs
ifeq ($(shell uname -m),arm64)
    # Apple Silicon Macs - use ARM64 Homebrew
    GTEST_INCLUDE = -I/opt/homebrew/include
    GTEST_LIB = -L/opt/homebrew/lib
else
    # Intel Macs - use Intel Homebrew
    GTEST_INCLUDE = -I/usr/local/include
    GTEST_LIB = -L/usr/local/lib
endif
GTEST_FLAGS = $(GTEST_INCLUDE) $(GTEST_LIB) -lgtest -lgtest_main -pthread

# Source files
SOURCES = main.cpp conveyer.cpp
TEST_SOURCES = test_main.cpp conveyer.cpp
SIMPLE_TEST_SOURCES = simple_test.cpp conveyer.cpp
TARGET = conveyer
TEST_TARGET = conveyer_test
SIMPLE_TEST_TARGET = simple_test

# Split test files
TEST_STRUCTS_SOURCES = tests/test_conveyer_structs.cpp conveyer.cpp
TEST_MAKE_CONVEYERS_SOURCES = tests/test_make_conveyers.cpp conveyer.cpp
TEST_TRAVEL_SOURCES = tests/test_travel_functions.cpp conveyer.cpp
TEST_TREE_SOURCES = tests/test_tree_functions.cpp conveyer.cpp
TEST_CALC_SOURCES = tests/test_calculation_functions.cpp conveyer.cpp
TEST_MAIN_FUNC_SOURCES = tests/test_main_function.cpp conveyer.cpp
TEST_CASE_STEP_SOURCES = tests/test_case_step_by_step.cpp conveyer.cpp
TEST_EDGE_CASES_SOURCES = tests/test_edge_cases.cpp conveyer.cpp

TEST_STRUCTS_TARGET = tests/test_conveyer_structs
TEST_MAKE_CONVEYERS_TARGET = tests/test_make_conveyers
TEST_TRAVEL_TARGET = tests/test_travel_functions
TEST_TREE_TARGET = tests/test_tree_functions
TEST_CALC_TARGET = tests/test_calculation_functions
TEST_MAIN_FUNC_TARGET = tests/test_main_function
TEST_CASE_STEP_TARGET = tests/test_case_step_by_step
TEST_EDGE_CASES_TARGET = tests/test_edge_cases

# Default target
all: debug

# Debug build with full debugging information
debug: CXXFLAGS += $(DEBUG_FLAGS)
debug: $(TARGET)_debug

# Release build optimized
release: CXXFLAGS += $(RELEASE_FLAGS)
release: $(TARGET)_release

# Debug executable
$(TARGET)_debug: $(SOURCES)
	$(CXX) $(CXXFLAGS) -o $@ $^

# Release executable
$(TARGET)_release: $(SOURCES)
	$(CXX) $(CXXFLAGS) -o $@ $^

# Test executable
$(TEST_TARGET): $(TEST_SOURCES)
	@echo "Building Google Test executable..."
	@if [ "$(shell uname -m)" = "arm64" ]; then \
		if [ ! -d "/opt/homebrew/include/gtest" ]; then \
			echo "Error: Google Test not found in ARM64 Homebrew. Please install with: /opt/homebrew/bin/brew install googletest"; \
			exit 1; \
		fi; \
	else \
		if [ ! -d "/usr/local/include/gtest" ]; then \
			echo "Error: Google Test not found in Intel Homebrew. Please install with: brew install googletest"; \
			exit 1; \
		fi; \
	fi
	$(CXX) $(CXXFLAGS) $(DEBUG_FLAGS) $(GTEST_FLAGS) -o $@ $^

# Test executable using locally built Google Test
$(TEST_TARGET)-local: $(TEST_SOURCES)
	@echo "Building Google Test executable with local build..."
	@if [ ! -d "googletest/build/lib" ]; then \
		echo "Error: Local Google Test not found. Please build with: make build-gtest"; \
		exit 1; \
	fi
	$(CXX) $(CXXFLAGS) $(DEBUG_FLAGS) -Igoogletest/googletest/include -Igoogletest/googlemock/include \
		googletest/build/lib/libgtest.a googletest/build/lib/libgtest_main.a -pthread -o $@ $^

# Split test executables (debug versions with symbols and Google Test)
$(TEST_STRUCTS_TARGET): $(TEST_STRUCTS_SOURCES)
	$(CXX) $(CXXFLAGS) $(DEBUG_FLAGS) $(COVERAGE_FLAGS) $(GTEST_FLAGS) -I. -Itests -o $@ $^

$(TEST_MAKE_CONVEYERS_TARGET): $(TEST_MAKE_CONVEYERS_SOURCES)
	$(CXX) $(CXXFLAGS) $(DEBUG_FLAGS) $(COVERAGE_FLAGS) $(GTEST_FLAGS) -I. -Itests -o $@ $^

$(TEST_TRAVEL_TARGET): $(TEST_TRAVEL_SOURCES)
	$(CXX) $(CXXFLAGS) $(DEBUG_FLAGS) $(COVERAGE_FLAGS) $(GTEST_FLAGS) -I. -Itests -o $@ $^

$(TEST_TREE_TARGET): $(TEST_TREE_SOURCES)
	$(CXX) $(CXXFLAGS) $(DEBUG_FLAGS) $(COVERAGE_FLAGS) $(GTEST_FLAGS) -I. -Itests -o $@ $^

$(TEST_CALC_TARGET): $(TEST_CALC_SOURCES)
	$(CXX) $(CXXFLAGS) $(DEBUG_FLAGS) $(COVERAGE_FLAGS) $(GTEST_FLAGS) -I. -Itests -o $@ $^

$(TEST_MAIN_FUNC_TARGET): $(TEST_MAIN_FUNC_SOURCES)
	$(CXX) $(CXXFLAGS) $(DEBUG_FLAGS) $(COVERAGE_FLAGS) $(GTEST_FLAGS) -I. -Itests -o $@ $^

$(TEST_CASE_STEP_TARGET): $(TEST_CASE_STEP_SOURCES)
	$(CXX) $(CXXFLAGS) $(DEBUG_FLAGS) $(COVERAGE_FLAGS) $(GTEST_FLAGS) -I. -Itests -o $@ $^

$(TEST_EDGE_CASES_TARGET): $(TEST_EDGE_CASES_SOURCES)
	$(CXX) $(CXXFLAGS) $(DEBUG_FLAGS) $(COVERAGE_FLAGS) $(GTEST_FLAGS) -I. -Itests -o $@ $^

# Run tests
test: $(TEST_TARGET)
	./$(TEST_TARGET)

# Run tests with local Google Test build
test-local: $(TEST_TARGET)-local
	./$(TEST_TARGET)-local

# Simple test executable (no external dependencies)
$(SIMPLE_TEST_TARGET): $(SIMPLE_TEST_SOURCES)
	$(CXX) $(CXXFLAGS) $(DEBUG_FLAGS) $(COVERAGE_FLAGS) -o $@ $^

# Run simple tests
simple-test: $(SIMPLE_TEST_TARGET)
	./$(SIMPLE_TEST_TARGET)

# Split test targets
test-structs: $(TEST_STRUCTS_TARGET)
	./$(TEST_STRUCTS_TARGET)

test-make-conveyers: $(TEST_MAKE_CONVEYERS_TARGET)
	./$(TEST_MAKE_CONVEYERS_TARGET)

test-travel: $(TEST_TRAVEL_TARGET)
	./$(TEST_TRAVEL_TARGET)

test-tree: $(TEST_TREE_TARGET)
	./$(TEST_TREE_TARGET)

test-calc: $(TEST_CALC_TARGET)
	./$(TEST_CALC_TARGET)

test-main: $(TEST_MAIN_FUNC_TARGET)
	./$(TEST_MAIN_FUNC_TARGET)

test-case-step: $(TEST_CASE_STEP_TARGET)
	./$(TEST_CASE_STEP_TARGET)

test-edge-cases: $(TEST_EDGE_CASES_TARGET)
	./$(TEST_EDGE_CASES_TARGET)

# Run all split tests
test-split: test-structs test-make-conveyers test-travel test-tree test-calc test-main test-case-step test-edge-cases
	@echo "All split tests completed!"

# Build Google Test from source (alternative to Homebrew)
build-gtest:
	@echo "Building Google Test from source..."
	@if [ ! -d "googletest" ]; then \
		git clone https://github.com/google/googletest.git; \
	fi
	@cd googletest && mkdir -p build && cd build && \
	cmake .. -DCMAKE_BUILD_TYPE=Release && \
	make -j$(shell nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 4)
	@echo "Google Test built successfully!"

# Coverage targets
coverage: clean-coverage run-tests gen-coverage

clean-coverage:
	rm -f *.gcda *.gcno
	rm -f tests/*.gcda tests/*.gcno
	rm -rf coverage/

run-tests: simple_test test_calculation_functions test_conveyer_structs test_tree_functions test_edge_cases test_main_function test_make_conveyers test_travel_functions test_case_step_by_step
	./simple_test
	./tests/test_calculation_functions
	./tests/test_conveyer_structs
	./tests/test_tree_functions
	./tests/test_edge_cases
	./tests/test_main_function
	./tests/test_make_conveyers
	./tests/test_travel_functions
	./tests/test_case_step_by_step

gen-coverage:
	mkdir -p coverage
	lcov $(LCOV_FLAGS) --capture --directory . --output-file coverage/coverage.info
	lcov $(LCOV_FLAGS) --remove coverage/coverage.info '/usr/*' --output-file coverage/coverage.info
	genhtml coverage/coverage.info --output-directory coverage/html
	@echo "Coverage report generated in coverage/html/index.html"

# Quick coverage for simple test only
quick-coverage: clean-coverage simple_test
	./simple_test
	mkdir -p coverage
	lcov $(LCOV_FLAGS) --capture --directory . --output-file coverage/coverage.info
	lcov $(LCOV_FLAGS) --remove coverage/coverage.info '/usr/*' --output-file coverage/coverage.info
	genhtml coverage/coverage.info --output-directory coverage/html
	@echo "Quick coverage report generated in coverage/html/index.html"

# Clean targets
clean:
	rm -f $(TARGET)_debug $(TARGET)_release $(TEST_TARGET) $(TEST_TARGET)-local $(SIMPLE_TEST_TARGET) a.out *.o
	rm -f $(TEST_STRUCTS_TARGET) $(TEST_MAKE_CONVEYERS_TARGET) $(TEST_TRAVEL_TARGET) $(TEST_TREE_TARGET) $(TEST_CALC_TARGET) $(TEST_MAIN_FUNC_TARGET) $(TEST_CASE_STEP_TARGET) $(TEST_EDGE_CASES_TARGET)
	rm -f *.gcda *.gcno
	rm -f tests/*.gcda tests/*.gcno
	rm -rf coverage/

# Run debug version
run: debug
	./$(TARGET)_debug

# Run release version
run-release: release
	./$(TARGET)_release

# Install dependencies (if needed)
install-deps:
	@echo "Installing dependencies..."
	@if [ "$(shell uname -m)" = "arm64" ]; then \
		if [ -f "/opt/homebrew/bin/brew" ]; then \
			echo "Using ARM64 Homebrew to install Google Test..."; \
			/opt/homebrew/bin/brew install googletest; \
		else \
			echo "Error: ARM64 Homebrew not found. Please install ARM64 Homebrew first:"; \
			echo "  /bin/bash -c \"\$$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)\""; \
			exit 1; \
		fi; \
	else \
		if ! command -v brew &> /dev/null; then \
			echo "Error: Homebrew not found. Please install Homebrew first."; \
			echo "Visit: https://brew.sh/"; \
			exit 1; \
		fi; \
		echo "Using Intel Homebrew to install Google Test..."; \
		brew install googletest; \
	fi
	@echo "Dependencies installed successfully!"

# Help target
help:
	@echo "Available targets:"
	@echo "  debug      - Build with debugging enabled (default)"
	@echo "  release    - Build optimized release version"
	@echo "  test       - Build and run unit tests (requires Google Test)"
	@echo "  test-local - Build and run tests with local Google Test build"
	@echo "  simple-test- Build and run simple tests (no external dependencies)"
	@echo "  test-split - Run all split tests by function"
	@echo "  test-structs- Test data structures (Conveyer, ConveyerTravel, Node)"
	@echo "  test-make-conveyers- Test make_conveyers function"
	@echo "  test-travel- Test get_left_travel and get_right_travel functions"
	@echo "  test-tree  - Test make_tree and tree-related functions"
	@echo "  test-calc  - Test calculation functions"
	@echo "  test-main  - Test main getMinExpectedHorizontalTravelDistance function"
	@echo "  test-case-step- Test case step by step functionality"
	@echo "  test-edge-cases- Test edge cases and boundary conditions"
	@echo "  run        - Build debug version and run"
	@echo "  run-release- Build release version and run"
	@echo "  install-deps- Install Google Test dependencies"
	@echo "  build-gtest- Build Google Test from source"
	@echo "  clean      - Remove build artifacts"
	@echo "  help       - Show this help message"

# Phony targets
.PHONY: all debug release clean run run-release test test-local simple-test test-split test-structs test-make-conveyers test-travel test-tree test-calc test-main test-case-step test-edge-cases install-deps build-gtest help coverage clean-coverage run-tests gen-coverage quick-coverage
