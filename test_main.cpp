#include <gtest/gtest.h>
#include "conveyer.h"

using namespace std;

// Test fixture for basic functionality tests
class ConveyerFunctionalityTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Setup code if needed
    }
};

// Test make_conveyers function
TEST_F(ConveyerFunctionalityTest, MakeConveyers) {
    vector<int> H = {10, 20};
    vector<int> A = {1, 5};
    vector<int> B = {3, 8};
    
    vector<Conveyer> conveyers = make_conveyers(2, std::move(H), std::move(A), std::move(B));
    
    EXPECT_EQ(conveyers.size(), 2);
    EXPECT_EQ(conveyers[0].height, 10);
    EXPECT_EQ(conveyers[0].A, 1);
    EXPECT_EQ(conveyers[0].B, 3);
    EXPECT_EQ(conveyers[1].height, 20);
    EXPECT_EQ(conveyers[1].A, 5);
    EXPECT_EQ(conveyers[1].B, 8);
}

// Test Conveyer struct
TEST_F(ConveyerFunctionalityTest, ConveyerStruct) {
    Conveyer c(10, 5, 15);
    EXPECT_EQ(c.height, 10);
    EXPECT_EQ(c.A, 5);
    EXPECT_EQ(c.B, 15);
}

// Test ConveyerTravel struct
TEST_F(ConveyerFunctionalityTest, ConveyerTravelStruct) {
    ConveyerTravel ct(1.5, 2.5, 3, true);
    EXPECT_DOUBLE_EQ(ct.left, 1.5);
    EXPECT_DOUBLE_EQ(ct.right, 2.5);
    EXPECT_EQ(ct.node_num, 3);
    EXPECT_TRUE(ct.ground);
}

// Test Node struct
TEST_F(ConveyerFunctionalityTest, NodeStruct) {
    Node n(1.0, 2.0, 10, 20, 1, 2, 0.5, 1.5, 0.1);
    EXPECT_DOUBLE_EQ(n.expected_value_left_drop, 1.0);
    EXPECT_DOUBLE_EQ(n.expected_value_right_drop, 2.0);
    EXPECT_EQ(n.left_coord, 10);
    EXPECT_EQ(n.right_coord, 20);
    EXPECT_EQ(n.left_node, 1);
    EXPECT_EQ(n.right_node, 2);
    EXPECT_DOUBLE_EQ(n.expected_travel_left, 0.5);
    EXPECT_DOUBLE_EQ(n.expected_travel_right, 1.5);
    EXPECT_DOUBLE_EQ(n.fraction_incoming_scaled, 0.1);
}

// Test ConveyerTreeKey struct
TEST_F(ConveyerFunctionalityTest, ConveyerTreeKeyStruct) {
    ConveyerTreeKey key1(5, 10);
    ConveyerTreeKey key2(5, 10);
    ConveyerTreeKey key3(6, 10);
    
    EXPECT_TRUE(key1 == key2);
    EXPECT_FALSE(key1 == key3);
    EXPECT_TRUE(key1 < key3);
}

// Test get_left_travel function
TEST_F(ConveyerFunctionalityTest, GetLeftTravelGround) {
    ConveyerTree travel = {
        {ConveyerTreeKey(0, 0), ConveyerTravel(0.0, 0.0, -1, true)},
        {ConveyerTreeKey(10, 5), ConveyerTravel(1.0, 2.0, 0, false)}
    };
    vector<Node> nodes = {Node(1.0, 2.0, 10, 15, -1, -1, 0, 0, 0)};
    
    Conveyer c(5, 5, 8);
    double result = get_left_travel(c, travel, nodes);
    EXPECT_DOUBLE_EQ(result, 0.0); // Should be 0 for ground
}

TEST_F(ConveyerFunctionalityTest, GetLeftTravelNonGround) {
    ConveyerTree travel = {
        {ConveyerTreeKey(0, 0), ConveyerTravel(0.0, 0.0, -1, true)},
        {ConveyerTreeKey(5, 5), ConveyerTravel(1.0, 2.0, 0, false)},
        {ConveyerTreeKey(10, 7), ConveyerTravel(3.0, 4.0, 1, false)}
    };
    vector<Node> nodes = {
        Node(1.0, 2.0, 5, 10, -1, -1, 0, 0, 0),
        Node(3.0, 4.0, 10, 15, -1, -1, 0, 0, 0)
    };
    
    Conveyer c(7, 7, 9);
    double result = get_left_travel(c, travel, nodes);
    // Expected: (1.0 + (7-5) + 2.0 + (10-7)) / 2 = (1.0 + 2 + 2.0 + 3) / 2 = 4.0
    EXPECT_DOUBLE_EQ(result, 4.0);
}

