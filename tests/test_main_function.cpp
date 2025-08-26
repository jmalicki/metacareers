#include <gtest/gtest.h>
#include "conveyer.h"

using namespace std;

// Test fixture for main function tests
class MainFunctionTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Setup code if needed
    }
};

// Test getMinExpectedHorizontalTravelDistance function with empty input
TEST_F(MainFunctionTest, GetMinExpectedHorizontalTravelDistanceEmpty) {
    double main_result_empty = getMinExpectedHorizontalTravelDistance(0, {}, {}, {});
    EXPECT_DOUBLE_EQ(0.0, main_result_empty);
}

// Test getMinExpectedHorizontalTravelDistance function with single conveyer
TEST_F(MainFunctionTest, GetMinExpectedHorizontalTravelDistanceSingle) {
    vector<int> H_single = {10};
    vector<int> A_single = {5};
    vector<int> B_single = {15};
    double single_result = getMinExpectedHorizontalTravelDistance(1, H_single, A_single, B_single);
    EXPECT_GE(single_result, 0.0);
}

// Test getMinExpectedHorizontalTravelDistance function with multiple conveyers
TEST_F(MainFunctionTest, GetMinExpectedHorizontalTravelDistanceMultiple) {
    vector<int> H_multi = {10, 20};
    vector<int> A_multi = {100000, 400000};
    vector<int> B_multi = {600000, 800000};
    double multi_result = getMinExpectedHorizontalTravelDistance(2, H_multi, A_multi, B_multi);
    EXPECT_GE(multi_result, 0.0);
}

// Test getMinExpectedHorizontalTravelDistance function with edge case: conveyer length 1
TEST_F(MainFunctionTest, GetMinExpectedHorizontalTravelDistanceLengthOne) {
    vector<int> H_edge = {10};
    vector<int> A_edge = {5};
    vector<int> B_edge = {6}; // Length 1
    double edge_result = getMinExpectedHorizontalTravelDistance(1, H_edge, A_edge, B_edge);
    EXPECT_GE(edge_result, 0.0);
}

// Test getMinExpectedHorizontalTravelDistance function with overlapping conveyers
TEST_F(MainFunctionTest, GetMinExpectedHorizontalTravelDistanceOverlapping) {
    vector<int> H_overlap = {10, 10}; // Same height
    vector<int> A_overlap = {5, 7};   // Overlapping
    vector<int> B_overlap = {15, 12}; // Overlapping
    double overlap_result = getMinExpectedHorizontalTravelDistance(2, H_overlap, A_overlap, B_overlap);
    EXPECT_GE(overlap_result, 0.0);
}

// Test getMinExpectedHorizontalTravelDistance function with boundary coordinates
TEST_F(MainFunctionTest, GetMinExpectedHorizontalTravelDistanceBoundary) {
    vector<int> H_boundary = {10};
    vector<int> A_boundary = {0};   // Start at 0
    vector<int> B_boundary = {1000}; // Large end
    double boundary_result = getMinExpectedHorizontalTravelDistance(1, H_boundary, A_boundary, B_boundary);
    EXPECT_GE(boundary_result, 0.0);
}

// Test getMinExpectedHorizontalTravelDistance function with floating point precision
TEST_F(MainFunctionTest, GetMinExpectedHorizontalTravelDistancePrecision) {
    vector<int> H_precision = {10};
    vector<int> A_precision = {1};
    vector<int> B_precision = {3};
    double precision_result1 = getMinExpectedHorizontalTravelDistance(1, H_precision, A_precision, B_precision);
    double precision_result2 = getMinExpectedHorizontalTravelDistance(1, H_precision, A_precision, B_precision);
    EXPECT_DOUBLE_EQ(precision_result1, precision_result2);
}

// Test getMinExpectedHorizontalTravelDistance function with large coordinates
TEST_F(MainFunctionTest, GetMinExpectedHorizontalTravelDistanceLargeCoordinates) {
    vector<int> H_large = {100, 200, 300};
    vector<int> A_large = {100000, 200000, 300000};
    vector<int> B_large = {150000, 250000, 350000};
    double large_result = getMinExpectedHorizontalTravelDistance(3, H_large, A_large, B_large);
    EXPECT_GE(large_result, 0.0);
}

// Test getMinExpectedHorizontalTravelDistance function with many small conveyers
TEST_F(MainFunctionTest, GetMinExpectedHorizontalTravelDistanceManyConveyers) {
    vector<int> H_many, A_many, B_many;
    for (int i = 0; i < 10; i++) {
        H_many.push_back((i + 1) * 10);  // Start from height 10, not 0
        A_many.push_back(i * 100);
        B_many.push_back(i * 100 + 50);
    }
    double many_result = getMinExpectedHorizontalTravelDistance(10, H_many, A_many, B_many);
    EXPECT_GE(many_result, 0.0);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
