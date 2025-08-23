#include <gtest/gtest.h>
#include "conveyer.h"

using namespace std;

// Test fixture for make_conveyers function tests
class MakeConveyersTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Setup code if needed
    }
};

// Test make_conveyers function with multiple conveyers
TEST_F(MakeConveyersTest, MultipleConveyers) {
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

// Test make_conveyers function with single conveyer
TEST_F(MakeConveyersTest, SingleConveyer) {
    vector<int> H = {5};
    vector<int> A = {2};
    vector<int> B = {7};
    
    vector<Conveyer> single_conveyer = make_conveyers(1, std::move(H), std::move(A), std::move(B));
    
    EXPECT_EQ(single_conveyer.size(), 1);
    EXPECT_EQ(single_conveyer[0].height, 5);
    EXPECT_EQ(single_conveyer[0].A, 2);
    EXPECT_EQ(single_conveyer[0].B, 7);
}

// Test make_conveyers function with empty input
TEST_F(MakeConveyersTest, EmptyInput) {
    vector<int> H = {};
    vector<int> A = {};
    vector<int> B = {};
    
    vector<Conveyer> empty_conveyers = make_conveyers(0, std::move(H), std::move(A), std::move(B));
    
    EXPECT_EQ(empty_conveyers.size(), 0);
}

// Test make_conveyers function with large coordinates
TEST_F(MakeConveyersTest, LargeCoordinates) {
    vector<int> H = {100, 200};
    vector<int> A = {100000, 500000};
    vector<int> B = {300000, 800000};
    
    vector<Conveyer> large_conveyers = make_conveyers(2, std::move(H), std::move(A), std::move(B));
    
    EXPECT_EQ(large_conveyers.size(), 2);
    EXPECT_EQ(large_conveyers[0].height, 100);
    EXPECT_EQ(large_conveyers[0].A, 100000);
    EXPECT_EQ(large_conveyers[0].B, 300000);
    EXPECT_EQ(large_conveyers[1].height, 200);
    EXPECT_EQ(large_conveyers[1].A, 500000);
    EXPECT_EQ(large_conveyers[1].B, 800000);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
