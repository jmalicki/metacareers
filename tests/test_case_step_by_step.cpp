#include <gtest/gtest.h>
#include "conveyer.h"

using namespace std;

// Test fixture for step by step tests
class StepByStepTest : public ::testing::Test {};

// Test make_tree function step by step
TEST_F(StepByStepTest, MakeTreeStepByStep) {
    vector<Conveyer> conveyers = {Conveyer(4, 0, 4), Conveyer(5, 7, 11), Conveyer(8, 2, 8), Conveyer(9, 9, 11)};
    auto result = make_tree(std::move(conveyers));
    auto& travel = result.first;
    auto& nodes = result.second;

    EXPECT_EQ(6ul, travel.size());
    EXPECT_EQ(4ul, nodes.size());

    // Test invariant: ground interval always exists at coordinate 0
    auto ground_it = travel.find(ConveyerTreeKey(0, 0));
    EXPECT_NE(ground_it, travel.end());
    EXPECT_TRUE(ground_it->second.ground);
    EXPECT_EQ(-1, ground_it->second.node_num);

    // Check other nodes

    auto a_it = travel.find(ConveyerTreeKey(0, 4));
    EXPECT_NE(a_it, travel.end());
    if (a_it == travel.end()) {
        GTEST_SKIP();
    } else {
        EXPECT_FALSE(a_it->second.ground);
        EXPECT_EQ(0, a_it->second.node_num);
        EXPECT_DOUBLE_EQ(0., a_it->second.left);
        EXPECT_DOUBLE_EQ(2., a_it->second.right);

        EXPECT_EQ(0, nodes[0].left_coord);
        EXPECT_EQ(4, nodes[0].right_coord);
    }

    auto b_it = travel.find(ConveyerTreeKey(8, 5));
    EXPECT_NE(b_it, travel.end());
    if (b_it == travel.end()) {
        GTEST_SKIP();
    } else {
        EXPECT_FALSE(b_it->second.ground);
        EXPECT_EQ(1, b_it->second.node_num);
        EXPECT_DOUBLE_EQ(1., b_it->second.left);
        EXPECT_DOUBLE_EQ(2., b_it->second.right);

        EXPECT_EQ(7, nodes[1].left_coord);
        EXPECT_EQ(11, nodes[1].right_coord);
    }

    auto c_it = travel.find(ConveyerTreeKey(2, 8));
    EXPECT_NE(c_it, travel.end());
    if (c_it == travel.end()) {
        GTEST_SKIP();
    } else {
        EXPECT_FALSE(c_it->second.ground);
        EXPECT_EQ(2, c_it->second.node_num);
        EXPECT_DOUBLE_EQ(2., c_it->second.left);
        EXPECT_DOUBLE_EQ(2., c_it->second.right);

        EXPECT_EQ(2, nodes[2].left_coord);
        EXPECT_EQ(8, nodes[2].right_coord);
    }

    auto d_it = travel.find(ConveyerTreeKey(9, 9));
    EXPECT_NE(d_it, travel.end());
    if (d_it == travel.end()) {
        GTEST_SKIP();
    } else {
        EXPECT_FALSE(d_it->second.ground);
        EXPECT_EQ(3, d_it->second.node_num);
        EXPECT_DOUBLE_EQ(2., d_it->second.left);
        EXPECT_DOUBLE_EQ(0., d_it->second.right);

        EXPECT_EQ(9, nodes[3].left_coord);
        EXPECT_EQ(11, nodes[3].right_coord);
    }

    auto e_it = travel.find(ConveyerTreeKey(11, 0));
    EXPECT_NE(e_it, travel.end());
    if (e_it == travel.end()) { // This is the ground interval at the end
        GTEST_SKIP();
    } else {
        EXPECT_TRUE(e_it->second.ground);
        EXPECT_EQ(-1, e_it->second.node_num);
        EXPECT_EQ(next(e_it), travel.end());
    }
}

// Test expected travel distance calculation
TEST_F(StepByStepTest, ExpectedTravelDistance) {
    vector<Conveyer> conveyers = {Conveyer(2, 5, 7), Conveyer(4, 0, 4), Conveyer(5, 7, 11), Conveyer(8, 2, 8), Conveyer(9, 9, 11)};
    auto result = make_tree(std::move(conveyers));
    auto& travel = result.first;
    auto& nodes = result.second;

    double expected_distance = calculate_expected_distance(travel, nodes);
    EXPECT_DOUBLE_EQ(40.0, expected_distance);
}

