#!/bin/bash

# Script to run tests with coverage and capture any crashes
set -e

echo "=== Running Tests with Coverage ==="

# Clean previous coverage data
echo "Cleaning previous coverage data..."
rm -f *.gcda *.gcno
rm -f tests/*.gcda tests/*.gcno
rm -rf coverage/

# Build all tests with coverage
echo "Building tests with coverage..."
make clean
make simple_test
make test-calc
make test-structs
make test-tree
make test-edge-cases
make test-main
make test-make-conveyers
make test-travel
make test-case-step

# Function to run a test and capture output
run_test() {
    local test_name=$1
    local test_path=$2
    echo "Running $test_name..."
    
    # Run test and capture output and exit code
    if timeout 30s $test_path > "${test_name}_output.txt" 2>&1; then
        echo "✓ $test_name completed successfully"
        return 0
    else
        local exit_code=$?
        echo "✗ $test_name failed with exit code $exit_code"
        echo "=== $test_name output ==="
        cat "${test_name}_output.txt"
        echo "=== End $test_name output ==="
        return $exit_code
    fi
}

# Run all tests
echo "Running all tests..."
failed_tests=()

run_test "simple_test" "./simple_test" || failed_tests+=("simple_test")
run_test "test_calc" "./tests/test_calculation_functions" || failed_tests+=("test_calc")
run_test "test_structs" "./tests/test_conveyer_structs" || failed_tests+=("test_structs")
run_test "test_tree" "./tests/test_tree_functions" || failed_tests+=("test_tree")
run_test "test_edge_cases" "./tests/test_edge_cases" || failed_tests+=("test_edge_cases")
run_test "test_main" "./tests/test_main_function" || failed_tests+=("test_main")
run_test "test_make_conveyers" "./tests/test_make_conveyers" || failed_tests+=("test_make_conveyers")
run_test "test_travel" "./tests/test_travel_functions" || failed_tests+=("test_travel")
run_test "test_case_step" "./tests/test_case_step_by_step" || failed_tests+=("test_case_step")

# Generate coverage report
echo "Generating coverage report..."
mkdir -p coverage
lcov --rc lcov_branch_coverage=1 --capture --directory . --output-file coverage/coverage.info
lcov --rc lcov_branch_coverage=1 --remove coverage/coverage.info '/usr/*' --output-file coverage/coverage.info
genhtml coverage/coverage.info --output-directory coverage/html

echo "Coverage report generated in coverage/html/index.html"

# Summary
echo "=== Test Summary ==="
if [ ${#failed_tests[@]} -eq 0 ]; then
    echo "✓ All tests passed!"
else
    echo "✗ Failed tests: ${failed_tests[*]}"
    echo "Check the output files above for details."
fi

echo "=== Coverage Summary ==="
lcov --rc lcov_branch_coverage=1 --summary coverage/coverage.info

# Show uncovered lines if any
echo "=== Uncovered Lines ==="
lcov --rc lcov_branch_coverage=1 --list coverage/coverage.info | grep -E "0\.0%|0\.00%" || echo "All lines covered!"

exit ${#failed_tests[@]}
