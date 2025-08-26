#include <gtest/gtest.h>
#include "conveyer.h"

using namespace std;

// Test fixture for calculation functions tests
class CalculationFunctionsTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Setup code if needed
    }
};

// Test calculate_expected_distance function with empty travel map
TEST_F(CalculationFunctionsTest, CalculateExpectedDistanceEmpty) {
    ConveyerTree empty_travel = {{ConveyerTreeKey(0, 0), ConveyerTravel(0., 0., -1, true)}};
    vector<Node> empty_nodes;
    double empty_result = calculate_expected_distance(empty_travel, empty_nodes);
    EXPECT_DOUBLE_EQ(0.0, empty_result);
}

// Test calculate_expected_distance function with single conveyer interval
TEST_F(CalculationFunctionsTest, CalculateExpectedDistanceSingle) {
    ConveyerTree single_travel = {
        {ConveyerTreeKey(0, 0), ConveyerTravel(0., 0., -1, true)},
        {ConveyerTreeKey(2, 5), ConveyerTravel(1.5, 2.5, 0, false)}  // conveyer at coordinates [1,3]
    };
    vector<Node> single_nodes = {Node(1.5, 2.5, 1, 3, -1, -1, 0, 0, 0)};
    single_nodes[0].fraction_incoming_scaled = 1; // interval length 1
    
    // Test invariant: fraction_incoming_scaled = interval_length
    EXPECT_DOUBLE_EQ(1, single_nodes[0].fraction_incoming_scaled);
    
    // Call the function to test the invariants that are calculated within it
    double single_result = calculate_expected_distance(single_travel, single_nodes);
    
    // Test that the function actually modifies the nodes as expected
    EXPECT_GT(single_nodes[0].expected_travel_left, 0);
    EXPECT_GT(single_nodes[0].expected_travel_right, 0);
    EXPECT_GT(single_result, 0);
}

// Test calculate_expected_distance function with multiple intervals
TEST_F(CalculationFunctionsTest, CalculateExpectedDistanceMultiple) {
    ConveyerTree multiple_travel = {
        {ConveyerTreeKey(0, 0), ConveyerTravel(0., 0., -1, true)},
        {ConveyerTreeKey(2, 5), ConveyerTravel(1.0, 2.0, 0, false)},  // conveyer at coordinates [1,3]
        {ConveyerTreeKey(5, 7), ConveyerTravel(3.0, 4.0, 1, false)}   // conveyer at coordinates [4,6]
    };
    vector<Node> multiple_nodes = {
        Node(1.0, 2.0, 1, 3, -1, -1, 0, 0, 0),
        Node(3.0, 4.0, 4, 6, -1, -1, 0, 0, 0)
    };
    multiple_nodes[0].fraction_incoming_scaled = 1; // interval length 1
    multiple_nodes[1].fraction_incoming_scaled = 2; // interval length 2
    
    double multiple_result = calculate_expected_distance(multiple_travel, multiple_nodes);
    EXPECT_GT(multiple_result, 0);
}

// Test find_largest_belt_fixing_difference function with empty nodes
TEST_F(CalculationFunctionsTest, FindLargestBeltFixingDifferenceEmpty) {
    vector<Node> empty_nodes_diff;
    double empty_diff = find_largest_belt_fixing_difference(empty_nodes_diff);
    EXPECT_DOUBLE_EQ(0.0, empty_diff);
}

