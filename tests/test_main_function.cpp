#include "conveyer.h"
#include <iostream>
#include <cassert>
#include <cmath>

using namespace std;

// Simple test framework
class SimpleTest {
private:
    int passed = 0;
    int failed = 0;
    
public:
    void assert_true(bool condition, const string& test_name) {
        if (condition) {
            cout << "✓ PASS: " << test_name << endl;
            passed++;
        } else {
            cout << "✗ FAIL: " << test_name << endl;
            failed++;
        }
    }
    
    void assert_equal(double expected, double actual, const string& test_name, double tolerance = 1e-10) {
        if (abs(expected - actual) < tolerance) {
            cout << "✓ PASS: " << test_name << " (expected: " << expected << ", actual: " << actual << ")" << endl;
            passed++;
        } else {
            cout << "✗ FAIL: " << test_name << " (expected: " << expected << ", actual: " << actual << ")" << endl;
            failed++;
        }
    }
    
    void assert_equal(int expected, int actual, const string& test_name) {
        if (expected == actual) {
            cout << "✓ PASS: " << test_name << " (expected: " << expected << ", actual: " << actual << ")" << endl;
            passed++;
        } else {
            cout << "✗ FAIL: " << test_name << " (expected: " << expected << ", actual: " << actual << ")" << endl;
            failed++;
        }
    }
    
    void print_summary() {
        cout << "\n=== Main Function Tests Summary ===" << endl;
        cout << "Passed: " << passed << endl;
        cout << "Failed: " << failed << endl;
        cout << "Total: " << (passed + failed) << endl;
        
        if (failed == 0) {
            cout << "🎉 All main function tests passed!" << endl;
        } else {
            cout << "❌ Some main function tests failed!" << endl;
        }
    }
    
    int get_failed_count() const {
        return failed;
    }
};

int main() {
    SimpleTest test;
    
    cout << "Running Main Function Unit Tests for Conveyer Project\n" << endl;
    
    // Test getMinExpectedHorizontalTravelDistance function
    cout << "--- Testing getMinExpectedHorizontalTravelDistance Function ---" << endl;
    
    // Test with empty input
    double main_result_empty = getMinExpectedHorizontalTravelDistance(0, {}, {}, {});
    test.assert_equal(0.0, main_result_empty, "getMinExpectedHorizontalTravelDistance empty");
    
    // Test with single conveyer
    vector<int> H_single = {10};
    vector<int> A_single = {5};
    vector<int> B_single = {15};
    double single_result = getMinExpectedHorizontalTravelDistance(1, H_single, A_single, B_single);
    test.assert_true(single_result >= 0.0, "getMinExpectedHorizontalTravelDistance single non-negative");
    
    // Test with multiple conveyers
    vector<int> H_multi = {10, 20};
    vector<int> A_multi = {100000, 400000};
    vector<int> B_multi = {600000, 800000};
    double multi_result = getMinExpectedHorizontalTravelDistance(2, H_multi, A_multi, B_multi);
    test.assert_true(multi_result >= 0.0, "getMinExpectedHorizontalTravelDistance multiple non-negative");
    
    // Test edge case: conveyer length 1
    vector<int> H_edge = {10};
    vector<int> A_edge = {5};
    vector<int> B_edge = {6}; // Length 1
    double edge_result = getMinExpectedHorizontalTravelDistance(1, H_edge, A_edge, B_edge);
    test.assert_true(edge_result >= 0.0, "getMinExpectedHorizontalTravelDistance length 1");
    
    // Test overlapping conveyers
    vector<int> H_overlap = {10, 10}; // Same height
    vector<int> A_overlap = {5, 7};   // Overlapping
    vector<int> B_overlap = {15, 12}; // Overlapping
    double overlap_result = getMinExpectedHorizontalTravelDistance(2, H_overlap, A_overlap, B_overlap);
    test.assert_true(overlap_result >= 0.0, "getMinExpectedHorizontalTravelDistance overlapping");
    
    // Test boundary coordinates
    vector<int> H_boundary = {10};
    vector<int> A_boundary = {0};   // Start at 0
    vector<int> B_boundary = {1000}; // Large end
    double boundary_result = getMinExpectedHorizontalTravelDistance(1, H_boundary, A_boundary, B_boundary);
    test.assert_true(boundary_result >= 0.0, "getMinExpectedHorizontalTravelDistance boundary");
    
    // Test floating point precision
    vector<int> H_precision = {10};
    vector<int> A_precision = {1};
    vector<int> B_precision = {3};
    double precision_result1 = getMinExpectedHorizontalTravelDistance(1, H_precision, A_precision, B_precision);
    double precision_result2 = getMinExpectedHorizontalTravelDistance(1, H_precision, A_precision, B_precision);
    test.assert_equal(precision_result1, precision_result2, "getMinExpectedHorizontalTravelDistance precision consistency");
    
    // Test with large coordinates
    vector<int> H_large = {100, 200, 300};
    vector<int> A_large = {1000000, 2000000, 3000000};
    vector<int> B_large = {1500000, 2500000, 3500000};
    double large_result = getMinExpectedHorizontalTravelDistance(3, H_large, A_large, B_large);
    test.assert_true(large_result >= 0.0, "getMinExpectedHorizontalTravelDistance large coordinates");
    
    // Test with many small conveyers
    vector<int> H_many, A_many, B_many;
    for (int i = 0; i < 10; i++) {
        H_many.push_back(i * 10);
        A_many.push_back(i * 100);
        B_many.push_back(i * 100 + 50);
    }
    double many_result = getMinExpectedHorizontalTravelDistance(10, H_many, A_many, B_many);
    test.assert_true(many_result >= 0.0, "getMinExpectedHorizontalTravelDistance many conveyers");
    
    test.print_summary();
    
    return test.get_failed_count() == 0 ? 0 : 1;
}
