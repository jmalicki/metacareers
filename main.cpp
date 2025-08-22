#include "conveyer.h"

int main() {
    // should be 0
	cout << getMinExpectedHorizontalTravelDistance(0, {}, {}, {}) << endl;
    // should be 0
	cout << getMinExpectedHorizontalTravelDistance(1, {1}, {1}, {3}) << endl;
    // There are two conveyers.  One is at height 1, from 1 to 5.  The other is at height 2, from 2 to 6.
    // The expected travel distance is 0.
    cout << getMinExpectedHorizontalTravelDistance(1, {1, 2}, {1, 2}, {5, 6}) << endl;
    // There are two conveyers.  One is at height 10, from 100000 to 600000.  The other is at height 20, from 400000 to 800000.
    // The expected travel distance is 0.
	cout << getMinExpectedHorizontalTravelDistance(2, {10, 20}, {100000, 400000}, {600000, 800000}) << endl;

	return 0;
}
