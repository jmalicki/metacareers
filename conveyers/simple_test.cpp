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
        cout << "\n=== Test Summary ===" << endl;
        cout << "Passed: " << passed << endl;
        cout << "Failed: " << failed << endl;
        cout << "Total: " << (passed + failed) << endl;
        
        if (failed == 0) {
            cout << "🎉 All tests passed!" << endl;
        } else {
            cout << "❌ Some tests failed!" << endl;
        }
    }
    
    int get_failed_count() const {
        return failed;
    }
};

int main() {
    SimpleTest test;
    
    cout << "Running Simple Unit Tests for Conveyer Project\n" << endl;
    
    // Test Conveyer struct
    Conveyer c(10, 5, 15);
    test.assert_equal(10, c.height, "Conveyer height");
    test.assert_equal(5, c.A, "Conveyer A coordinate");
    test.assert_equal(15, c.B, "Conveyer B coordinate");
    
    // Test ConveyerTravel struct
    ConveyerTravel ct(1.5, 2.5, 3, true);
    test.assert_equal(1.5, ct.left, "ConveyerTravel left");
    test.assert_equal(2.5, ct.right, "ConveyerTravel right");
    test.assert_equal(3, ct.node_num, "ConveyerTravel node_num");
    test.assert_true(ct.ground, "ConveyerTravel ground flag");
    
    // Test Node struct
    Node n(1.0, 2.0, 10, 20, 1, 2, 0.5, 1.5, 0.1);
    test.assert_equal(1.0, n.expected_value_left_drop, "Node expected_value_left_drop");
    test.assert_equal(2.0, n.expected_value_right_drop, "Node expected_value_right_drop");
    test.assert_equal(10, n.left_coord, "Node left_coord");
    test.assert_equal(20, n.right_coord, "Node right_coord");
    test.assert_equal(1, n.left_node, "Node left_node");
    test.assert_equal(2, n.right_node, "Node right_node");
    test.assert_equal(0.5, n.expected_travel_left, "Node expected_travel_left");
    test.assert_equal(1.5, n.expected_travel_right, "Node expected_travel_right");
    test.assert_equal(0.1, n.fraction_incoming_scaled, "Node fraction_incoming_scaled");
    
    // Test make_conveyers function
    vector<int> H = {10, 20, 30};
    vector<int> A = {1, 5, 10};
    vector<int> B = {3, 8, 15};
    
    vector<Conveyer> conveyers = make_conveyers(3, std::move(H), std::move(A), std::move(B));
    test.assert_equal(3, (int)conveyers.size(), "make_conveyers size");
    test.assert_equal(10, conveyers[0].height, "make_conveyers first height");
    test.assert_equal(1, conveyers[0].A, "make_conveyers first A");
    test.assert_equal(3, conveyers[0].B, "make_conveyers first B");
    
    // Test get_left_travel function
    map<int, ConveyerTravel> travel = {
        {0, ConveyerTravel(0.0, 0.0, -1, true)},
        {10, ConveyerTravel(1.0, 2.0, 0, false)}
    };
    
    Conveyer test_conveyer(5, 5, 8);
    double left_result = get_left_travel(test_conveyer, travel);
    test.assert_equal(0.0, left_result, "get_left_travel ground case");
    
    // Test get_right_travel function
    double right_result = get_right_travel(test_conveyer, travel);
    test.assert_equal(0.0, right_result, "get_right_travel ground case");
    
    // Test make_tree function
    vector<Conveyer> empty_conveyers;
    auto [travel_result, nodes_result] = make_tree(std::move(empty_conveyers));
    test.assert_equal(1, (int)travel_result.size(), "make_tree empty size");
    test.assert_equal(0, (int)nodes_result.size(), "make_tree empty nodes");
    
    // Test calculate_expected_distance function
    map<int, ConveyerTravel> empty_travel = {
        {0, ConveyerTravel(0.0, 0.0, -1, true)}
    };
    vector<Node> empty_nodes;
    double distance_result = calculate_expected_distance(empty_travel, empty_nodes);
    test.assert_equal(0.0, distance_result, "calculate_expected_distance empty");
    
    // Test find_largest_belt_fixing_difference function
    vector<Node> empty_nodes_diff;
    double diff_result = find_largest_belt_fixing_difference(empty_nodes_diff);
    test.assert_equal(0.0, diff_result, "find_largest_belt_fixing_difference empty");
    
    // Test main function with empty input
    double main_result = getMinExpectedHorizontalTravelDistance(0, {}, {}, {});
    test.assert_equal(0.0, main_result, "getMinExpectedHorizontalTravelDistance empty");
    
    // Test main function with single conveyer
    vector<int> H_single = {10};
    vector<int> A_single = {5};
    vector<int> B_single = {15};
    double single_result = getMinExpectedHorizontalTravelDistance(1, H_single, A_single, B_single);
    test.assert_true(single_result >= 0.0, "getMinExpectedHorizontalTravelDistance single non-negative");
    
    // Test main function with multiple conveyers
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
    
    test.print_summary();
    
    // Return appropriate exit code based on test results
    return test.get_failed_count() == 0 ? 0 : 1;
}
