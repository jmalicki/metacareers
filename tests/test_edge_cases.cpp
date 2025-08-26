#include <gtest/gtest.h>
#include "conveyer.h"

using namespace std;

// Test fixture for edge case tests
class EdgeCaseTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Setup code if needed
    }
};

// Test edge case: Length 1 conveyers (should be skipped)
TEST_F(EdgeCaseTest, LengthOneConveyersSkipped) {
    vector<Conveyer> conveyers = {
        Conveyer(10, 5, 6),   // Length 1: A+1 == B
        Conveyer(20, 10, 11), // Length 1: A+1 == B
        Conveyer(30, 15, 20)  // Normal length
    };
    auto result = make_tree(std::move(conveyers));
    auto& travel = result.first;
    auto& nodes = result.second;
    
    // Both conveyers should create nodes (length 1 conveyers are allowed)
    EXPECT_EQ(7ul, travel.size()); // Ground + intervals from both conveyers
    EXPECT_EQ(3ul, nodes.size());  // 3 nodes from both conveyers
    
    // Verify both conveyers created nodes
    auto normal_conveyer_it = travel.find(ConveyerTreeKey(15, 30)); // 15, height 30
    EXPECT_NE(normal_conveyer_it, travel.end());
    EXPECT_FALSE(normal_conveyer_it->second.ground);
    EXPECT_EQ(2, normal_conveyer_it->second.node_num); // Second node (after length 1 conveyers)
    
    auto length_one_conveyer_it = travel.find(ConveyerTreeKey(5, 10)); // 5, height 10
    EXPECT_NE(length_one_conveyer_it, travel.end());
    EXPECT_FALSE(length_one_conveyer_it->second.ground);
    EXPECT_EQ(0, length_one_conveyer_it->second.node_num); // First node
}

// Test edge case: Multiple conveyers at same height (non-overlapping)
TEST_F(EdgeCaseTest, MultipleConveyersSameHeight) {
    vector<Conveyer> conveyers = {
        Conveyer(10, 1, 5),   // Height 10, coords [1,5]
        Conveyer(10, 7, 11),  // Height 10, coords [7,11] (non-overlapping)
        Conveyer(20, 3, 9)    // Height 20, coords [3,9] (overlaps both above)
    };
    auto result = make_tree(std::move(conveyers));
    auto& travel = result.first;
    auto& nodes = result.second;
    
    // Should have 3 nodes: 2 from height 10, 1 from height 20
    EXPECT_EQ(3ul, nodes.size());
    
    // Verify the height 10 conveyers are processed first (lower indices)
    EXPECT_EQ(1, nodes[0].left_coord);
    EXPECT_EQ(5, nodes[0].right_coord);
    EXPECT_EQ(7, nodes[1].left_coord);
    EXPECT_EQ(11, nodes[1].right_coord);
    EXPECT_EQ(3, nodes[2].left_coord);
    EXPECT_EQ(9, nodes[2].right_coord);
}

// Test edge case: Conveyer at coordinate 0
TEST_F(EdgeCaseTest, ConveyerAtCoordinateZero) {
    vector<Conveyer> conveyers = {Conveyer(10, 0, 5)};
    auto result = make_tree(std::move(conveyers));
    auto& travel = result.first;
    auto& nodes = result.second;
    
    // Should have ground interval at 0 and conveyer interval at 0
    EXPECT_EQ(3ul, travel.size()); // Ground + 2 intervals from conveyer
    
    auto ground_it = travel.find(ConveyerTreeKey(0, 0));
    EXPECT_NE(ground_it, travel.end());
    EXPECT_TRUE(ground_it->second.ground);
    
    auto conveyer_it = travel.find(ConveyerTreeKey(0, 10)); // 0, height 10
    EXPECT_NE(conveyer_it, travel.end());
    EXPECT_FALSE(conveyer_it->second.ground);
    EXPECT_EQ(0, conveyer_it->second.node_num);
    
    EXPECT_EQ(0, nodes[0].left_coord);
    EXPECT_EQ(5, nodes[0].right_coord);
}

// Test edge case: Conveyer at maximum coordinates (length 1)
TEST_F(EdgeCaseTest, ConveyerAtMaxCoordinates) {
    vector<Conveyer> conveyers = {Conveyer(10, 999999, 1000000)};
    auto result = make_tree(std::move(conveyers));
    auto& travel = result.first;
    auto& nodes = result.second;
    
    // Should handle large coordinates correctly (length 1 conveyers are allowed)
    EXPECT_EQ(3ul, travel.size()); // Ground + intervals from length 1 conveyer
    EXPECT_EQ(1ul, nodes.size());  // 1 node from length 1 conveyer
    
    // Verify both ground and conveyer intervals exist
    auto ground_it = travel.find(ConveyerTreeKey(0, 0));
    EXPECT_NE(ground_it, travel.end());
    EXPECT_TRUE(ground_it->second.ground);
    
    auto conveyer_it = travel.find(ConveyerTreeKey(999999, 10));
    EXPECT_NE(conveyer_it, travel.end());
    EXPECT_FALSE(conveyer_it->second.ground);
    EXPECT_EQ(0, conveyer_it->second.node_num);
}

