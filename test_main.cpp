#include <gtest/gtest.h>
#include <vector>
#include <map>
#include <algorithm>
#include <cmath>

// Include the header and implementation
#include "conveyer.h"

// Test fixture for Conveyer struct
class ConveyerTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Setup code if needed
    }
};

// Test fixture for ConveyerTravel struct
class ConveyerTravelTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Setup code if needed
    }
};

// Test fixture for Node struct
class NodeTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Setup code if needed
    }
};

// Test fixture for main functionality
class ConveyerFunctionalityTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Setup code if needed
    }
};

// Test Conveyer struct construction and properties
TEST_F(ConveyerTest, Constructor) {
    Conveyer c(10, 5, 15);
    EXPECT_EQ(c.height, 10);
    EXPECT_EQ(c.A, 5);
    EXPECT_EQ(c.B, 15);
}

TEST_F(ConveyerTest, MultipleConveyers) {
    Conveyer c1(5, 1, 10);
    Conveyer c2(15, 20, 30);
    
    EXPECT_EQ(c1.height, 5);
    EXPECT_EQ(c1.A, 1);
    EXPECT_EQ(c1.B, 10);
    
    EXPECT_EQ(c2.height, 15);
    EXPECT_EQ(c2.A, 20);
    EXPECT_EQ(c2.B, 30);
}

// Test ConveyerTravel struct
TEST_F(ConveyerTravelTest, Constructor) {
    ConveyerTravel ct(1.5, 2.5, 3, true);
    EXPECT_DOUBLE_EQ(ct.left, 1.5);
    EXPECT_DOUBLE_EQ(ct.right, 2.5);
    EXPECT_EQ(ct.node_num, 3);
    EXPECT_TRUE(ct.ground);
}

TEST_F(ConveyerTravelTest, NonGroundTravel) {
    ConveyerTravel ct(0.0, 1.0, 0, false);
    EXPECT_DOUBLE_EQ(ct.left, 0.0);
    EXPECT_DOUBLE_EQ(ct.right, 1.0);
    EXPECT_EQ(ct.node_num, 0);
    EXPECT_FALSE(ct.ground);
}

// Test Node struct
TEST_F(NodeTest, Constructor) {
    Node n(1.0, 2.0, 10, 20, 1, 2, 0.5, 1.5, 0.1);
    EXPECT_DOUBLE_EQ(n.expected_value_left_drop, 1.0);
    EXPECT_DOUBLE_EQ(n.expected_value_right_drop, 2.0);
    EXPECT_EQ(n.left_coord, 10);
    EXPECT_EQ(n.right_coord, 20);
    EXPECT_EQ(n.left_node, 1);
    EXPECT_EQ(n.right_node, 2);
    EXPECT_DOUBLE_EQ(n.expected_travel_left, 0.5);
    EXPECT_DOUBLE_EQ(n.expected_travel_right, 1.5);
    EXPECT_DOUBLE_EQ(n.fraction_incoming, 0.1);
}

// Test make_conveyers function
TEST_F(ConveyerFunctionalityTest, MakeConveyers) {
    vector<int> H = {10, 20, 30};
    vector<int> A = {1, 5, 10};
    vector<int> B = {3, 8, 15};
    
    vector<Conveyer> conveyers = make_conveyers(3, std::move(H), std::move(A), std::move(B));
    
    EXPECT_EQ(conveyers.size(), 3);
    EXPECT_EQ(conveyers[0].height, 10);
    EXPECT_EQ(conveyers[0].A, 1);
    EXPECT_EQ(conveyers[0].B, 3);
    
    EXPECT_EQ(conveyers[1].height, 20);
    EXPECT_EQ(conveyers[1].A, 5);
    EXPECT_EQ(conveyers[1].B, 8);
    
    EXPECT_EQ(conveyers[2].height, 30);
    EXPECT_EQ(conveyers[2].A, 10);
    EXPECT_EQ(conveyers[2].B, 15);
}

// Test get_left_travel function
TEST_F(ConveyerFunctionalityTest, GetLeftTravelGround) {
    map<int, ConveyerTravel> travel = {
        {0, ConveyerTravel(0.0, 0.0, -1, true)},
        {10, ConveyerTravel(1.0, 2.0, 0, false)}
    };
    
    Conveyer c(5, 5, 8);
    double result = get_left_travel(c, travel);
    EXPECT_DOUBLE_EQ(result, 0.0); // Should be 0 for ground
}

TEST_F(ConveyerFunctionalityTest, GetLeftTravelNonGround) {
    map<int, ConveyerTravel> travel = {
        {0, ConveyerTravel(0.0, 0.0, -1, true)},
        {5, ConveyerTravel(1.0, 2.0, 0, false)},
        {10, ConveyerTravel(3.0, 4.0, 1, false)}
    };
    
    Conveyer c(7, 7, 9);
    double result = get_left_travel(c, travel);
    // Expected: (1.0 + (7-5) + 2.0 + (10-7)) / 2 = (1.0 + 2 + 2.0 + 3) / 2 = 4.0
    EXPECT_DOUBLE_EQ(result, 4.0);
}

// Test get_right_travel function
TEST_F(ConveyerFunctionalityTest, GetRightTravelGround) {
    map<int, ConveyerTravel> travel = {
        {0, ConveyerTravel(0.0, 0.0, -1, true)},
        {10, ConveyerTravel(1.0, 2.0, 0, false)}
    };
    
    Conveyer c(5, 5, 8);
    double result = get_right_travel(c, travel);
    EXPECT_DOUBLE_EQ(result, 0.0); // Should be 0 for ground
}