// Test node structure validation
TEST_F(StepByStepTest, NodeStructureValidation) {
    vector<Conveyer> conveyers = {Conveyer(4, 0, 4), Conveyer(5, 7, 11), Conveyer(8, 2, 8), Conveyer(9, 9, 11)};
    auto result = make_tree(std::move(conveyers));
    auto& nodes = result.second;

    (void)calculate_expected_distance(result.first, result.second);

    // Node 0 (a)
    EXPECT_EQ(-1, nodes[0].left_node);
    EXPECT_EQ(-1, nodes[0].right_node);
    EXPECT_DOUBLE_EQ(2.0, nodes[0].fraction_incoming_scaled);
    EXPECT_DOUBLE_EQ(2.0, nodes[0].expected_travel_left);
    EXPECT_DOUBLE_EQ(6.0, nodes[0].expected_travel_right);
    EXPECT_EQ(0, nodes[0].left_coord);
    EXPECT_EQ(4, nodes[0].right_coord);

    // Node 1 (b)
    EXPECT_EQ(-1, nodes[1].left_node);
    EXPECT_EQ(-1, nodes[1].right_node);
    EXPECT_DOUBLE_EQ(1.0, nodes[1].fraction_incoming_scaled);
    EXPECT_DOUBLE_EQ(1.5, nodes[1].expected_travel_left);
    EXPECT_DOUBLE_EQ(2.5, nodes[1].expected_travel_right);
    EXPECT_EQ(7, nodes[1].left_coord);
    EXPECT_EQ(11, nodes[1].right_coord);

    // Node 2 (c)
    EXPECT_EQ(0, nodes[2].left_node);
    EXPECT_EQ(1, nodes[2].right_node);
    EXPECT_DOUBLE_EQ(6.0, nodes[2].fraction_incoming_scaled);
    EXPECT_DOUBLE_EQ(30.0, nodes[2].expected_travel_left);
    EXPECT_DOUBLE_EQ(30.0, nodes[2].expected_travel_right);
    EXPECT_EQ(2, nodes[2].left_coord);
    EXPECT_EQ(8, nodes[2].right_coord);

    // Node 3 (d)
    EXPECT_EQ(1, nodes[3].left_node);
    EXPECT_EQ(-1, nodes[3].right_node);
    EXPECT_DOUBLE_EQ(2.0, nodes[3].fraction_incoming_scaled);
    EXPECT_DOUBLE_EQ(6.0, nodes[3].expected_travel_left);
    EXPECT_DOUBLE_EQ(2.0, nodes[3].expected_travel_right);
    EXPECT_EQ(9, nodes[3].left_coord);
    EXPECT_EQ(11, nodes[3].right_coord);
}

// Test pre-propagation expected travel values
TEST_F(StepByStepTest, PrePropagationExpectedTravel) {
    vector<Conveyer> conveyers = {Conveyer(4, 0, 4), Conveyer(5, 7, 11), Conveyer(8, 2, 8), Conveyer(9, 9, 11)};
    auto result = make_tree(std::move(conveyers));
    auto& nodes = result.second;

    (void)calculate_expected_distance(result.first, result.second);

    EXPECT_DOUBLE_EQ(2.0, nodes[3].expected_travel_right);
    EXPECT_DOUBLE_EQ(6.0, nodes[3].expected_travel_left);
    EXPECT_DOUBLE_EQ(30.0, nodes[2].expected_travel_right);
    EXPECT_DOUBLE_EQ(30.0, nodes[2].expected_travel_left);
    EXPECT_DOUBLE_EQ(2.5, nodes[1].expected_travel_right);
    EXPECT_DOUBLE_EQ(1.5, nodes[1].expected_travel_left);
    EXPECT_DOUBLE_EQ(6.0, nodes[0].expected_travel_right);
    EXPECT_DOUBLE_EQ(2.0, nodes[0].expected_travel_left);
}

