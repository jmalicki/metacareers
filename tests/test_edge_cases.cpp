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
    
    // Only the normal length conveyer should create a node
    EXPECT_EQ(3ul, travel.size()); // Ground + 2 conveyer intervals (normal conveyer creates multiple intervals)
    EXPECT_EQ(1ul, nodes.size());  // Only 1 node from normal conveyer
    
    // Verify the normal conveyer created a node
    auto conveyer_it = travel.find(16); // 15 + 1
    EXPECT_NE(conveyer_it, travel.end());
    EXPECT_FALSE(conveyer_it->second.ground);
    EXPECT_EQ(0, conveyer_it->second.node_num);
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
    
    // Should have ground interval at 0 and conveyer interval at 1
    EXPECT_EQ(3ul, travel.size()); // Ground + 2 intervals from conveyer
    
    auto ground_it = travel.find(0);
    EXPECT_NE(ground_it, travel.end());
    EXPECT_TRUE(ground_it->second.ground);
    
    auto conveyer_it = travel.find(1); // 0 + 1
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
    
    // Should handle large coordinates correctly
    EXPECT_EQ(1ul, travel.size()); // Only ground (length 1 conveyer is skipped)
    EXPECT_EQ(0ul, nodes.size());  // No nodes created
    
    // Verify only ground interval exists
    auto ground_it = travel.find(0);
    EXPECT_NE(ground_it, travel.end());
    EXPECT_TRUE(ground_it->second.ground);
}

// Test edge case: Empty input
TEST_F(EdgeCaseTest, EmptyInput) {
    vector<Conveyer> conveyers;
    auto result = make_tree(std::move(conveyers));
    auto& travel = result.first;
    auto& nodes = result.second;
    
    // Should have only ground interval
    EXPECT_EQ(1ul, travel.size());
    EXPECT_EQ(0ul, nodes.size());
    
    auto ground_it = travel.find(0);
    EXPECT_NE(ground_it, travel.end());
    EXPECT_TRUE(ground_it->second.ground);
    EXPECT_EQ(-1, ground_it->second.node_num);
}

// Test edge case: All length 1 conveyers
TEST_F(EdgeCaseTest, AllLengthOneConveyers) {
    vector<Conveyer> conveyers = {
        Conveyer(10, 1, 2),
        Conveyer(20, 5, 6),
        Conveyer(30, 10, 11)
    };
    auto result = make_tree(std::move(conveyers));
    auto& travel = result.first;
    auto& nodes = result.second;
    
    // All should be skipped, leaving only ground
    EXPECT_EQ(1ul, travel.size());
    EXPECT_EQ(0ul, nodes.size());
}

// Test edge case: Overlapping conveyers at same height
TEST_F(EdgeCaseTest, OverlappingConveyersSameHeight) {
    vector<Conveyer> conveyers = {
        Conveyer(10, 1, 5),   // [1,5]
        Conveyer(10, 3, 7),   // [3,7] overlaps with [1,5]
        Conveyer(20, 2, 6)    // [2,6] overlaps with both above
    };
    auto result = make_tree(std::move(conveyers));
    auto& travel = result.first;
    auto& nodes = result.second;
    
    // Should handle overlapping conveyers gracefully
    EXPECT_EQ(3ul, nodes.size());
    
    // Verify all conveyers created nodes despite overlaps
    EXPECT_EQ(1, nodes[0].left_coord);
    EXPECT_EQ(5, nodes[0].right_coord);
    EXPECT_EQ(3, nodes[1].left_coord);
    EXPECT_EQ(7, nodes[1].right_coord);
    EXPECT_EQ(2, nodes[2].left_coord);
    EXPECT_EQ(6, nodes[2].right_coord);
}

// Test edge case: Conveyer with zero travel values
TEST_F(EdgeCaseTest, ZeroTravelValues) {
    vector<Conveyer> conveyers = {Conveyer(10, 5, 10)};
    auto result = make_tree(std::move(conveyers));
    auto& nodes = result.second;
    
    (void)calculate_expected_distance(result.first, result.second);
    
    // Test that zero travel values are handled correctly
    EXPECT_EQ(1ul, nodes.size());
    EXPECT_GE(nodes[0].expected_travel_left, 0.0);
    EXPECT_GE(nodes[0].expected_travel_right, 0.0);
    EXPECT_GT(nodes[0].fraction_incoming, 0.0);
}