TEST_F(ConveyerFunctionalityTest, GetRightTravelNonGround) {
    map<int, ConveyerTravel> travel = {
        {0, ConveyerTravel(0.0, 0.0, -1, true)},
        {5, ConveyerTravel(1.0, 2.0, 0, false)},
        {10, ConveyerTravel(3.0, 4.0, 1, false)}
    };
    
    Conveyer c(7, 7, 9);
    double result = get_right_travel(c, travel);
    // Expected: (1.0 + (9-5) + 2.0 + (10-9)) / 2 = (1.0 + 4 + 2.0 + 1) / 2 = 4.0
    EXPECT_DOUBLE_EQ(result, 4.0);
}

// Test make_tree function
TEST_F(ConveyerFunctionalityTest, MakeTreeEmpty) {
    vector<Conveyer> conveyers;
    auto [travel, nodes] = make_tree(std::move(conveyers));
    
    EXPECT_EQ(travel.size(), 1); // Should have ground interval
    EXPECT_TRUE(travel.begin()->second.ground);
    EXPECT_EQ(nodes.size(), 0);
}

TEST_F(ConveyerFunctionalityTest, MakeTreeSingleConveyer) {
    vector<Conveyer> conveyers = {Conveyer(10, 5, 15)};
    auto [travel, nodes] = make_tree(std::move(conveyers));
    
    EXPECT_GE(travel.size(), 2); // At least ground + conveyer interval
    EXPECT_EQ(nodes.size(), 1);
    
    // Check that the ground interval is still there
    auto ground_it = travel.find(0);
    EXPECT_NE(ground_it, travel.end());
    EXPECT_TRUE(ground_it->second.ground);
}

// Test calculate_expected_distance function
TEST_F(ConveyerFunctionalityTest, CalculateExpectedDistanceEmpty) {
    map<int, ConveyerTravel> travel = {
        {0, ConveyerTravel(0.0, 0.0, -1, true)}
    };
    vector<Node> nodes;
    
    double result = calculate_expected_distance(travel, nodes);
    EXPECT_DOUBLE_EQ(result, 0.0);
}

// Test find_largest_belt_fixing_difference function
TEST_F(ConveyerFunctionalityTest, FindLargestBeltFixingDifferenceEmpty) {
    vector<Node> nodes;
    double result = find_largest_belt_fixing_difference(nodes);
    EXPECT_DOUBLE_EQ(result, 0.0);
}

TEST_F(ConveyerFunctionalityTest, FindLargestBeltFixingDifferenceSingleNode) {
    vector<Node> nodes = {
        Node(1.0, 2.0, 10, 20, -1, -1, 0.5, 1.5, 0.1)
    };
    double result = find_largest_belt_fixing_difference(nodes);
    // Expected: max difference between average (1.0) and min (0.5) = 0.5
    EXPECT_DOUBLE_EQ(result, 0.5);
}

// Test main function getMinExpectedHorizontalTravelDistance
TEST_F(ConveyerFunctionalityTest, GetMinExpectedHorizontalTravelDistanceEmpty) {
    double result = getMinExpectedHorizontalTravelDistance(0, {}, {}, {});
    EXPECT_DOUBLE_EQ(result, 0.0);
}

TEST_F(ConveyerFunctionalityTest, GetMinExpectedHorizontalTravelDistanceSingle) {
    vector<int> H = {10};
    vector<int> A = {5};
    vector<int> B = {15};
    
    double result = getMinExpectedHorizontalTravelDistance(1, H, A, B);
    // This should return a non-negative value
    EXPECT_GE(result, 0.0);
}

TEST_F(ConveyerFunctionalityTest, GetMinExpectedHorizontalTravelDistanceMultiple) {
    vector<int> H = {10, 20};
    vector<int> A = {100000, 400000};
    vector<int> B = {600000, 800000};
    
    double result = getMinExpectedHorizontalTravelDistance(2, H, A, B);
    // This should return a non-negative value
    EXPECT_GE(result, 0.0);
}

// Test edge cases
TEST_F(ConveyerFunctionalityTest, ConveyerLengthOne) {
    vector<int> H = {10};
    vector<int> A = {5};
    vector<int> B = {6}; // Length 1
    
    double result = getMinExpectedHorizontalTravelDistance(1, H, A, B);
    // Should handle length 1 conveyers gracefully
    EXPECT_GE(result, 0.0);
}

TEST_F(ConveyerFunctionalityTest, OverlappingConveyers) {
    vector<int> H = {10, 10}; // Same height
    vector<int> A = {5, 7};   // Overlapping
    vector<int> B = {15, 12}; // Overlapping
    
    double result = getMinExpectedHorizontalTravelDistance(2, H, A, B);
    // Should handle overlapping conveyers gracefully
    EXPECT_GE(result, 0.0);
}

// Test boundary conditions
TEST_F(ConveyerFunctionalityTest, BoundaryCoordinates) {
    vector<int> H = {10};
    vector<int> A = {0};   // Start at 0
    vector<int> B = {1000}; // Large end
    
    double result = getMinExpectedHorizontalTravelDistance(1, H, A, B);
    EXPECT_GE(result, 0.0);
}

// Test floating point precision
TEST_F(ConveyerFunctionalityTest, FloatingPointPrecision) {
    vector<int> H = {10};
    vector<int> A = {1};
    vector<int> B = {3};
    
    double result1 = getMinExpectedHorizontalTravelDistance(1, H, A, B);
    double result2 = getMinExpectedHorizontalTravelDistance(1, H, A, B);
    
    // Results should be consistent
    EXPECT_DOUBLE_EQ(result1, result2);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
