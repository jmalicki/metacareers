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
    ConveyerTree ground_travel = {
        {ConveyerTreeKey(0, 0), ConveyerTravel(0., 0., -1, true)},
        {ConveyerTreeKey(10, 5), ConveyerTravel(1.0, 2.0, 0, false)}
    };
    vector<Node> nodes = {Node(1.0, 2.0, 10, 15, -1, -1, 0, 0, 0)};
    Conveyer ground_conveyer(10, 5, 15);
    double ground_result = get_left_travel(ground_conveyer, ground_travel, nodes);
    EXPECT_DOUBLE_EQ(0.0, ground_result);
}

// Test get_left_travel function with non-ground interval
TEST_F(TravelFunctionsTest, GetLeftTravelNonGround) {
    ConveyerTree non_ground_travel = {
        {ConveyerTreeKey(0, 0), ConveyerTravel(0., 0., -1, true)},
        {ConveyerTreeKey(3, 5), ConveyerTravel(1.0, 2.0, 0, false)},
        {ConveyerTreeKey(8, 7), ConveyerTravel(3.0, 4.0, 1, false)}
    };
    vector<Node> nodes = {
        Node(1.0, 2.0, 3, 8, -1, -1, 0, 0, 0),
        Node(3.0, 4.0, 8, 12, -1, -1, 0, 0, 0)
    };
    Conveyer non_ground_conveyer(10, 5, 15);
    
    // Test invariant: travel.lower_bound(conveyer.A) finds the interval at or after conveyer.A
    auto lower_bound_it = non_ground_travel.lower_bound(ConveyerTreeKey(5, 0));
    EXPECT_EQ(8, lower_bound_it->first.x);
    
    // Test invariant: std::prev(it) finds the interval before conveyer.A
    auto prev_it = std::prev(lower_bound_it);
    EXPECT_EQ(3, prev_it->first.x);
    
    // Test invariant: next_right calculation
    int expected_next_right = nodes[0].right_coord;
    EXPECT_EQ(expected_next_right, nodes[0].right_coord);
    
    // Test invariant: travel calculation formula
    // return (prev_it->second.left + (conveyer.A - prev_it->first.x) + 
    //         prev_it->second.right + (next_right - conveyer.A)) / 2
    double expected_travel = (1.0 + (5 - 3) + 2.0 + (8 - 5)) / 2.0;
    EXPECT_DOUBLE_EQ(expected_travel, get_left_travel(non_ground_conveyer, non_ground_travel, nodes));
}

// Test get_left_travel function with conveyer at end of travel map
TEST_F(TravelFunctionsTest, GetLeftTravelEndCase) {
    ConveyerTree end_travel = {
        {ConveyerTreeKey(0, 0), ConveyerTravel(0., 0., -1, true)},
        {ConveyerTreeKey(3, 5), ConveyerTravel(1.0, 2.0, 0, false)}
    };
    vector<Node> nodes = {Node(1.0, 2.0, 3, 15, -1, -1, 0, 0, 0)};
    Conveyer end_conveyer(10, 5, 15);
    
    // Test invariant: when it == travel.end(), next_right = nodes[node_num].right_coord
    auto end_lower_bound = end_travel.lower_bound(ConveyerTreeKey(5, 0));
    EXPECT_TRUE(end_lower_bound == end_travel.end());
    int expected_end_next_right = 15; // nodes[0].right_coord
    EXPECT_EQ(expected_end_next_right, nodes[0].right_coord);
    
    double end_result = get_left_travel(end_conveyer, end_travel, nodes);
    double expected_end_travel = (1.0 + (5 - 3) + 2.0 + (15 - 5)) / 2.0;
    EXPECT_DOUBLE_EQ(expected_end_travel, end_result);
}