// Test propagation step by step
TEST_F(StepByStepTest, PropagationStepByStep) {
    vector<Conveyer> conveyers = {Conveyer(4, 0, 4), Conveyer(5, 7, 11), Conveyer(8, 2, 8), Conveyer(9, 9, 11)};
    auto result = make_tree(std::move(conveyers));
    auto& nodes = result.second;

    (void)calculate_expected_distance(result.first, result.second);

    // After propagating node 3
    propagate_expected_travel(nodes[3], nodes);
    EXPECT_DOUBLE_EQ(2.0, nodes[3].fraction_incoming_scaled);
    EXPECT_DOUBLE_EQ(2.0, nodes[3].expected_travel_right);
    EXPECT_DOUBLE_EQ(6.0, nodes[3].expected_travel_left);
    EXPECT_DOUBLE_EQ(6.0, nodes[2].fraction_incoming_scaled);
    EXPECT_DOUBLE_EQ(30.0, nodes[2].expected_travel_right);
    EXPECT_DOUBLE_EQ(30.0, nodes[2].expected_travel_left);
    EXPECT_DOUBLE_EQ(2.0, nodes[1].fraction_incoming_scaled);
    EXPECT_DOUBLE_EQ(4.5, nodes[1].expected_travel_right);
    EXPECT_DOUBLE_EQ(3.5, nodes[1].expected_travel_left);
    EXPECT_DOUBLE_EQ(2.0, nodes[0].fraction_incoming_scaled);
    EXPECT_DOUBLE_EQ(6.0, nodes[0].expected_travel_right);
    EXPECT_DOUBLE_EQ(2.0, nodes[0].expected_travel_left);

    // After propagating node 2 through 0.  Only node 2 will change things.
    for (int i = 2; i >= 0; i--) {
        SCOPED_TRACE("node=" + std::to_string(i));

        propagate_expected_travel(nodes[i], nodes);

        EXPECT_DOUBLE_EQ(6.0, nodes[2].fraction_incoming_scaled);
        EXPECT_DOUBLE_EQ(30.0, nodes[2].expected_travel_right);
        EXPECT_DOUBLE_EQ(30.0, nodes[2].expected_travel_left);
        EXPECT_DOUBLE_EQ(5.0, nodes[1].fraction_incoming_scaled);
        EXPECT_DOUBLE_EQ(13.5, nodes[1].expected_travel_right);
        EXPECT_DOUBLE_EQ(6.5, nodes[1].expected_travel_left);
        EXPECT_DOUBLE_EQ(5.0, nodes[0].fraction_incoming_scaled);
        EXPECT_DOUBLE_EQ(12.0, nodes[0].expected_travel_right);
        EXPECT_DOUBLE_EQ(8.0, nodes[0].expected_travel_left);
    }
}


// Test largest belt fixing difference
TEST_F(StepByStepTest, LargestBeltFixingDifference) {
    vector<Conveyer> conveyers = {Conveyer(4, 0, 4), Conveyer(5, 7, 11), Conveyer(8, 2, 8), Conveyer(9, 9, 11)};
    auto result = make_tree(std::move(conveyers));
    auto& nodes = result.second;

    (void)calculate_expected_distance(result.first, result.second);
    double max_difference = find_largest_belt_fixing_difference(nodes);
    EXPECT_DOUBLE_EQ(3.5, max_difference);
}

///
// Second large test case, same overall structure but larger numbers.
//

