#include <gtest/gtest.h>
#include "conveyer.h"

using namespace std;

// Test fixture for travel functions tests
class TravelFunctionsTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Setup code if needed
    }
};

// Test get_left_travel function with ground interval
TEST_F(TravelFunctionsTest, GetLeftTravelGround) {
    map<int, ConveyerTravel> ground_travel = {
        {0, ConveyerTravel(0., 0., -1, true)},
        {10, ConveyerTravel(1.0, 2.0, 0, false)}
    };
    Conveyer ground_conveyer(10, 5, 15);
    double ground_result = get_left_travel(ground_conveyer, ground_travel);
    EXPECT_DOUBLE_EQ(0.0, ground_result);
}

// Test get_left_travel function with non-ground interval
TEST_F(TravelFunctionsTest, GetLeftTravelNonGround) {
    map<int, ConveyerTravel> non_ground_travel = {
        {0, ConveyerTravel(0., 0., -1, true)},
        {3, ConveyerTravel(1.0, 2.0, 0, false)},
        {8, ConveyerTravel(3.0, 4.0, 1, false)}
    };
    Conveyer non_ground_conveyer(10, 5, 15);
    
    // Test invariant: travel.upper_bound(conveyer.A) finds the interval after conveyer.A
    auto upper_bound_it = non_ground_travel.upper_bound(5);
    EXPECT_EQ(8, upper_bound_it->first);
    
    // Test invariant: std::prev(it) finds the interval before conveyer.A
    auto prev_it = std::prev(upper_bound_it);
    EXPECT_EQ(3, prev_it->first);
    
    // Test invariant: next_right calculation
    int expected_next_right = 8;
    EXPECT_EQ(expected_next_right, upper_bound_it->first);
    
    // Test invariant: travel calculation formula
    // return (prev_it->second.left + (conveyer.A - prev_it->first) + 
    //         prev_it->second.right + (next_right - conveyer.A)) / 2
    double expected_travel = (1.0 + (5 - 3) + 2.0 + (8 - 5)) / 2.0;
    EXPECT_DOUBLE_EQ(expected_travel, get_left_travel(non_ground_conveyer, non_ground_travel));
}

// Test get_left_travel function with conveyer at end of travel map
TEST_F(TravelFunctionsTest, GetLeftTravelEndCase) {
    map<int, ConveyerTravel> end_travel = {
        {0, ConveyerTravel(0., 0., -1, true)},
        {3, ConveyerTravel(1.0, 2.0, 0, false)}
    };
    Conveyer end_conveyer(10, 5, 15);
    
    // Test invariant: when it == travel.end(), next_right = conveyer.B
    auto end_upper_bound = end_travel.upper_bound(5);
    EXPECT_TRUE(end_upper_bound == end_travel.end());
    int expected_end_next_right = 15; // conveyer.B
    EXPECT_EQ(expected_end_next_right, end_conveyer.B);
    
    double end_result = get_left_travel(end_conveyer, end_travel);
    double expected_end_travel = (1.0 + (5 - 3) + 2.0 + (15 - 5)) / 2.0;
    EXPECT_DOUBLE_EQ(expected_end_travel, end_result);
}

// Test get_right_travel function with ground interval
TEST_F(TravelFunctionsTest, GetRightTravelGround) {
    map<int, ConveyerTravel> ground_right_travel = {
        {0, ConveyerTravel(0., 0., -1, true)},
        {10, ConveyerTravel(1.0, 2.0, 0, true)}  // This interval is ground
    };
    Conveyer ground_conveyer(10, 5, 15);
    double ground_right_result = get_right_travel(ground_conveyer, ground_right_travel);
    EXPECT_DOUBLE_EQ(0.0, ground_right_result);
}

// Test get_right_travel function with non-ground interval
TEST_F(TravelFunctionsTest, GetRightTravelNonGround) {
    map<int, ConveyerTravel> non_ground_travel = {
        {0, ConveyerTravel(0., 0., -1, true)},
        {3, ConveyerTravel(1.0, 2.0, 0, false)},
        {8, ConveyerTravel(3.0, 4.0, 1, false)}
    };
    Conveyer non_ground_conveyer(10, 5, 15);
    
    // Test invariant: upper_bound(15) should point to end
    auto right_upper_bound = non_ground_travel.upper_bound(15);
    EXPECT_TRUE(right_upper_bound == non_ground_travel.end());
    
    // Test invariant: prev(upper_bound) finds the interval before conveyer.B
    auto right_prev_it = std::prev(right_upper_bound);
    EXPECT_EQ(8, right_prev_it->first);
    
    // Test invariant: when it == travel.end(), next_right = conveyer.B
    int expected_right_next_right = 15; // conveyer.B
    EXPECT_EQ(expected_right_next_right, non_ground_conveyer.B);
    
    // Test invariant: travel calculation formula for right side
    double expected_right_travel = (3.0 + (15 - 8) + 4.0 + (15 - 15)) / 2.0;
    EXPECT_DOUBLE_EQ(expected_right_travel, get_right_travel(non_ground_conveyer, non_ground_travel));
}

// Test both travel functions with single interval
TEST_F(TravelFunctionsTest, SingleInterval) {
    map<int, ConveyerTravel> single_travel = {
        {0, ConveyerTravel(0., 0., -1, true)},
        {3, ConveyerTravel(1.5, 2.5, 0, false)}
    };
    Conveyer single_conveyer(10, 5, 15);
    
    double single_left = get_left_travel(single_conveyer, single_travel);
    double single_right = get_right_travel(single_conveyer, single_travel);
    
    // For left: (1.5 + (5-3) + 2.5 + (15-5)) / 2 = (1.5 + 2 + 2.5 + 10) / 2 = 16 / 2 = 8.0
    double expected_single_left = (1.5 + (5 - 3) + 2.5 + (15 - 5)) / 2.0;
    EXPECT_DOUBLE_EQ(expected_single_left, single_left);
    
    // For right: (1.5 + (15-3) + 2.5 + (15-15)) / 2 = (1.5 + 12 + 2.5 + 0) / 2 = 16 / 2 = 8.0
    double expected_single_right = (1.5 + (15 - 3) + 2.5 + (15 - 15)) / 2.0;
    EXPECT_DOUBLE_EQ(expected_single_right, single_right);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
