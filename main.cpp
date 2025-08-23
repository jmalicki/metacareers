#include "conveyer.h"

int main() {
    // should be 0
	cout << getMinExpectedHorizontalTravelDistance(0, {}, {}, {}) << endl;
    // should be 1
	cout << getMinExpectedHorizontalTravelDistance(1, {1}, {1}, {3}) << endl;
    // There are two conveyers.  One is at height 1, from 1 to 5.  The other is at height 2, from 2 to 6.
    // The optimal assignment is the fix the lower belt to go left.  Balls dropping at 2 will end up on the lower belt,
    // balls dropping at 3, 4, or 5 on the higher belt.
    // Balls on the higher belt have a 50% chance of going right, so their expected travel would be (1+2+3)/2=3,
    // and 50% chance of going left, where they then also travel 1 to the left on the lower belt.  So 6 travel to the left,
    // 3 travel to the right, plus 1 travel for what drops on the lower belt, for total expected distance of 10.
    cout << getMinExpectedHorizontalTravelDistance(2, {1, 2}, {1, 2}, {5, 6}) << endl;
    // There are two conveyers.  One is at height 10, from 100000 to 600000.  The other is at height 20, from 400000 to 800000.
    // The expected travel distance is 155000
	cout << getMinExpectedHorizontalTravelDistance(2, {10, 20}, {100000, 400000}, {600000, 800000}) << endl;

    cout << getMinExpectedHorizontalTravelDistance(
        5, {2, 8, 5, 9, 4},
        {5, 2, 7, 9, 0},
        {7, 8, 11, 11, 4}
    ) << endl;

    cout << getMinExpectedHorizontalTravelDistance(
        5, {2, 8, 5, 9, 4},
        {5000, 2000, 7000, 9000, 0},
        {7000, 8000, 11000, 11000, 4000}
    ) << endl;

	return 0;
}
