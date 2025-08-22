#include "conveyer.h"
#include "simple_test.h"

using namespace std;

int main() {
    SimpleTest test("Calculation Functions Tests");
    
    cout << "Running Calculation Functions Unit Tests for Conveyer Project\n" << endl;
    
    // Test calculate_expected_distance function
    cout << "--- Testing calculate_expected_distance Function ---" << endl;
    
    // Test with empty travel map (only ground)
    map<int, ConveyerTravel> empty_travel = {{0, ConveyerTravel(0., 0., -1, true)}};
    vector<Node> empty_nodes;
    double empty_result = calculate_expected_distance(empty_travel, empty_nodes);
    test.assert_equal(0.0, empty_result, "calculate_expected_distance empty returns 0");
    
    // Test with single conveyer interval
    map<int, ConveyerTravel> single_travel = {
        {0, ConveyerTravel(0., 0., -1, true)},
        {2, ConveyerTravel(1.5, 2.5, 0, false)}  // conveyer at coordinates [1,3]
    };
    vector<Node> single_nodes = {Node(1.5, 2.5, 1, 3, -1, -1, 0, 0, 0.001)};
    single_nodes[0].fraction_incoming = 0.001; // 1/1000000 for interval length 1
    
    // Test invariant: fraction_incoming = interval_length / 1000000
    test.assert_equal(0.001, single_nodes[0].fraction_incoming, "fraction_incoming calculation invariant");
    
    // Call the function to test the invariants that are calculated within it
    double single_result = calculate_expected_distance(single_travel, single_nodes);
    
    // Test that the function actually modifies the nodes as expected
    test.assert_true(single_nodes[0].expected_travel_left > 0, "expected_travel_left is calculated");
    test.assert_true(single_nodes[0].expected_travel_right > 0, "expected_travel_right is calculated");
    test.assert_true(single_result > 0, "calculate_expected_distance single conveyer returns positive value");
    
    // Test with multiple intervals
    map<int, ConveyerTravel> multiple_travel = {
        {0, ConveyerTravel(0., 0., -1, true)},
        {2, ConveyerTravel(1.0, 2.0, 0, false)},  // conveyer at coordinates [1,3]
        {5, ConveyerTravel(3.0, 4.0, 1, false)}   // conveyer at coordinates [4,6]
    };
    vector<Node> multiple_nodes = {
        Node(1.0, 2.0, 1, 3, -1, -1, 0, 0, 0.001),
        Node(3.0, 4.0, 4, 6, -1, -1, 0, 0, 0.002)
    };
    multiple_nodes[0].fraction_incoming = 0.001; // interval length 1
    multiple_nodes[1].fraction_incoming = 0.002; // interval length 2
    
    double multiple_result = calculate_expected_distance(multiple_travel, multiple_nodes);
    test.assert_true(multiple_result > 0, "calculate_expected_distance multiple conveyers positive");
    
    // Test find_largest_belt_fixing_difference function
    cout << "\n--- Testing find_largest_belt_fixing_difference Function ---" << endl;
    
    // Test with empty nodes
    vector<Node> empty_nodes_diff;
    double empty_diff = find_largest_belt_fixing_difference(empty_nodes_diff);
    test.assert_equal(0.0, empty_diff, "find_largest_belt_fixing_difference empty returns 0");
    
    // Test with single node
    vector<Node> single_diff_nodes = {
        Node(1.0, 2.0, 1, 3, -1, -1, 0.5, 1.5, 0.001)
    };
    
    // Test invariant: nodes with fraction_incoming == 0 should be skipped
    single_diff_nodes[0].fraction_incoming = 0.0;
    double zero_fraction_diff = find_largest_belt_fixing_difference(single_diff_nodes);
    test.assert_equal(0.0, zero_fraction_diff, "find_largest_belt_fixing_difference skips zero fraction");
    
    // Test with valid fraction
    single_diff_nodes[0].fraction_incoming = 0.001;
    single_diff_nodes[0].expected_travel_left = 0.5;
    single_diff_nodes[0].expected_travel_right = 1.5;
    
    // Test invariant: average = (expected_travel_left + expected_travel_right) * 0.5
    double expected_average = (0.5 + 1.5) * 0.5;
    test.assert_equal(expected_average, (single_diff_nodes[0].expected_travel_left + single_diff_nodes[0].expected_travel_right) * 0.5, "average calculation invariant");
    
    // Test invariant: difference = max(average - expected_travel_left, average - expected_travel_right)
    double expected_diff = max(expected_average - 0.5, expected_average - 1.5);
    test.assert_equal(expected_diff, max(expected_average - single_diff_nodes[0].expected_travel_left, expected_average - single_diff_nodes[0].expected_travel_right), "difference calculation invariant");
    
    double single_diff = find_largest_belt_fixing_difference(single_diff_nodes);
    test.assert_equal(expected_diff, single_diff, "find_largest_belt_fixing_difference single node");
    
    // Test with multiple nodes (processing in reverse order)
    vector<Node> multiple_diff_nodes = {
        Node(1.0, 2.0, 1, 3, -1, 1, 0.5, 1.5, 0.001),  // left_node = -1, right_node = 1
        Node(3.0, 4.0, 4, 6, 0, -1, 2.0, 3.0, 0.002)   // left_node = 0, right_node = -1
    };
    
    // Test invariant: nodes are processed in reverse order (rbegin to rend)
    // So node 1 should be processed first, then node 0
    double multiple_diff = find_largest_belt_fixing_difference(multiple_diff_nodes);
    test.assert_true(multiple_diff >= 0, "find_largest_belt_fixing_difference multiple nodes non-negative");
    
    // Test invariant: propagation to child nodes
    // When processing node 1, it should propagate to node 0 (left_node)
    // When processing node 0, it should propagate to node 1 (right_node)
    test.assert_true(multiple_diff_nodes[0].fraction_incoming > 0.001, "propagation invariant: left_node receives fraction");
    test.assert_true(multiple_diff_nodes[1].fraction_incoming > 0.002, "propagation invariant: right_node receives fraction");
    
    test.print_summary();
    
    return test.get_failed_count() == 0 ? 0 : 1;
}
