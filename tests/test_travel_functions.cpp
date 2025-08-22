#include "conveyer.h"
#include "simple_test.h"

using namespace std;

int main() {
    SimpleTest test("Travel Functions Tests");
    
    cout << "Running Travel Functions Unit Tests for Conveyer Project\n" << endl;
    
    // Test get_left_travel function
    cout << "--- Testing get_left_travel Function ---" << endl;
    
    // Test with ground interval (should return 0)
    map<int, ConveyerTravel> ground_travel = {
        {0, ConveyerTravel(0., 0., -1, true)},
        {10, ConveyerTravel(1.0, 2.0, 0, false)}
    };
    Conveyer ground_conveyer(10, 5, 15);
    double ground_result = get_left_travel(ground_conveyer, ground_travel);
    test.assert_equal(0.0, ground_result, "get_left_travel ground interval returns 0");
    
    // Test with non-ground interval
    map<int, ConveyerTravel> non_ground_travel = {
        {0, ConveyerTravel(0., 0., -1, true)},
        {3, ConveyerTravel(1.0, 2.0, 0, false)},
        {8, ConveyerTravel(3.0, 4.0, 1, false)}
    };
    Conveyer non_ground_conveyer(10, 5, 15);
    
    // Test invariant: travel.upper_bound(conveyer.A) finds the interval after conveyer.A
    // For conveyer.A = 5, upper_bound(5) should point to interval starting at 8
    auto upper_bound_it = non_ground_travel.upper_bound(5);
    test.assert_equal(8, upper_bound_it->first, "upper_bound invariant: finds interval after conveyer.A");
    
    // Test invariant: std::prev(it) finds the interval before conveyer.A
    // For conveyer.A = 5, prev(upper_bound) should point to interval starting at 3
    auto prev_it = std::prev(upper_bound_it);
    test.assert_equal(3, prev_it->first, "prev(upper_bound) invariant: finds interval before conveyer.A");
    
    // Test invariant: if prev_it->second.ground is true, return 0
    // In this case, prev_it points to interval at 3, which is not ground, so should calculate travel
    
    // Test invariant: next_right calculation
    // If it == travel.end(), next_right = conveyer.B
    // If it != travel.end(), next_right = it->first
    // In this case, it points to 8, so next_right = 8
    int expected_next_right = 8;
    test.assert_equal(expected_next_right, upper_bound_it->first, "next_right calculation invariant");
    
    // Test invariant: travel calculation formula
    // return (prev_it->second.left + (conveyer.A - prev_it->first) + 
    //         prev_it->second.right + (next_right - conveyer.A)) / 2
    // For prev_it at 3: left=1.0, right=2.0
    // For conveyer.A=5: (conveyer.A - prev_it->first) = 5 - 3 = 2
    // For next_right=8: (next_right - conveyer.A) = 8 - 5 = 3
    // So: (1.0 + 2 + 2.0 + 3) / 2 = (1 + 2 + 2 + 3) / 2 = 8 / 2 = 4.0
    double expected_travel = (1.0 + (5 - 3) + 2.0 + (8 - 5)) / 2.0;
    test.assert_equal(expected_travel, get_left_travel(non_ground_conveyer, non_ground_travel), "get_left_travel calculation invariant");
    
    // Test with conveyer at end of travel map
    map<int, ConveyerTravel> end_travel = {
        {0, ConveyerTravel(0., 0., -1, true)},
        {3, ConveyerTravel(1.0, 2.0, 0, false)}
    };
    Conveyer end_conveyer(10, 5, 15);
    
    // Test invariant: when it == travel.end(), next_right = conveyer.B
    auto end_upper_bound = end_travel.upper_bound(5);
    test.assert_true(end_upper_bound == end_travel.end(), "end case: upper_bound returns end iterator");
    int expected_end_next_right = 15; // conveyer.B
    test.assert_equal(expected_end_next_right, end_conveyer.B, "end case: next_right equals conveyer.B");
    
    double end_result = get_left_travel(end_conveyer, end_travel);
    double expected_end_travel = (1.0 + (5 - 3) + 2.0 + (15 - 5)) / 2.0;
    test.assert_equal(expected_end_travel, end_result, "get_left_travel end case calculation");
    
    // Test get_right_travel function
    cout << "\n--- Testing get_right_travel Function ---" << endl;
    
    // Test with ground interval (should return 0)
    // For right travel, we need the interval before conveyer.B to be ground
    map<int, ConveyerTravel> ground_right_travel = {
        {0, ConveyerTravel(0., 0., -1, true)},
        {10, ConveyerTravel(1.0, 2.0, 0, true)}  // This interval is ground
    };
    double ground_right_result = get_right_travel(ground_conveyer, ground_right_travel);
    test.assert_equal(0.0, ground_right_result, "get_right_travel ground interval returns 0");
    
    // Test with non-ground interval
    // For conveyer.B = 15, upper_bound(15) should point to end
    auto right_upper_bound = non_ground_travel.upper_bound(15);
    test.assert_true(right_upper_bound == non_ground_travel.end(), "get_right_travel upper_bound returns end for conveyer.B");
    
    // Test invariant: prev(upper_bound) finds the interval before conveyer.B
    auto right_prev_it = std::prev(right_upper_bound);
    test.assert_equal(8, right_prev_it->first, "get_right_travel prev(upper_bound) invariant");
    
    // Test invariant: when it == travel.end(), next_right = conveyer.B
    int expected_right_next_right = 15; // conveyer.B
    test.assert_equal(expected_right_next_right, non_ground_conveyer.B, "get_right_travel next_right equals conveyer.B");
    
    // Test invariant: travel calculation formula for right side
    // return (prev_it->second.left + (conveyer.B - prev_it->first) + 
    //         prev_it->second.right + (next_right - conveyer.B)) / 2
    // For prev_it at 8: left=3.0, right=4.0
    // For conveyer.B=15: (conveyer.B - prev_it->first) = 15 - 8 = 7
    // For next_right=15: (next_right - conveyer.B) = 15 - 15 = 0
    // So: (3.0 + 7 + 4.0 + 0) / 2 = (3 + 7 + 4 + 0) / 2 = 14 / 2 = 7.0
    double expected_right_travel = (3.0 + (15 - 8) + 4.0 + (15 - 15)) / 2.0;
    test.assert_equal(expected_right_travel, get_right_travel(non_ground_conveyer, non_ground_travel), "get_right_travel calculation invariant");
    
    // Test with single interval (non-ground)
    map<int, ConveyerTravel> single_travel = {
        {0, ConveyerTravel(0., 0., -1, true)},
        {3, ConveyerTravel(1.5, 2.5, 0, false)}
    };
    Conveyer single_conveyer(10, 5, 15);
    
    // Test invariant: single interval case
    double single_left = get_left_travel(single_conveyer, single_travel);
    double single_right = get_right_travel(single_conveyer, single_travel);
    
    // For left: (1.5 + (5-3) + 2.5 + (15-5)) / 2 = (1.5 + 2 + 2.5 + 10) / 2 = 16 / 2 = 8.0
    double expected_single_left = (1.5 + (5 - 3) + 2.5 + (15 - 5)) / 2.0;
    test.assert_equal(expected_single_left, single_left, "get_left_travel single interval");
    
    // For right: (1.5 + (15-3) + 2.5 + (15-15)) / 2 = (1.5 + 12 + 2.5 + 0) / 2 = 16 / 2 = 8.0
    double expected_single_right = (1.5 + (15 - 3) + 2.5 + (15 - 15)) / 2.0;
    test.assert_equal(expected_single_right, single_right, "get_right_travel single interval");
    
    test.print_summary();
    
    return test.get_failed_count() == 0 ? 0 : 1;
}
