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
        cout << "\n=== Calculation Functions Tests Summary ===" << endl;
        cout << "Passed: " << passed << endl;
        cout << "Failed: " << failed << endl;
        cout << "Total: " << (passed + failed) << endl;
        
        if (failed == 0) {
            cout << "🎉 All calculation function tests passed!" << endl;
        } else {
            cout << "❌ Some calculation function tests failed!" << endl;
        }
    }
    
    int get_failed_count() const {
        return failed;
    }
};

int main() {
    SimpleTest test;
    
    cout << "Running Calculation Functions Unit Tests for Conveyer Project\n" << endl;
    
    // Test calculate_expected_distance function
    cout << "--- Testing calculate_expected_distance Function ---" << endl;
    
    // Test with empty travel map
    map<int, ConveyerTravel> empty_travel = {
        {0, ConveyerTravel(0.0, 0.0, -1, true)}
    };
    vector<Node> empty_nodes;
    double distance_result_empty = calculate_expected_distance(empty_travel, empty_nodes);
    test.assert_equal(0.0, distance_result_empty, "calculate_expected_distance empty");
    
    // Test with single node
    map<int, ConveyerTravel> single_travel = {
        {0, ConveyerTravel(0.0, 0.0, -1, true)},
        {10, ConveyerTravel(1.0, 2.0, 0, false)}
    };
    vector<Node> single_nodes = {
        Node(1.0, 2.0, 10, 20, -1, -1, 0.5, 1.5, 0.1)
    };
    double distance_result_single = calculate_expected_distance(single_travel, single_nodes);
    test.assert_true(distance_result_single >= 0.0, "calculate_expected_distance single non-negative");
    
    // Test find_largest_belt_fixing_difference function
    cout << "\n--- Testing find_largest_belt_fixing_difference Function ---" << endl;
    
    // Test with empty nodes
    vector<Node> empty_nodes_diff;
    double diff_result_empty = find_largest_belt_fixing_difference(empty_nodes_diff);
    test.assert_equal(0.0, diff_result_empty, "find_largest_belt_fixing_difference empty");
    
    // Test with single node
    vector<Node> single_nodes_diff = {
        Node(1.0, 2.0, 10, 20, -1, -1, 0.5, 1.5, 0.1)
    };
    double diff_result_single = find_largest_belt_fixing_difference(single_nodes_diff);
    // Expected: max difference between average (1.0) and min (0.5) = 0.5
    test.assert_equal(0.5, diff_result_single, "find_largest_belt_fixing_difference single node");
    
    // Test with multiple nodes
    vector<Node> multiple_nodes_diff = {
        Node(1.0, 2.0, 10, 20, -1, -1, 0.5, 1.5, 0.1),
        Node(0.5, 1.0, 5, 15, -1, -1, 0.2, 0.8, 0.05)
    };
    double diff_result_multiple = find_largest_belt_fixing_difference(multiple_nodes_diff);
    test.assert_true(diff_result_multiple >= 0.0, "find_largest_belt_fixing_difference multiple non-negative");
    
    // Test with balanced nodes (should have 0 difference)
    vector<Node> balanced_nodes_diff = {
        Node(1.0, 1.0, 10, 20, -1, -1, 1.0, 1.0, 0.1)
    };
    double diff_result_balanced = find_largest_belt_fixing_difference(balanced_nodes_diff);
    test.assert_equal(0.0, diff_result_balanced, "find_largest_belt_fixing_difference balanced");
    
    // Test with extreme difference
    vector<Node> extreme_nodes_diff = {
        Node(0.0, 10.0, 10, 20, -1, -1, 0.0, 10.0, 0.1)
    };
    double diff_result_extreme = find_largest_belt_fixing_difference(extreme_nodes_diff);
    // Expected: max difference between average (5.0) and min (0.0) = 5.0
    test.assert_equal(5.0, diff_result_extreme, "find_largest_belt_fixing_difference extreme");
    
    test.print_summary();
    
    return test.get_failed_count() == 0 ? 0 : 1;
}
