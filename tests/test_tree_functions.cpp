#include "conveyer.h"
#include "simple_test.h"

using namespace std;

int main() {
    SimpleTest test("Tree Functions Tests");
    
    cout << "Running Tree Functions Unit Tests for Conveyer Project\n" << endl;
    
    // Test make_tree function
    cout << "--- Testing make_tree Function ---" << endl;
    
    // Test with empty conveyers
    vector<Conveyer> empty_conveyers;
    auto result_empty = make_tree(std::move(empty_conveyers));
    auto& travel_empty = result_empty.first;
    auto& nodes_empty = result_empty.second;
    test.assert_equal(1, (int)travel_empty.size(), "make_tree empty size");
    test.assert_equal(0, (int)nodes_empty.size(), "make_tree empty nodes");
    
    // Test invariant: ground interval always exists at coordinate 0
    auto ground_it = travel_empty.find(0);
    test.assert_true(ground_it != travel_empty.end(), "make_tree ground interval exists");
    test.assert_true(ground_it->second.ground, "make_tree ground interval is ground");
    test.assert_equal(-1, ground_it->second.node_num, "make_tree ground node_num is -1");
    
    // Test with single conveyer
    vector<Conveyer> single_conveyers = {Conveyer(10, 5, 15)};
    auto result_single = make_tree(std::move(single_conveyers));
    auto& travel_single = result_single.first;
    auto& nodes_single = result_single.second;
    test.assert_equal(3, (int)travel_single.size(), "make_tree single has 3 intervals");
    test.assert_equal(1, (int)nodes_single.size(), "make_tree single nodes");
    
    // Test invariant: ground interval is still there
    ground_it = travel_single.find(0);
    test.assert_true(ground_it != travel_single.end(), "make_tree single ground interval exists");
    test.assert_true(ground_it->second.ground, "make_tree single ground interval is ground");
    
    // Test invariant: new interval starts at conveyer.A + 1
    // For conveyer at [5,15], new interval should start at 6
    auto conveyer_interval = travel_single.find(6);
    test.assert_true(conveyer_interval != travel_single.end(), "make_tree single conveyer interval exists at A+1");
    test.assert_false(conveyer_interval->second.ground, "make_tree single conveyer interval is not ground");
    test.assert_equal(0, conveyer_interval->second.node_num, "make_tree single conveyer interval node_num is 0");
    
    // Test invariant: last interval is at conveyer.B (ground)
    auto last_it = travel_single.find(15);
    test.assert_true(last_it != travel_single.end(), "make_tree single last interval exists");
    test.assert_true(last_it->second.ground, "make_tree single last interval is ground");
    
    // Test invariant: length 1 conveyers are skipped
    vector<Conveyer> length_one_conveyers = {Conveyer(10, 5, 6)};
    auto result_length_one = make_tree(std::move(length_one_conveyers));
    auto& travel_length_one = result_length_one.first;
    auto& nodes_length_one = result_length_one.second;
    test.assert_equal(1, (int)travel_length_one.size(), "make_tree length one size");
    test.assert_equal(0, (int)nodes_length_one.size(), "make_tree length one nodes");
    
    // Test with multiple conveyers
    vector<Conveyer> multiple_conveyers = {Conveyer(10, 5, 15), Conveyer(20, 8, 18)};
    auto result_multiple = make_tree(std::move(multiple_conveyers));
    auto& travel_multiple = result_multiple.first;
    auto& nodes_multiple = result_multiple.second;
    test.assert_equal(4, (int)travel_multiple.size(), "make_tree multiple has 4 intervals");
    test.assert_equal(2, (int)nodes_multiple.size(), "make_tree multiple nodes");
    
    // Test invariant: conveyers are processed in height order (bottom to top)
    // First conveyer (height 10) should be processed first, then second (height 20)
    // Node 0 should correspond to first conveyer, Node 1 to second conveyer
    test.assert_equal(5, nodes_multiple[0].left_coord, "make_tree multiple first node left_coord");
    test.assert_equal(15, nodes_multiple[0].right_coord, "make_tree multiple first node right_coord");
    test.assert_equal(8, nodes_multiple[1].left_coord, "make_tree multiple second node left_coord");
    test.assert_equal(18, nodes_multiple[1].right_coord, "make_tree multiple second node right_coord");
    
    // Test invariant: map keys represent leftmost coordinate that can fall onto conveyer
    // For conveyer [5,15], key should be 6 (5+1)
    // For conveyer [8,18], key should be 9 (8+1)
    test.assert_true(travel_multiple.find(6) != travel_multiple.end(), "make_tree multiple first conveyer interval exists");
    test.assert_true(travel_multiple.find(9) != travel_multiple.end(), "make_tree multiple second conveyer interval exists");
    
    // Test invariant: intervals are properly connected
    // Each interval should have proper left_node and right_node references
    test.assert_true(nodes_multiple[0].left_node >= -1, "make_tree multiple first node left_node valid");
    test.assert_true(nodes_multiple[0].right_node >= -1, "make_tree multiple first node right_node valid");
    test.assert_true(nodes_multiple[1].left_node >= -1, "make_tree multiple second node left_node valid");
    test.assert_true(nodes_multiple[1].right_node >= -1, "make_tree multiple second node right_node valid");
    
    // Test with overlapping conveyers (should handle properly)
    vector<Conveyer> overlapping_conveyers = {Conveyer(10, 5, 15), Conveyer(10, 7, 12)};
    auto result_overlap = make_tree(std::move(overlapping_conveyers));
    auto& travel_overlap = result_overlap.first;
    auto& nodes_overlap = result_overlap.second;
    test.assert_true((int)travel_overlap.size() >= 3, "make_tree overlap has at least 3 intervals");
    test.assert_equal(2, (int)nodes_overlap.size(), "make_tree overlap nodes");
    
    // Test invariant: overlapping conveyers at same height are handled
    // Both conveyers should be processed and create nodes
    test.assert_true(nodes_overlap[0].left_coord == 5 || nodes_overlap[0].left_coord == 7, "make_tree overlap first node valid coords");
    test.assert_true(nodes_overlap[1].left_coord == 5 || nodes_overlap[1].left_coord == 7, "make_tree overlap second node valid coords");
    
    test.print_summary();
    
    return test.get_failed_count() == 0 ? 0 : 1;
}