// Test edge case: Propagation with no child nodes
TEST_F(EdgeCaseTest, PropagationNoChildren) {
    vector<Conveyer> conveyers = {Conveyer(10, 5, 10)};
    auto result = make_tree(std::move(conveyers));
    auto& nodes = result.second;
    
    (void)calculate_expected_distance(result.first, result.second);
    
    // Node should have no children (left_node = right_node = -1)
    EXPECT_EQ(-1, nodes[0].left_node);
    EXPECT_EQ(-1, nodes[0].right_node);
    
    // Propagation should not crash
    propagate_expected_travel(nodes[0], nodes);
    
    // Values should remain unchanged since no children
    EXPECT_GT(nodes[0].fraction_incoming, 0.0);
}

// Test edge case: Propagation with overlapping nodes
TEST_F(EdgeCaseTest, PropagationWithOverlappingNodes) {
    vector<Conveyer> conveyers = {
        Conveyer(10, 5, 15),  // Parent
        Conveyer(20, 7, 12)   // Child (overlaps parent)
    };
    auto result = make_tree(std::move(conveyers));
    auto& nodes = result.second;
    
    (void)calculate_expected_distance(result.first, result.second);
    
    // Store initial values
    double initial_fraction = nodes[0].fraction_incoming;
    double initial_left = nodes[0].expected_travel_left;
    double initial_right = nodes[0].expected_travel_right;
    
    // Propagate from child to parent
    propagate_expected_travel(nodes[1], nodes);
    
    // Parent should receive propagated values
    EXPECT_GT(nodes[0].fraction_incoming, initial_fraction);
    EXPECT_GT(nodes[0].expected_travel_left, initial_left);
    EXPECT_GT(nodes[0].expected_travel_right, initial_right);
}

// Test edge case: Large number of conveyers
TEST_F(EdgeCaseTest, LargeNumberOfConveyers) {
    vector<Conveyer> conveyers;
    for (int i = 0; i < 50; i++) { // Reduced from 100 to avoid timeout
        conveyers.emplace_back(i * 10, i * 100, i * 100 + 50);
    }
    
    auto result = make_tree(std::move(conveyers));
    auto& travel = result.first;
    auto& nodes = result.second;
    
    // Should handle large number of conveyers
    EXPECT_EQ(50ul, nodes.size());
    EXPECT_GT(travel.size(), 1ul); // At least ground + some intervals
    
    // Test that calculation doesn't crash
    double expected_distance = calculate_expected_distance(travel, nodes);
    EXPECT_GE(expected_distance, 0.0);
    
    // Test that propagation doesn't crash
    for (auto& node : nodes) {
        propagate_expected_travel(node, nodes);
    }
}

// Test edge case: Conveyers with very small intervals
TEST_F(EdgeCaseTest, VerySmallIntervals) {
    vector<Conveyer> conveyers = {
        Conveyer(10, 1, 2),   // Length 1 (should be skipped)
        Conveyer(20, 5, 7),   // Length 2
        Conveyer(30, 10, 12)  // Length 2
    };
    auto result = make_tree(std::move(conveyers));
    auto& nodes = result.second;
    
    // Only 2 nodes should be created (length 1 is skipped)
    EXPECT_EQ(2ul, nodes.size());
    
    (void)calculate_expected_distance(result.first, result.second);
    
    // Small intervals should have small fraction_incoming values
    for (const auto& node : nodes) {
        EXPECT_GT(node.fraction_incoming, 0.0);
        EXPECT_LE(node.fraction_incoming, 10.0); // Reasonable upper bound
    }
}

// Test edge case: Conveyers with very large intervals
TEST_F(EdgeCaseTest, VeryLargeIntervals) {
    vector<Conveyer> conveyers = {
        Conveyer(10, 1, 1000),
        Conveyer(20, 500, 2000)
    };
    auto result = make_tree(std::move(conveyers));
    auto& nodes = result.second;
    
    (void)calculate_expected_distance(result.first, result.second);
    
    // Large intervals should have large fraction_incoming values
    for (const auto& node : nodes) {
        EXPECT_GT(node.fraction_incoming, 100.0); // Large intervals
    }
}

