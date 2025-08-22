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
        cout << "\n=== Travel Functions Tests Summary ===" << endl;
        cout << "Passed: " << passed << endl;
        cout << "Failed: " << failed << endl;
        cout << "Total: " << (passed + failed) << endl;
        
        if (failed == 0) {
            cout << "🎉 All travel function tests passed!" << endl;
        } else {
            cout << "❌ Some travel function tests failed!" << endl;
        }
    }
    
    int get_failed_count() const {
        return failed;
    }
};

int main() {
    SimpleTest test;
    
    cout << "Running Travel Functions Unit Tests for Conveyer Project\n" << endl;
    
    // Test get_left_travel function
    cout << "--- Testing get_left_travel Function ---" << endl;
    
    // Test ground case
    map<int, ConveyerTravel> travel_ground = {
        {0, ConveyerTravel(0.0, 0.0, -1, true)},
        {10, ConveyerTravel(1.0, 2.0, 0, false)}
    };
    
    Conveyer c_ground(5, 5, 8);
    double left_result_ground = get_left_travel(c_ground, travel_ground);
    test.assert_equal(0.0, left_result_ground, "get_left_travel ground case");
    
    // Test non-ground case
    map<int, ConveyerTravel> travel_non_ground = {
        {0, ConveyerTravel(0.0, 0.0, -1, true)},
        {5, ConveyerTravel(1.0, 2.0, 0, false)},
        {10, ConveyerTravel(3.0, 4.0, 1, false)}
    };
    
    Conveyer c_non_ground(7, 7, 9);
    double left_result_non_ground = get_left_travel(c_non_ground, travel_non_ground);
    // Expected: (1.0 + (7-5) + 2.0 + (10-7)) / 2 = (1.0 + 2 + 2.0 + 3) / 2 = 4.0
    test.assert_equal(4.0, left_result_non_ground, "get_left_travel non-ground case");
    
    // Test edge case - at boundary
    map<int, ConveyerTravel> travel_boundary = {
        {0, ConveyerTravel(0.0, 0.0, -1, true)},
        {5, ConveyerTravel(1.0, 2.0, 0, false)}
    };
    
    Conveyer c_boundary(5, 5, 8);
    double left_result_boundary = get_left_travel(c_boundary, travel_boundary);
    // Expected: (1.0 + (5-5) + 2.0 + (8-5)) / 2 = (1.0 + 0 + 2.0 + 3) / 2 = 3.0
    test.assert_equal(3.0, left_result_boundary, "get_left_travel boundary case");
    
    // Test get_right_travel function
    cout << "\n--- Testing get_right_travel Function ---" << endl;
    
    // Test ground case
    double right_result_ground = get_right_travel(c_ground, travel_ground);
    test.assert_equal(0.0, right_result_ground, "get_right_travel ground case");
    
    // Test non-ground case
    double right_result_non_ground = get_right_travel(c_non_ground, travel_non_ground);
    // Expected: (1.0 + (9-5) + 2.0 + (10-9)) / 2 = (1.0 + 4 + 2.0 + 1) / 2 = 4.0
    test.assert_equal(4.0, right_result_non_ground, "get_right_travel non-ground case");
    
    // Test edge case - at boundary
    double right_result_boundary = get_right_travel(c_boundary, travel_boundary);
    // Expected: (1.0 + (8-5) + 2.0 + (8-8)) / 2 = (1.0 + 3 + 2.0 + 0) / 2 = 3.0
    test.assert_equal(3.0, right_result_boundary, "get_right_travel boundary case");
    
    // Test with non-ground interval
    map<int, ConveyerTravel> travel_single = {
        {0, ConveyerTravel(0.0, 0.0, -1, true)},
        {5, ConveyerTravel(1.0, 2.0, 0, false)},
        {15, ConveyerTravel(3.0, 4.0, 1, false)}
    };
    
    Conveyer c_single(7, 7, 12);
    double left_result_single = get_left_travel(c_single, travel_single);
    double right_result_single = get_right_travel(c_single, travel_single);
    // Expected: (1.0 + (7-5) + 2.0 + (15-7)) / 2 = (1.0 + 2 + 2.0 + 8) / 2 = 6.5
    test.assert_equal(6.5, left_result_single, "get_left_travel single interval");
    test.assert_equal(6.5, right_result_single, "get_right_travel single interval");
    
    test.print_summary();
    
    return test.get_failed_count() == 0 ? 0 : 1;
}
