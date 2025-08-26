#include <gtest/gtest.h>
#include "conveyer.h"

using namespace std;

// Test fixture for Conveyer struct tests
class ConveyerStructTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Setup code if needed
    }
};

// Test Conveyer struct
TEST_F(ConveyerStructTest, ConveyerConstructor) {
    Conveyer c(10, 5, 15);
    EXPECT_EQ(c.height, 10);
    EXPECT_EQ(c.A, 5);
    EXPECT_EQ(c.B, 15);
}

TEST_F(ConveyerStructTest, ConveyerMultipleInstances) {
    Conveyer c1(10, 5, 15);
    Conveyer c2(5, 1, 10);
    
    EXPECT_EQ(c1.height, 10);
    EXPECT_EQ(c1.A, 5);
    EXPECT_EQ(c1.B, 15);
    
    EXPECT_EQ(c2.height, 5);
    EXPECT_EQ(c2.A, 1);
    EXPECT_EQ(c2.B, 10);
}

// Test ConveyerTravel struct
TEST_F(ConveyerStructTest, ConveyerTravelConstructor) {
    ConveyerTravel ct(1.5, 2.5, 3, true);
    EXPECT_DOUBLE_EQ(ct.left, 1.5);
    EXPECT_DOUBLE_EQ(ct.right, 2.5);
    EXPECT_EQ(ct.node_num, 3);
    EXPECT_TRUE(ct.ground);
}

TEST_F(ConveyerStructTest, ConveyerTravelNonGround) {
    ConveyerTravel ct(0.0, 1.0, 0, false);
    EXPECT_DOUBLE_EQ(ct.left, 0.0);
    EXPECT_DOUBLE_EQ(ct.right, 1.0);
    EXPECT_EQ(ct.node_num, 0);
    EXPECT_FALSE(ct.ground);
}

// Test Node struct
TEST_F(ConveyerStructTest, NodeConstructor) {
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

TEST_F(ConveyerStructTest, NodeDefaultValues) {
    Node n(0.0, 0.0, 0, 0, -1, -1, 0.0, 0.0, 0.0);
    EXPECT_DOUBLE_EQ(n.expected_value_left_drop, 0.0);
    EXPECT_DOUBLE_EQ(n.expected_value_right_drop, 0.0);
    EXPECT_EQ(n.left_coord, 0);
    EXPECT_EQ(n.right_coord, 0);
    EXPECT_EQ(n.left_node, -1);
    EXPECT_EQ(n.right_node, -1);
    EXPECT_DOUBLE_EQ(n.expected_travel_left, 0.0);
    EXPECT_DOUBLE_EQ(n.expected_travel_right, 0.0);
    EXPECT_DOUBLE_EQ(n.fraction_incoming_scaled, 0.0);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
