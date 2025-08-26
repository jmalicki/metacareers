#!/bin/bash

# Test runner script for Conveyer Project
# Runs all individual test files and provides a comprehensive summary

set -e  # Exit on any error

echo "🧪 Running All Unit Tests for Conveyer Project"
echo "=============================================="
echo ""

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# Test files
TEST_FILES=(
    "test_conveyer_structs"
    "test_make_conveyers"
    "test_travel_functions"
    "test_tree_functions"
    "test_calculation_functions"
    "test_main_function"
)

# Track results
TOTAL_TESTS=0
PASSED_TESTS=0
FAILED_TESTS=0
FAILED_FILES=()

# Function to run a test file
run_test() {
    local test_file=$1
    local test_name=$(echo $test_file | sed 's/test_//' | sed 's/_/ /g')
    
    echo -e "${BLUE}Running ${test_name} tests...${NC}"
    
    if [ -f "${test_file}" ]; then
        # Run the test and capture output
        if ./${test_file} > /tmp/test_output_${test_file} 2>&1; then
            echo -e "${GREEN}✓ ${test_name} tests passed${NC}"
            PASSED_TESTS=$((PASSED_TESTS + 1))
        else
            echo -e "${RED}✗ ${test_name} tests failed${NC}"
            FAILED_TESTS=$((FAILED_TESTS + 1))
            FAILED_FILES+=("$test_file")
        fi
        
        # Show test output
        cat /tmp/test_output_${test_file}
        echo ""
    else
        echo -e "${RED}✗ Test file ${test_file} not found${NC}"
        FAILED_TESTS=$((FAILED_TESTS + 1))
        FAILED_FILES+=("$test_file")
    fi
}

# Build all test files
echo -e "${YELLOW}Building test files...${NC}"
for test_file in "${TEST_FILES[@]}"; do
    echo "Building ${test_file}..."
    g++ -std=c++17 -Wall -Wextra -pedantic -o ${test_file} ${test_file}.cpp ../conveyer.cpp -I..
done
echo ""

# Run all tests
for test_file in "${TEST_FILES[@]}"; do
    run_test "$test_file"
    TOTAL_TESTS=$((TOTAL_TESTS + 1))
done

# Print summary
echo "=============================================="
echo -e "${BLUE}📊 Test Summary${NC}"
echo "=============================================="
echo -e "Total test suites: ${TOTAL_TESTS}"
echo -e "Passed: ${GREEN}${PASSED_TESTS}${NC}"
echo -e "Failed: ${RED}${FAILED_TESTS}${NC}"

if [ ${FAILED_TESTS} -eq 0 ]; then
    echo -e "\n${GREEN}🎉 All test suites passed!${NC}"
    exit 0
else
    echo -e "\n${RED}❌ Some test suites failed:${NC}"
    for failed_file in "${FAILED_FILES[@]}"; do
        echo -e "  - ${failed_file}"
    done
    exit 1
fi
