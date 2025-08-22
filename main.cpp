#define RUN_MAIN
#include "conveyer.h"
#include "foo.cpp"

int main() {
	cout << getMinExpectedHorizontalTravelDistance(0, {}, {}, {}) << endl;
	cout << getMinExpectedHorizontalTravelDistance(1, {1}, {1}, {3}) << endl;
	cout << getMinExpectedHorizontalTravelDistance(2, {10, 20}, {100000, 400000}, {600000, 800000}) << endl;

	return 0;
}
