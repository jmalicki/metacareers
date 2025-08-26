# Conveyer Project

A C++ project for calculating minimum expected horizontal travel distance for conveyer belt systems.

All code is primary code is written by human, only tests and comments have been assisted by AI.

This is inpired by the related [Forward-Backward Algorithm](https://en.wikipedia.org/wiki/Forward%E2%80%93backward_algorithm)
and the [Viterbi Algorithm](https://en.wikipedia.org/wiki/Viterbi_algorithm) for optimizing the best conveyer.

We build up expected travel from the bottom up, until we have an interval tree that shows what conveyer an item dropped
from the sky will end up on (or the ground).  Starting at the bottom, we maintain the invariant that if all other higher
conveyers (or in some cases equally high) are ignored, the total expected travel time will be represented.

Once that forward pass is finished, we go backwards down in height.  We keep tabs on the fraction of total items that will
drop onto any conveyer, and update the expectations for how far they will travel left or right.  Based on this, we can compute
how much might be saved by fixing each conveyer, and in which direction, and keep track of the greatest amount of savings.

The analog of the Viterbi algorithm would assign a direction for each belt on the way down, we are only interested in assigning
the one that most improves travel time.

## Project Structure

- `conveyer.cpp` - Main implementation file containing all the algorithms and data structures
- `main.cpp` - Entry point for the main program
- `conveyer.h` - Header file with function declarations and struct definitions
- `test_main.cpp` - Google Test unit tests (requires Google Test installation)
- `simple_test.cpp` - Simple unit tests (no external dependencies)
- `Makefile` - Build configuration

## Data Structures

### Conveyer
Initial representation of a conveyer. A and B are the left and right coordinates of the conveyer:
- `height` - Vertical position
- `A` - Left coordinate
- `B` - Right coordinate

### ConveyerTravel
Represents the travel of a conveyer. Left and right are the left and right coordinates of the travel:
- `left` - Expected travel distance to the left
- `right` - Expected travel distance to the right
- `node_num` - Number of the node that the travel is associated with
- `ground` - Boolean indicating whether this interval is on the ground, and will thus not travel

### Node
Represents a node in the acyclic directed graph of conveyers:
- `expected_value_left_drop` - Expected value of further travel once an item falls off of the left side of the node
- `expected_value_right_drop` - Expected value of further travel once an item falls off of the right side of the node
- `left_coord` - x coordinate of the left side of the node
- `right_coord` - x coordinate of the right side of the node
- `left_node` - Number of node that items falling off the left will fall onto
- `right_node` - Number of node that items falling off the right will fall onto
- `expected_travel_left` - Expected value of travel from items on this conveyer if it only travels to the left
- `expected_travel_right` - Expected value of travel from items on this conveyer if it only travels to the right
- `fraction_incoming_scaled` - The fraction of randomly dropped items that will be incoming to the node, scaled by 1e6 to represent interval length directly (between 0 and 1e6)

## Scaling and Coordinate System

The algorithm uses an internal coordinate system where coordinates range from 0 to 1,000,000. The `fraction_incoming_scaled` variable is set to the interval length directly, which represents the fraction of items falling on that interval multiplied by 1e6. This scaling allows the algorithm to work with integer arithmetic while maintaining precision.

The final result is divided by 1e6 to convert from the internal coordinate system back to the expected output format.

## Building the Project

### Prerequisites
- C++17 compatible compiler (g++ recommended)
- Make

### Build Commands

```bash
# Build debug version (default)
make debug

# Build release version
make release

# Build and run debug version
make run

# Build and run release version
make run-release

# Clean build artifacts
make clean

# Show all available targets
make help
```

## Testing

### Split Tests by Function (Recommended)
The tests are now organized by function for better maintainability and focused testing:

```bash
# Run all split tests
make test-split

# Run individual function tests
make test-structs          # Test data structures (Conveyer, ConveyerTravel, Node)
make test-make-conveyers   # Test make_conveyers function
make test-travel          # Test get_left_travel and get_right_travel functions
make test-tree            # Test make_tree and tree-related functions
make test-calc            # Test calculation functions
make test-main            # Test main getMinExpectedHorizontalTravelDistance function
```

### Simple Tests (Legacy)
The original simple tests still work and don't require any external dependencies:

```bash
# Build and run simple tests
make simple-test
```

This will run comprehensive tests covering:
- Data structure construction and properties
- Core algorithm functions
- Edge cases and boundary conditions
- Main function with various inputs

### Google Test (Optional)
For more advanced testing features, you can use Google Test:

```bash
# Install Google Test (macOS)
# For Apple Silicon Macs (M1/M2/M3), the Makefile automatically uses ARM64 Homebrew
# For Intel Macs, it uses the standard Homebrew installation
make install-deps

# Build and run Google Test
make test
```

## Main Function

The main function `getMinExpectedHorizontalTravelDistance` takes:
- `N` - Number of conveyers
- `H` - Vector of heights
- `A` - Vector of left coordinates
- `B` - Vector of right coordinates

And returns the minimum expected horizontal travel distance.

## Algorithm Overview

1. **Conveyer Creation**: Creates `Conveyer` objects from input arrays
2. **Sorting**: Sorts conveyers by height (bottom to top)
3. **Tree Construction**: Builds a tree structure representing the conveyer layout
4. **Travel Calculation**: Calculates expected travel distances for each interval
5. **Optimization**: Finds the optimal belt direction to minimize total travel

## Example Usage

```cpp
#include "conveyer.h"

int main() {
    vector<int> H = {10, 20};
    vector<int> A = {100000, 400000};
    vector<int> B = {600000, 800000};
    
    double result = getMinExpectedHorizontalTravelDistance(2, H, A, B);
    cout << "Minimum expected travel distance: " << result << endl;
    
    return 0;
}
```

## Debugging

The project includes VS Code debugging configuration in `.vscode/launch.json`:

1. Set breakpoints in your code
2. Press F5 to start debugging
3. Use the integrated debugger with full LLDB support

## Test Coverage

The unit tests are now organized by function for better maintainability:

### Split Test Coverage:
- **`test-structs`**: Data structure constructors and properties (32 tests)
- **`test-make-conveyers`**: `make_conveyers` function with various inputs (22 tests)
- **`test-travel`**: `get_left_travel` and `get_right_travel` functions (8 tests)
- **`test-tree`**: `make_tree` and tree-related functions (14 tests)
- **`test-calc`**: `calculate_expected_distance` and `find_largest_belt_fixing_difference` (7 tests)
- **`test-main`**: Main `getMinExpectedHorizontalTravelDistance` function (9 tests)

### Comprehensive Coverage:
- ✅ Data structure constructors and properties
- ✅ Core algorithm functions (`make_conveyers`, `get_left_travel`, `get_right_travel`)
- ✅ Tree construction and manipulation (`make_tree`, `insert_tree`)
- ✅ Distance calculations (`calculate_expected_distance`, `find_largest_belt_fixing_difference`)
- ✅ Main function with various inputs
- ✅ Edge cases (empty input, single conveyer, overlapping conveyers)
- ✅ Boundary conditions and floating-point precision
- ✅ **Total: 92+ individual tests across all test suites**

## Performance

- **Time Complexity**: O(N log N) where N is the number of conveyers
- **Space Complexity**: O(N) for storing the tree structure
- **Optimization**: Uses efficient map-based interval management

## Contributing

1. Add tests for new functionality
2. Run `make simple-test` to ensure all tests pass
3. Follow the existing code style and structure