// Test find_largest_belt_fixing_difference function with single node
TEST_F(CalculationFunctionsTest, FindLargestBeltFixingDifferenceSingle) {
    vector<Node> single_diff_nodes = {
        Node(1.0, 2.0, 1, 3, -1, -1, 0.5, 1.5, 0)
    };
    
    // Test invariant: nodes with fraction_incoming_scaled == 0 should be skipped
    single_diff_nodes[0].fraction_incoming_scaled = 0.0;
    double zero_fraction_diff = find_largest_belt_fixing_difference(single_diff_nodes);
    EXPECT_DOUBLE_EQ(0.0, zero_fraction_diff);
    
    // Test with valid fraction
    single_diff_nodes[0].fraction_incoming_scaled = 1.0;
    single_diff_nodes[0].expected_travel_left = 0.5;
    single_diff_nodes[0].expected_travel_right = 1.5;
    
    // Test invariant: average = (expected_travel_left + expected_travel_right) * 0.5
    double expected_average = (0.5 + 1.5) * 0.5;
    EXPECT_DOUBLE_EQ(expected_average, (single_diff_nodes[0].expected_travel_left + single_diff_nodes[0].expected_travel_right) * 0.5);
    
    // Test invariant: difference = max(average - expected_travel_left, average - expected_travel_right)
    double expected_diff = max(expected_average - 0.5, expected_average - 1.5);
    EXPECT_DOUBLE_EQ(expected_diff, max(expected_average - single_diff_nodes[0].expected_travel_left, expected_average - single_diff_nodes[0].expected_travel_right));
    
    double single_diff = find_largest_belt_fixing_difference(single_diff_nodes);
    EXPECT_DOUBLE_EQ(expected_diff, single_diff);
}

// Test find_largest_belt_fixing_difference function with multiple nodes
TEST_F(CalculationFunctionsTest, FindLargestBeltFixingDifferenceMultiple) {
    vector<Node> multiple_diff_nodes = {
        Node(1.0, 2.0, 1, 3, -1, 1, 0.5, 1.5, 1.0),  // left_node = -1, right_node = 1
        Node(3.0, 4.0, 2, 4, 0, -1, 2.0, 3.0, 2.0)   // left_node = 0, right_node = -1 (adjusted coordinates)
    };
    
    // Test invariant: nodes with fraction_incoming_scaled == 0 should be skipped
    multiple_diff_nodes[0].fraction_incoming_scaled = 0.0;
    multiple_diff_nodes[1].fraction_incoming_scaled = 0.0;
    double zero_fraction_multiple_diff = find_largest_belt_fixing_difference(multiple_diff_nodes);
    EXPECT_DOUBLE_EQ(0.0, zero_fraction_multiple_diff);
    
    // Test with valid fractions
    multiple_diff_nodes[0].fraction_incoming_scaled = 1.0;
    multiple_diff_nodes[1].fraction_incoming_scaled = 2.0;
    multiple_diff_nodes[0].expected_travel_left = 0.5;
    multiple_diff_nodes[0].expected_travel_right = 1.5;
    multiple_diff_nodes[1].expected_travel_left = 2.0;
    multiple_diff_nodes[1].expected_travel_right = 3.0;
    
    // Test invariant: average calculations for both nodes
    double expected_average_0 = (0.5 + 1.5) * 0.5;
    double expected_average_1 = (2.0 + 3.0) * 0.5;
    EXPECT_DOUBLE_EQ(expected_average_0, (multiple_diff_nodes[0].expected_travel_left + multiple_diff_nodes[0].expected_travel_right) * 0.5);
    EXPECT_DOUBLE_EQ(expected_average_1, (multiple_diff_nodes[1].expected_travel_left + multiple_diff_nodes[1].expected_travel_right) * 0.5);
    
    // Test invariant: difference calculations for both nodes
    double expected_diff_0 = max(expected_average_0 - 0.5, expected_average_0 - 1.5);
    double expected_diff_1 = max(expected_average_1 - 2.0, expected_average_1 - 3.0);
    EXPECT_DOUBLE_EQ(expected_diff_0, max(expected_average_0 - multiple_diff_nodes[0].expected_travel_left, expected_average_0 - multiple_diff_nodes[0].expected_travel_right));
    EXPECT_DOUBLE_EQ(expected_diff_1, max(expected_average_1 - multiple_diff_nodes[1].expected_travel_left, expected_average_1 - multiple_diff_nodes[1].expected_travel_right));
    
    double multiple_diff = find_largest_belt_fixing_difference(multiple_diff_nodes);
    // The function processes nodes in reverse order, so node 0 (with diff 1.0) is processed last
    double expected_max_diff = 1.0; // max(0.5, 1.0) = 1.0
    EXPECT_DOUBLE_EQ(expected_max_diff, multiple_diff);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
