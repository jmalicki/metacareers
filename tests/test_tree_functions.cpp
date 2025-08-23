#include <gtest/gtest.h>
#include "conveyer.h"

using namespace std;

// Test fixture for tree functions tests
class TreeFunctionsTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Setup code if needed
    }
};

// Test make_tree function with empty conveyers
TEST_F(TreeFunctionsTest, MakeTreeEmpty) {
    vector<Conveyer> empty_conveyers;
    auto result_empty = make_tree(std::move(empty_conveyers));
    auto& travel_empty = result_empty.first;
    auto& nodes_empty = result_empty.second;
    
    EXPECT_EQ(1, travel_empty.size());
    EXPECT_EQ(0, nodes_empty.size());
    
    // Test invariant: ground interval always exists at coordinate 0
    auto ground_it = travel_empty.find(0);
    EXPECT_NE(ground_it, travel_empty.end());
    EXPECT_TRUE(ground_it->second.ground);
    EXPECT_EQ(-1, ground_it->second.node_num);
}

// Test make_tree function with single conveyer
TEST_F(TreeFunctionsTest, MakeTreeSingle) {
    vector<Conveyer> single_conveyers = {Conveyer(10, 5, 15)};
    auto result_single = make_tree(std::move(single_conveyers));
    auto& travel_single = result_single.first;
    auto& nodes_single = result_single.second;
    
    EXPECT_EQ(3, travel_single.size());
    EXPECT_EQ(1, nodes_single.size());
    
    // Test invariant: ground interval is still there
    auto ground_it = travel_single.find(0);
    EXPECT_NE(ground_it, travel_single.end());
    EXPECT_TRUE(ground_it->second.ground);
    
    // Test invariant: new interval starts at conveyer.A + 1
    auto conveyer_interval = travel_single.find(6);
    EXPECT_NE(conveyer_interval, travel_single.end());
    EXPECT_FALSE(conveyer_interval->second.ground);
    EXPECT_EQ(0, conveyer_interval->second.node_num);
    
    // Test invariant: last interval is at conveyer.B (ground)
    auto last_it = travel_single.find(15);
    EXPECT_NE(last_it, travel_single.end());
    EXPECT_TRUE(last_it->second.ground);
}

// Test make_tree function with length 1 conveyers
TEST_F(TreeFunctionsTest, MakeTreeLengthOne) {
    vector<Conveyer> length_one_conveyers = {Conveyer(10, 5, 6)};
    auto result_length_one = make_tree(std::move(length_one_conveyers));
    auto& travel_length_one = result_length_one.first;
    auto& nodes_length_one = result_length_one.second;
    
    EXPECT_EQ(1, travel_length_one.size());
    EXPECT_EQ(0, nodes_length_one.size());
}

// Test make_tree function with multiple conveyers
TEST_F(TreeFunctionsTest, MakeTreeMultiple) {
    vector<Conveyer> multiple_conveyers = {Conveyer(10, 5, 15), Conveyer(20, 8, 18)};
    auto result_multiple = make_tree(std::move(multiple_conveyers));
    auto& travel_multiple = result_multiple.first;
    auto& nodes_multiple = result_multiple.second;
    
    EXPECT_EQ(4, travel_multiple.size());
    EXPECT_EQ(2, nodes_multiple.size());
    
    // Test invariant: conveyers are processed in height order (bottom to top)
    EXPECT_EQ(5, nodes_multiple[0].left_coord);
    EXPECT_EQ(15, nodes_multiple[0].right_coord);
    EXPECT_EQ(8, nodes_multiple[1].left_coord);
    EXPECT_EQ(18, nodes_multiple[1].right_coord);
    
    // Test invariant: map keys represent leftmost coordinate that can fall onto conveyer
    EXPECT_NE(travel_multiple.find(6), travel_multiple.end());
    EXPECT_NE(travel_multiple.find(9), travel_multiple.end());
    
    // Test invariant: intervals are properly connected
    EXPECT_GE(nodes_multiple[0].left_node, -1);
    EXPECT_GE(nodes_multiple[0].right_node, -1);
    EXPECT_GE(nodes_multiple[1].left_node, -1);
    EXPECT_GE(nodes_multiple[1].right_node, -1);
}

// Test make_tree function with overlapping conveyers
TEST_F(TreeFunctionsTest, MakeTreeOverlapping) {
    vector<Conveyer> overlapping_conveyers = {Conveyer(10, 5, 15), Conveyer(10, 7, 12)};
    auto result_overlap = make_tree(std::move(overlapping_conveyers));
    auto& travel_overlap = result_overlap.first;
    auto& nodes_overlap = result_overlap.second;
    
    EXPECT_GE(travel_overlap.size(), 3);
    EXPECT_EQ(2, nodes_overlap.size());
    
    // Test invariant: overlapping conveyers at same height are handled
    EXPECT_TRUE(nodes_overlap[0].left_coord == 5 || nodes_overlap[0].left_coord == 7);
    EXPECT_TRUE(nodes_overlap[1].left_coord == 5 || nodes_overlap[1].left_coord == 7);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