// Test make_tree function step by step
TEST_F(StepByStepTest, MakeTreeStepByStep2) {
    vector<Conveyer> conveyers = {Conveyer(4, 0, 4000), Conveyer(5, 7000, 11000), Conveyer(8, 2000, 8000), Conveyer(9, 9000, 11000)};
    auto result = make_tree(std::move(conveyers));
    auto& travel = result.first;
    auto& nodes = result.second;

    EXPECT_EQ(6ul, travel.size());
    EXPECT_EQ(4ul, nodes.size());

    // Test invariant: ground interval always exists at coordinate 0
    auto ground_it = travel.find(ConveyerTreeKey(0, 0));
    EXPECT_NE(ground_it, travel.end());
    EXPECT_TRUE(ground_it->second.ground);
    EXPECT_EQ(-1, ground_it->second.node_num);

    // Check other nodes

    auto a_it = travel.find(ConveyerTreeKey(0, 4));
    EXPECT_NE(a_it, travel.end());
    if (a_it == travel.end()) {
        GTEST_SKIP();
    } else {
        EXPECT_FALSE(a_it->second.ground);
        EXPECT_EQ(0, a_it->second.node_num);
        EXPECT_DOUBLE_EQ(0., a_it->second.left);
        EXPECT_DOUBLE_EQ(2000., a_it->second.right);

        EXPECT_EQ(0, nodes[0].left_coord);
        EXPECT_EQ(4000, nodes[0].right_coord);
    }

    auto b_it = travel.find(ConveyerTreeKey(8000, 5));
    EXPECT_NE(b_it, travel.end());
    if (b_it == travel.end()) {
        GTEST_SKIP();
    } else {
        EXPECT_FALSE(b_it->second.ground);
        EXPECT_EQ(1, b_it->second.node_num);
        EXPECT_DOUBLE_EQ(1000., b_it->second.left);
        EXPECT_DOUBLE_EQ(2000., b_it->second.right);
        EXPECT_EQ(7000, nodes[1].left_coord);
        EXPECT_EQ(11000, nodes[1].right_coord);
    }

    auto c_it = travel.find(ConveyerTreeKey(2000, 8));
    EXPECT_NE(c_it, travel.end());
    if (c_it == travel.end()) {
        GTEST_SKIP();
    } else {
        EXPECT_FALSE(c_it->second.ground);
        EXPECT_EQ(2, c_it->second.node_num);
        EXPECT_DOUBLE_EQ(2000., c_it->second.left);
        EXPECT_DOUBLE_EQ(2000., c_it->second.right);

        EXPECT_EQ(2000, nodes[2].left_coord);
        EXPECT_EQ(8000, nodes[2].right_coord);
    }

    auto d_it = travel.find(ConveyerTreeKey(9000, 9));
    EXPECT_NE(d_it, travel.end());
    if (d_it == travel.end()) {
        GTEST_SKIP();
    } else {
        EXPECT_FALSE(d_it->second.ground);
        EXPECT_EQ(3, d_it->second.node_num);
        EXPECT_DOUBLE_EQ(2000., d_it->second.left);
        EXPECT_DOUBLE_EQ(0., d_it->second.right);

        EXPECT_EQ(9000, nodes[3].left_coord);
        EXPECT_EQ(11000, nodes[3].right_coord);
    }

    auto e_it = travel.find(ConveyerTreeKey(11000, 0));
    EXPECT_NE(e_it, travel.end());
    if (e_it == travel.end()) {
        GTEST_SKIP();
    } else {
        EXPECT_TRUE(e_it->second.ground);
        EXPECT_EQ(-1, e_it->second.node_num);
        EXPECT_EQ(next(e_it), travel.end());
    }
}

// Test expected travel distance calculation
TEST_F(StepByStepTest, ExpectedTravelDistance2) {
    vector<Conveyer> conveyers = {Conveyer(4, 0, 4000), Conveyer(5, 7000, 11000), Conveyer(8, 2000, 8000), Conveyer(9, 9000, 11000)};

    auto result = make_tree(std::move(conveyers));
    auto& travel = result.first;
    auto& nodes = result.second;

    double expected_distance = calculate_expected_distance(travel, nodes);
    EXPECT_DOUBLE_EQ(40e6, expected_distance);
}

