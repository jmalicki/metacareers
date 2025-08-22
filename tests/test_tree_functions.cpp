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
        cout << "\n=== Tree Functions Tests Summary ===" << endl;
        cout << "Passed: " << passed << endl;
        cout << "Failed: " << failed << endl;
        cout << "Total: " << (passed + failed) << endl;
        
        if (failed == 0) {
            cout << "🎉 All tree function tests passed!" << endl;
        } else {
            cout << "❌ Some tree function tests failed!" << endl;
        }
    }
    
    int get_failed_count() const {
        return failed;
    }
};

int main() {
    SimpleTest test;
    
    cout << "Running Tree Functions Unit Tests for Conveyer Project\n" << endl;
    
    // Test make_tree function
    cout << "--- Testing make_tree Function ---" << endl;
    
    // Test with empty conveyers
    vector<Conveyer> empty_conveyers;
    auto [travel_empty, nodes_empty] = make_tree(std::move(empty_conveyers));
    test.assert_equal(1, (int)travel_empty.size(), "make_tree empty size");
    test.assert_equal(0, (int)nodes_empty.size(), "make_tree empty nodes");
    
    // Check that the ground interval is still there
    auto ground_it = travel_empty.find(0);
    test.assert_true(ground_it != travel_empty.end(), "make_tree ground interval exists");
    test.assert_true(ground_it->second.ground, "make_tree ground interval is ground");
    
    // Test with single conveyer
    vector<Conveyer> single_conveyers = {Conveyer(10, 5, 15)};
    auto [travel_single, nodes_single] = make_tree(std::move(single_conveyers));
    test.assert_true((int)travel_single.size() ==, "make_tree single has 3 intervals");
    test.assert_equal(1, (int)nodes_single.size(), "make_tree single nodes");
    
    // Check that the ground interval is still there
    ground_it = travel_single.find(0);
    test.assert_true(ground_it != travel_single.end(), "make_tree single ground interval exists");
    test.assert_true(ground_it->second.ground, "make_tree single ground interval is ground");
    
    // Check that the last interval is also on the ground
    auto last_it = travel_single.find(15);
    test.assert_true(last_it != travel_single.end(), "make_tree single last interval exists");
    test.assert_true(last_it->second.ground, "make_tree single last interval is ground");

    // Test with multiple conveyers
    vector<Conveyer> multiple_conveyers = {Conveyer(10, 5, 15), Conveyer(20, 8, 18)};
    auto [travel_multiple, nodes_multiple] = make_tree(std::move(multiple_conveyers));
    test.assert_true((int)travel_multiple.size() >= 2, "make_tree multiple at least 2 intervals");
    test.assert_equal(2, (int)nodes_multiple.size(), "make_tree multiple nodes");
    
    // Test with overlapping conveyers
    vector<Conveyer> overlapping_conveyers = {Conveyer(10, 5, 15), Conveyer(10, 7, 12)};
    auto [travel_overlap, nodes_overlap] = make_tree(std::move(overlapping_conveyers));
    test.assert_true((int)travel_overlap.size() >= 2, "make_tree overlap at least 2 intervals");
    test.assert_equal(2, (int)nodes_overlap.size(), "make_tree overlap nodes");
    
    // Test with length 1 conveyer (should be skipped)
    vector<Conveyer> length_one_conveyers = {Conveyer(10, 5, 6)};
    auto [travel_length_one, nodes_length_one] = make_tree(std::move(length_one_conveyers));
    test.assert_equal(1, (int)travel_length_one.size(), "make_tree length one size");
    test.assert_equal(0, (int)nodes_length_one.size(), "make_tree length one nodes");
    
    test.print_summary();
    
    return test.get_failed_count() == 0 ? 0 : 1;
}