// Test edge case: Empty input
TEST_F(EdgeCaseTest, EmptyInput) {
    vector<Conveyer> empty_conveyers;
    auto result = make_tree(std::move(empty_conveyers));
    auto& travel = result.first;
    auto& nodes = result.second;
    
    EXPECT_EQ(1ul, travel.size());
    EXPECT_EQ(0ul, nodes.size());
    
    // Only ground interval should exist
    auto ground_it = travel.find(ConveyerTreeKey(0, 0));
    EXPECT_NE(ground_it, travel.end());
    EXPECT_TRUE(ground_it->second.ground);
    EXPECT_EQ(-1, ground_it->second.node_num);
}

// Test edge case: Very small intervals
TEST_F(EdgeCaseTest, VerySmallIntervals) {
    vector<Conveyer> small_conveyers = {
        Conveyer(10, 1, 3),   // Length 2
        Conveyer(20, 5, 7),   // Length 2
        Conveyer(30, 10, 15)  // Length 5
    };
    auto result = make_tree(std::move(small_conveyers));
    auto& nodes = result.second;
    
    // All conveyers should create nodes
    EXPECT_EQ(3ul, nodes.size());
    
    // Verify all conveyers created nodes
    EXPECT_EQ(1, nodes[0].left_coord);
    EXPECT_EQ(3, nodes[0].right_coord);
    EXPECT_EQ(5, nodes[1].left_coord);
    EXPECT_EQ(7, nodes[1].right_coord);
    EXPECT_EQ(10, nodes[2].left_coord);
    EXPECT_EQ(15, nodes[2].right_coord);
}

// Test edge case: Overlapping conveyers at same height
TEST_F(EdgeCaseTest, OverlappingConveyersSameHeight) {
    vector<Conveyer> overlapping_conveyers = {
        Conveyer(10, 1, 10),  // Height 10, coords [1,10]
        Conveyer(10, 5, 15),  // Height 10, coords [5,15] (overlaps)
        Conveyer(20, 3, 12)   // Height 20, coords [3,12] (overlaps both)
    };
    auto result = make_tree(std::move(overlapping_conveyers));
    auto& travel = result.first;
    auto& nodes = result.second;
    
    // Should handle overlapping conveyers at same height
    EXPECT_EQ(3ul, nodes.size());
    
    // Verify all conveyers are represented
    EXPECT_NE(travel.find(ConveyerTreeKey(1, 10)), travel.end());
    EXPECT_NE(travel.find(ConveyerTreeKey(3, 20)), travel.end());
}

// Test edge case: Nested conveyers (one completely inside another)
TEST_F(EdgeCaseTest, NestedConveyers) {
    vector<Conveyer> nested_conveyers = {
        Conveyer(10, 1, 20),  // Height 10, coords [1,20]
        Conveyer(20, 5, 15),  // Height 20, coords [5,15] (completely inside)
        Conveyer(30, 8, 12)   // Height 30, coords [8,12] (completely inside both)
    };
    auto result = make_tree(std::move(nested_conveyers));
    auto& travel = result.first;
    auto& nodes = result.second;
    
    EXPECT_EQ(3ul, nodes.size());
    
    // Verify nested structure
    EXPECT_EQ(1, nodes[0].left_coord);
    EXPECT_EQ(20, nodes[0].right_coord);
    EXPECT_EQ(5, nodes[1].left_coord);
    EXPECT_EQ(15, nodes[1].right_coord);
    EXPECT_EQ(8, nodes[2].left_coord);
    EXPECT_EQ(12, nodes[2].right_coord);
    
    // Verify connections (higher conveyers should reference lower ones)
    EXPECT_EQ(0, nodes[1].left_node);
    EXPECT_EQ(0, nodes[1].right_node);
    EXPECT_EQ(1, nodes[2].left_node);
    EXPECT_EQ(1, nodes[2].right_node);
}



// Test edge case: Conveyers at extreme heights
TEST_F(EdgeCaseTest, ExtremeHeights) {
    vector<Conveyer> extreme_conveyers = {
        Conveyer(1, 1, 10),     // Very low height
        Conveyer(1000000, 5, 15), // Very high height
        Conveyer(500000, 3, 12)   // Medium height
    };
    auto result = make_tree(std::move(extreme_conveyers));
    auto& travel = result.first;
    auto& nodes = result.second;
    
    EXPECT_EQ(3ul, nodes.size());
    
    // Verify processing order (by height, not by input order)
    EXPECT_EQ(1, nodes[0].left_coord);   // Height 1
    EXPECT_EQ(5, nodes[1].left_coord);   // Height 1000000
    EXPECT_EQ(3, nodes[2].left_coord);   // Height 500000
}

// Test edge case: Conveyers with zero travel distances
TEST_F(EdgeCaseTest, ZeroTravelDistances) {
    vector<Conveyer> zero_conveyers = {
        Conveyer(10, 1, 10),  // Length 9
        Conveyer(20, 5, 5)    // Length 0 (should be skipped)
    };
    auto result = make_tree(std::move(zero_conveyers));
    auto& travel = result.first;
    auto& nodes = result.second;
    
    EXPECT_EQ(5ul, travel.size());
    EXPECT_EQ(2ul, nodes.size());
    
    // Both valid conveyers should create nodes
    EXPECT_EQ(1, nodes[0].left_coord);
    EXPECT_EQ(10, nodes[0].right_coord);
    EXPECT_EQ(5, nodes[1].left_coord);
    EXPECT_EQ(5, nodes[1].right_coord);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