// Test node structure validation
TEST_F(StepByStepTest, NodeStructureValidation2) {
    vector<Conveyer> conveyers = {Conveyer(4, 0, 4000), Conveyer(5, 7000, 11000), Conveyer(8, 2000, 8000), Conveyer(9, 9000, 11000)};

    auto result = make_tree(std::move(conveyers));
    auto& nodes = result.second;

    (void)calculate_expected_distance(result.first, result.second);

    // Node 0 (a)
    EXPECT_EQ(-1, nodes[0].left_node);
    EXPECT_EQ(-1, nodes[0].right_node);
    EXPECT_DOUBLE_EQ(2000.0, nodes[0].fraction_incoming_scaled);
    EXPECT_DOUBLE_EQ(2000.0 * 2000.0 * 0.5, nodes[0].expected_travel_left);
    EXPECT_DOUBLE_EQ(2000.0 * (2000.0 * 0.5 + 2000.0), nodes[0].expected_travel_right);
    EXPECT_EQ(0, nodes[0].left_coord);
    EXPECT_EQ(4000, nodes[0].right_coord);

    // Node 1 (b)
    EXPECT_EQ(-1, nodes[1].left_node);
    EXPECT_EQ(-1, nodes[1].right_node);
    EXPECT_DOUBLE_EQ(1000.0, nodes[1].fraction_incoming_scaled);
    EXPECT_DOUBLE_EQ(1.5e6, nodes[1].expected_travel_left);
    EXPECT_DOUBLE_EQ(2.5e6, nodes[1].expected_travel_right);
    EXPECT_EQ(7000, nodes[1].left_coord);
    EXPECT_EQ(11000, nodes[1].right_coord);

    // Node 2 (c)
    EXPECT_EQ(0, nodes[2].left_node);
    EXPECT_EQ(1, nodes[2].right_node);
    EXPECT_DOUBLE_EQ(6000.0, nodes[2].fraction_incoming_scaled);
    EXPECT_DOUBLE_EQ(6000.0 * (6000.0 * 0.5 + 2000.0), nodes[2].expected_travel_left);
    EXPECT_DOUBLE_EQ(6000.0 * (6000.0 * 0.5 + 2000.0), nodes[2].expected_travel_right);
    EXPECT_EQ(2000, nodes[2].left_coord);
    EXPECT_EQ(8000, nodes[2].right_coord);

    // Node 3 (d)
    EXPECT_EQ(1, nodes[3].left_node);
    EXPECT_EQ(-1, nodes[3].right_node);
    EXPECT_DOUBLE_EQ(2000.0, nodes[3].fraction_incoming_scaled);
    EXPECT_DOUBLE_EQ(2000.0 * (2000.0 * 0.5 + 2000.0), nodes[3].expected_travel_left);
    EXPECT_DOUBLE_EQ(2000.0 * (2000.0 * 0.5), nodes[3].expected_travel_right);
    EXPECT_EQ(9000, nodes[3].left_coord);
    EXPECT_EQ(11000, nodes[3].right_coord);
}

// Test pre-propagation expected travel values
TEST_F(StepByStepTest, PrePropagationExpectedTravel2) {
    vector<Conveyer> conveyers = {Conveyer(4, 0, 4000), Conveyer(5, 7000, 11000), Conveyer(8, 2000, 8000), Conveyer(9, 9000, 11000)};

    auto result = make_tree(std::move(conveyers));
    auto& nodes = result.second;

    (void)calculate_expected_distance(result.first, result.second);

    EXPECT_DOUBLE_EQ(2000.0 * (2000.0 * 0.5), nodes[3].expected_travel_right);
    EXPECT_DOUBLE_EQ(2000.0 * (2000.0 * 0.5 + 2000.0), nodes[3].expected_travel_left);
    EXPECT_DOUBLE_EQ(6000.0 * (6000.0 * 0.5 + 2000.0), nodes[2].expected_travel_right);
    EXPECT_DOUBLE_EQ(6000.0 * (6000.0 * 0.5 + 2000.0), nodes[2].expected_travel_left);
    EXPECT_DOUBLE_EQ(1000.0 * (1000.0 * 0.5 + 2000.0), nodes[1].expected_travel_right);
    EXPECT_DOUBLE_EQ(1000.0 * (1000.0 * 0.5 + 1000.0), nodes[1].expected_travel_left);
    EXPECT_DOUBLE_EQ(2000.0 * (2000.0 * 0.5 + 2000.0), nodes[0].expected_travel_right);
    EXPECT_DOUBLE_EQ(2000.0 * 2000.0 * 0.5, nodes[0].expected_travel_left);
}

