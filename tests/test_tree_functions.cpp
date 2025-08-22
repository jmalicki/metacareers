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
    
    // Check that the ground interval is still there
    auto ground_it = travel_empty.find(0);
    test.assert_true(ground_it != travel_empty.end(), "make_tree ground interval exists");
    test.assert_true(ground_it->second.ground, "make_tree ground interval is ground");
    
    // Test with single conveyer
    vector<Conveyer> single_conveyers = {Conveyer(10, 5, 15)};
    auto result_single = make_tree(std::move(single_conveyers));
    auto& travel_single = result_single.first;
    auto& nodes_single = result_single.second;
    test.assert_equal(3, (int)travel_single.size(), "make_tree single has 3 intervals");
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
    auto result_multiple = make_tree(std::move(multiple_conveyers));
    auto& travel_multiple = result_multiple.first;
    auto& nodes_multiple = result_multiple.second;
    test.assert_equal(4, (int)travel_multiple.size(), "make_tree multiple has 4 intervals");
    test.assert_equal(2, (int)nodes_multiple.size(), "make_tree multiple nodes");
    
    
    // Test with length 1 conveyer (should be skipped)
    vector<Conveyer> length_one_conveyers = {Conveyer(10, 5, 6)};
    auto result_length_one = make_tree(std::move(length_one_conveyers));
    auto& travel_length_one = result_length_one.first;
    auto& nodes_length_one = result_length_one.second;
    test.assert_equal(1, (int)travel_length_one.size(), "make_tree length one size");
    test.assert_equal(0, (int)nodes_length_one.size(), "make_tree length one nodes");
    
    test.print_summary();
    
    return test.get_failed_count() == 0 ? 0 : 1;
}