// Test get_right_travel function
TEST_F(ConveyerFunctionalityTest, GetRightTravelGround) {
    ConveyerTree travel = {
        {ConveyerTreeKey(0, 0), ConveyerTravel(0.0, 0.0, -1, true)},
        {ConveyerTreeKey(10, 5), ConveyerTravel(1.0, 2.0, 0, false)}
    };
    vector<Node> nodes = {Node(1.0, 2.0, 10, 15, -1, -1, 0, 0, 0)};
    
    Conveyer c(5, 5, 8);
    double result = get_right_travel(c, travel, nodes);
    EXPECT_DOUBLE_EQ(result, 0.0); // Should be 0 for ground
}

TEST_F(ConveyerFunctionalityTest, GetRightTravelNonGround) {
    ConveyerTree travel = {
        {ConveyerTreeKey(0, 0), ConveyerTravel(0.0, 0.0, -1, true)},
        {ConveyerTreeKey(5, 5), ConveyerTravel(1.0, 2.0, 0, false)},
        {ConveyerTreeKey(10, 7), ConveyerTravel(3.0, 4.0, 1, false)}
    };
    vector<Node> nodes = {
        Node(1.0, 2.0, 5, 10, -1, -1, 0, 0, 0),
        Node(3.0, 4.0, 10, 15, -1, -1, 0, 0, 0)
    };
    
    Conveyer c(7, 7, 9);
    double result = get_right_travel(c, travel, nodes);
    // Expected: (1.0 + (9-5) + 2.0 + (10-9)) / 2 = (1.0 + 4 + 2.0 + 1) / 2 = 4.0
    EXPECT_DOUBLE_EQ(result, 4.0);
}

// Test make_tree function
TEST_F(ConveyerFunctionalityTest, MakeTreeEmpty) {
    vector<Conveyer> conveyers;
    auto [travel, nodes] = make_tree(std::move(conveyers));
    
    EXPECT_EQ(travel.size(), 1ul); // Should have ground interval
    EXPECT_TRUE(travel.begin()->second.ground);
    EXPECT_EQ(nodes.size(), 0ul);
}

TEST_F(ConveyerFunctionalityTest, MakeTreeSingleConveyer) {
    vector<Conveyer> conveyers = {Conveyer(10, 5, 15)};
    auto [travel, nodes] = make_tree(std::move(conveyers));
    
    EXPECT_GE(travel.size(), 2ul); // At least ground + conveyer interval
    EXPECT_EQ(nodes.size(), 1ul);
    
    // Check that the ground interval is still there
    auto ground_it = travel.find(ConveyerTreeKey(0, 0));
    EXPECT_NE(ground_it, travel.end());
    EXPECT_TRUE(ground_it->second.ground);
}

// Test calculate_expected_distance function
TEST_F(ConveyerFunctionalityTest, CalculateExpectedDistanceEmpty) {
    ConveyerTree travel = {
        {ConveyerTreeKey(0, 0), ConveyerTravel(0.0, 0.0, -1, true)}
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
    EXPECT_GE(result, 0.0);
}

TEST_F(ConveyerFunctionalityTest, GetMinExpectedHorizontalTravelDistanceMultiple) {
    vector<int> H = {10, 20};
    vector<int> A = {1, 5};
    vector<int> B = {3, 8};
    
    double result = getMinExpectedHorizontalTravelDistance(2, H, A, B);
    EXPECT_GE(result, 0.0);
}

// Test propagation function
TEST_F(ConveyerFunctionalityTest, PropagateExpectedTravel) {
    vector<Node> nodes = {
        Node(1.0, 2.0, 10, 20, -1, 1, 0.5, 1.5, 1.0),  // Parent
        Node(3.0, 4.0, 15, 25, 0, -1, 2.0, 3.0, 0.5)   // Child
    };
    
    // Store initial values
    double initial_fraction = nodes[0].fraction_incoming_scaled;
    double initial_left = nodes[0].expected_travel_left;
    double initial_right = nodes[0].expected_travel_right;
    
    // Propagate from child to parent
    propagate_expected_travel(nodes[1], nodes);
    
    // Parent should receive propagated values
    EXPECT_GT(nodes[0].fraction_incoming_scaled, initial_fraction);
    EXPECT_GT(nodes[0].expected_travel_left, initial_left);
    EXPECT_GT(nodes[0].expected_travel_right, initial_right);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