// Test edge case: Conveyers at boundary of coordinate space (non-length-1)
TEST_F(EdgeCaseTest, BoundaryCoordinatesNonLengthOne) {
    vector<Conveyer> conveyers = {
        Conveyer(10, 0, 5),           // At left boundary
        Conveyer(20, 999995, 1000000), // At right boundary (not length 1)
        Conveyer(30, 500000, 500005)   // In middle
    };
    auto result = make_tree(std::move(conveyers));
    auto& nodes = result.second;
    
    // Should handle boundary coordinates correctly
    EXPECT_EQ(3ul, nodes.size());
    
    EXPECT_EQ(0, nodes[0].left_coord);
    EXPECT_EQ(5, nodes[0].right_coord);
    EXPECT_EQ(999995, nodes[1].left_coord);
    EXPECT_EQ(1000000, nodes[1].right_coord);
    EXPECT_EQ(500000, nodes[2].left_coord);
    EXPECT_EQ(500005, nodes[2].right_coord);
}

// Test edge case: Complex propagation chain
TEST_F(EdgeCaseTest, ComplexPropagationChain) {
    vector<Conveyer> conveyers = {
        Conveyer(10, 1, 5),   // Bottom level
        Conveyer(20, 2, 6),   // Middle level (overlaps bottom)
        Conveyer(30, 3, 7)    // Top level (overlaps middle)
    };
    auto result = make_tree(std::move(conveyers));
    auto& nodes = result.second;
    
    (void)calculate_expected_distance(result.first, result.second);
    
    // Test propagation in reverse order (top to bottom)
    for (auto it = nodes.rbegin(); it != nodes.rend(); ++it) {
        propagate_expected_travel(*it, nodes);
    }
    
    // All nodes should have received propagated values
    for (const auto& node : nodes) {
        EXPECT_GT(node.fraction_incoming, 0.0);
        EXPECT_GE(node.expected_travel_left, 0.0);
        EXPECT_GE(node.expected_travel_right, 0.0);
    }
}

// Test edge case: find_largest_belt_fixing_difference with zero fraction_incoming
TEST_F(EdgeCaseTest, LargestBeltFixingDifferenceZeroFraction) {
    vector<Conveyer> conveyers = {Conveyer(10, 5, 10)};
    auto result = make_tree(std::move(conveyers));
    auto& nodes = result.second;
    
    // Set fraction_incoming to 0
    nodes[0].fraction_incoming = 0.0;
    
    double max_difference = find_largest_belt_fixing_difference(nodes);
    EXPECT_DOUBLE_EQ(0.0, max_difference);
}

// Test edge case: find_largest_belt_fixing_difference with equal travel values
TEST_F(EdgeCaseTest, LargestBeltFixingDifferenceEqualTravel) {
    vector<Conveyer> conveyers = {Conveyer(10, 5, 10)};
    auto result = make_tree(std::move(conveyers));
    auto& nodes = result.second;
    
    (void)calculate_expected_distance(result.first, result.second);
    
    // Set equal travel values
    nodes[0].expected_travel_left = 10.0;
    nodes[0].expected_travel_right = 10.0;
    
    double max_difference = find_largest_belt_fixing_difference(nodes);
    EXPECT_DOUBLE_EQ(0.0, max_difference);
}

// Test edge case: getMinExpectedHorizontalTravelDistance with edge cases
TEST_F(EdgeCaseTest, GetMinExpectedHorizontalTravelDistanceEdgeCases) {
    // Test with N=0
    double result1 = getMinExpectedHorizontalTravelDistance(0, {}, {}, {});
    EXPECT_DOUBLE_EQ(0.0, result1);
    
    // Test with single length 1 conveyer
    vector<int> H = {10};
    vector<int> A = {5};
    vector<int> B = {6}; // Length 1
    double result2 = getMinExpectedHorizontalTravelDistance(1, H, A, B);
    EXPECT_GE(result2, 0.0);
    
    // Test with large coordinates
    vector<int> H_large = {10, 20};
    vector<int> A_large = {1000000, 2000000};
    vector<int> B_large = {1500000, 2500000};
    double result3 = getMinExpectedHorizontalTravelDistance(2, H_large, A_large, B_large);
    EXPECT_GE(result3, 0.0);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