// Test propagation step by step
TEST_F(StepByStepTest, PropagationStepByStep2) {
    vector<Conveyer> conveyers = {Conveyer(4, 0, 4000), Conveyer(5, 7000, 11000), Conveyer(8, 2000, 8000), Conveyer(9, 9000, 11000)};

    auto result = make_tree(std::move(conveyers));
    auto& nodes = result.second;

    (void)calculate_expected_distance(result.first, result.second);

    // After propagating node 3
    propagate_expected_travel(nodes[3], nodes);
    EXPECT_DOUBLE_EQ(2000.0, nodes[3].fraction_incoming_scaled);
    EXPECT_DOUBLE_EQ(2000.0 * (2000.0 * 0.5), nodes[3].expected_travel_right);
    EXPECT_DOUBLE_EQ(2000.0 * (2000.0 * 0.5 + 2000.0), nodes[3].expected_travel_left);
    EXPECT_DOUBLE_EQ(6000.0, nodes[2].fraction_incoming_scaled);
    EXPECT_DOUBLE_EQ(6000.0 * (6000.0 * 0.5 + 2000.0), nodes[2].expected_travel_right);
    EXPECT_DOUBLE_EQ(6000.0 * (6000.0 * 0.5 + 2000.0), nodes[2].expected_travel_left);
    EXPECT_DOUBLE_EQ(1000.0 + 2000.0 * 0.5, nodes[1].fraction_incoming_scaled);
    EXPECT_DOUBLE_EQ(1000.0 * (1000.0 * 0.5 + 2000.0) + 2000.0 * (2000.0 * 0.5), nodes[1].expected_travel_right);
    EXPECT_DOUBLE_EQ(1000.0 * (1000.0 * 0.5 + 1000.0) + 2000.0 * (2000.0 * 0.5), nodes[1].expected_travel_left);
    EXPECT_DOUBLE_EQ(2000.0, nodes[0].fraction_incoming_scaled);
    EXPECT_DOUBLE_EQ(2000.0 * (2000.0 * 0.5 + 2000.0), nodes[0].expected_travel_right);
    EXPECT_DOUBLE_EQ(2000.0 * 2000.0 * 0.5, nodes[0].expected_travel_left);

    // After propagating node 2 through 0.  Only node 2 will change things.
    for (int i = 2; i >= 0; i--) {
        propagate_expected_travel(nodes[i], nodes);

        EXPECT_DOUBLE_EQ(6000.0, nodes[2].fraction_incoming_scaled);
        EXPECT_DOUBLE_EQ(6000.0 * (6000.0 * 0.5 + 2000.0), nodes[2].expected_travel_right);
        EXPECT_DOUBLE_EQ(6000.0 * (6000.0 * 0.5 + 2000.0), nodes[2].expected_travel_left);
        EXPECT_DOUBLE_EQ(1000.0 + 2000.0 * 0.5 + 6000.0 * 0.5, nodes[1].fraction_incoming_scaled);
        EXPECT_DOUBLE_EQ(1000.0 * (1000.0 * 0.5 + 2000.0) + 2000.0 * (2000.0 * 0.5) + 6000.0 * 0.5 * 3000.0, nodes[1].expected_travel_right);
        EXPECT_DOUBLE_EQ(1000.0 * (1000.0 * 0.5 + 1000.0) + 2000.0 * (2000.0 * 0.5) + 6000.0 * 0.5 * 1000.0, nodes[1].expected_travel_left);
        EXPECT_DOUBLE_EQ(2000.0 + 6000.0 * 0.5, nodes[0].fraction_incoming_scaled);
        EXPECT_DOUBLE_EQ(2000.0 * (2000.0 * 0.5 + 2000.0) + 6000.0 * 0.5 * 2000.0, nodes[0].expected_travel_right);
        EXPECT_DOUBLE_EQ(2000.0 * 2000.0 * 0.5 + 6000.0 * 0.5 * 2000.0, nodes[0].expected_travel_left);
    }
}


// Test largest belt fixing difference
TEST_F(StepByStepTest, LargestBeltFixingDifference2) {
    vector<Conveyer> conveyers = {Conveyer(4, 0, 4000), Conveyer(5, 7000, 11000), Conveyer(8, 2000, 8000), Conveyer(9, 9000, 11000)};
    auto result = make_tree(std::move(conveyers));
    auto& nodes = result.second;

    double distance = calculate_expected_distance(result.first, result.second);
    double max_difference = find_largest_belt_fixing_difference(nodes);
    EXPECT_DOUBLE_EQ(3.5e6, max_difference);
    EXPECT_DOUBLE_EQ(distance - max_difference, 36.5e6);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