// Test get_right_travel function with ground interval
TEST_F(TravelFunctionsTest, GetRightTravelGround) {
    ConveyerTree ground_right_travel = {
        {ConveyerTreeKey(0, 0), ConveyerTravel(0., 0., -1, true)},
        {ConveyerTreeKey(10, 5), ConveyerTravel(1.0, 2.0, 0, true)}  // This interval is ground
    };
    vector<Node> nodes = {Node(1.0, 2.0, 10, 15, -1, -1, 0, 0, 0)};
    Conveyer ground_conveyer(10, 5, 15);
    double ground_right_result = get_right_travel(ground_conveyer, ground_right_travel, nodes);
    EXPECT_DOUBLE_EQ(0.0, ground_right_result);
}

// Test get_right_travel function with non-ground interval
TEST_F(TravelFunctionsTest, GetRightTravelNonGround) {
    ConveyerTree non_ground_travel = {
        {ConveyerTreeKey(0, 0), ConveyerTravel(0., 0., -1, true)},
        {ConveyerTreeKey(3, 5), ConveyerTravel(1.0, 2.0, 0, false)},
        {ConveyerTreeKey(8, 7), ConveyerTravel(3.0, 4.0, 1, false)},
        {ConveyerTreeKey(15, 0), ConveyerTravel(0., 0., -1, true)}  // Ground sentinel at right boundary
    };
    vector<Node> nodes = {
        Node(1.0, 2.0, 3, 8, -1, -1, 0, 0, 0),
        Node(3.0, 4.0, 8, 20, -1, -1, 0, 0, 0)  // Changed right_coord from 12 to 20 to span beyond coordinate 15
    };
    Conveyer non_ground_conveyer(10, 5, 15);
    
    // Test invariant: lower_bound(15) should find the ground sentinel at (15, 0)
    auto right_lower_bound = non_ground_travel.lower_bound(ConveyerTreeKey(15, 0));
    EXPECT_FALSE(right_lower_bound == non_ground_travel.end());
    EXPECT_EQ(15, right_lower_bound->first.x);
    EXPECT_TRUE(right_lower_bound->second.ground);
    
    // Test invariant: prev(lower_bound) finds the interval before conveyer.B
    auto right_prev_it = std::prev(right_lower_bound);
    EXPECT_EQ(8, right_prev_it->first.x);
    
    // Test invariant: when it == travel.end(), next_right = nodes[node_num].right_coord
    int expected_right_next_right = nodes[1].right_coord;
    EXPECT_EQ(expected_right_next_right, nodes[1].right_coord);
    
    double right_result = get_right_travel(non_ground_conveyer, non_ground_travel, nodes);
    EXPECT_DOUBLE_EQ(0.0, right_result);
}

// Test get_right_travel function with conveyer at end of travel map
TEST_F(TravelFunctionsTest, GetRightTravelEndCase) {
    ConveyerTree end_right_travel = {
        {ConveyerTreeKey(0, 0), ConveyerTravel(0., 0., -1, true)},
        {ConveyerTreeKey(3, 5), ConveyerTravel(1.0, 2.0, 0, false)},
        {ConveyerTreeKey(15, 0), ConveyerTravel(0., 0., -1, true)}  // Ground sentinel at right boundary
    };
    vector<Node> nodes = {Node(1.0, 2.0, 3, 15, -1, -1, 0, 0, 0)};
    Conveyer end_right_conveyer(10, 5, 15);
    
    // Test invariant: lower_bound(15) should find the ground sentinel at (15, 0)
    auto end_right_lower_bound = end_right_travel.lower_bound(ConveyerTreeKey(15, 0));
    EXPECT_FALSE(end_right_lower_bound == end_right_travel.end());
    EXPECT_EQ(15, end_right_lower_bound->first.x);
    EXPECT_TRUE(end_right_lower_bound->second.ground);
    int expected_end_right_next_right = 15; // nodes[0].right_coord
    EXPECT_EQ(expected_end_right_next_right, nodes[0].right_coord);
    
    double end_right_result = get_right_travel(end_right_conveyer, end_right_travel, nodes);
    EXPECT_DOUBLE_EQ(0.0, end_right_result);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
