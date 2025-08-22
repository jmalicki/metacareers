#include "conveyer.h"
#include <iostream>
#include <cassert>
#include <cmath>

using namespace std;

// Simple test framework
class SimpleTest {
private:
    int passed = 0;
    int failed = 0;
    
public:
    void assert_true(bool condition, const string& test_name) {
        if (condition) {
            cout << "✓ PASS: " << test_name << endl;
            passed++;
        } else {
            cout << "✗ FAIL: " << test_name << endl;
            failed++;
        }
    }
    
    void assert_equal(double expected, double actual, const string& test_name, double tolerance = 1e-10) {
        if (abs(expected - actual) < tolerance) {
            cout << "✓ PASS: " << test_name << " (expected: " << expected << ", actual: " << actual << ")" << endl;
            passed++;
        } else {
            cout << "✗ FAIL: " << test_name << " (expected: " << expected << ", actual: " << actual << ")" << endl;
            failed++;
        }
    }
    
    void assert_equal(int expected, int actual, const string& test_name) {
        if (expected == actual) {
            cout << "✓ PASS: " << test_name << " (expected: " << expected << ", actual: " << actual << ")" << endl;
            passed++;
        } else {
            cout << "✗ FAIL: " << test_name << " (expected: " << expected << ", actual: " << actual << ")" << endl;
            failed++;
        }
    }
    
    void print_summary() {
        cout << "\n=== Struct Tests Summary ===" << endl;
        cout << "Passed: " << passed << endl;
        cout << "Failed: " << failed << endl;
        cout << "Total: " << (passed + failed) << endl;
        
        if (failed == 0) {
            cout << "🎉 All struct tests passed!" << endl;
        } else {
            cout << "❌ Some struct tests failed!" << endl;
        }
    }
    
    int get_failed_count() const {
        return failed;
    }
};

int main() {
    SimpleTest test;
    
    cout << "Running Struct Unit Tests for Conveyer Project\n" << endl;
    
    // Test Conveyer struct
    cout << "--- Testing Conveyer Struct ---" << endl;
    Conveyer c(10, 5, 15);
    test.assert_equal(10, c.height, "Conveyer height");
    test.assert_equal(5, c.A, "Conveyer A coordinate");
    test.assert_equal(15, c.B, "Conveyer B coordinate");
    
    Conveyer c2(5, 1, 10);
    test.assert_equal(5, c2.height, "Conveyer2 height");
    test.assert_equal(1, c2.A, "Conveyer2 A coordinate");
    test.assert_equal(10, c2.B, "Conveyer2 B coordinate");
    
    // Test ConveyerTravel struct
    cout << "\n--- Testing ConveyerTravel Struct ---" << endl;
    ConveyerTravel ct(1.5, 2.5, 3, true);
    test.assert_equal(1.5, ct.left, "ConveyerTravel left");
    test.assert_equal(2.5, ct.right, "ConveyerTravel right");
    test.assert_equal(3, ct.node_num, "ConveyerTravel node_num");
    test.assert_true(ct.ground, "ConveyerTravel ground flag");
    
    ConveyerTravel ct2(0.0, 1.0, 0, false);
    test.assert_equal(0.0, ct2.left, "ConveyerTravel2 left");
    test.assert_equal(1.0, ct2.right, "ConveyerTravel2 right");
    test.assert_equal(0, ct2.node_num, "ConveyerTravel2 node_num");
    test.assert_true(!ct2.ground, "ConveyerTravel2 non-ground flag");
    
    // Test Node struct
    cout << "\n--- Testing Node Struct ---" << endl;
    Node n(1.0, 2.0, 10, 20, 1, 2, 0.5, 1.5, 0.1);
    test.assert_equal(1.0, n.left_expected_value, "Node left_expected_value");
    test.assert_equal(2.0, n.right_expected_value, "Node right_expected_value");
    test.assert_equal(10, n.left_coord, "Node left_coord");
    test.assert_equal(20, n.right_coord, "Node right_coord");
    test.assert_equal(1, n.left_node, "Node left_node");
    test.assert_equal(2, n.right_node, "Node right_node");
    test.assert_equal(0.5, n.expected_travel_left, "Node expected_travel_left");
    test.assert_equal(1.5, n.expected_travel_right, "Node expected_travel_right");
    test.assert_equal(0.1, n.fraction_incoming, "Node fraction_incoming");
    
    Node n2(0.0, 0.0, 0, 0, -1, -1, 0.0, 0.0, 0.0);
    test.assert_equal(0.0, n2.left_expected_value, "Node2 left_expected_value");
    test.assert_equal(0.0, n2.right_expected_value, "Node2 right_expected_value");
    test.assert_equal(0, n2.left_coord, "Node2 left_coord");
    test.assert_equal(0, n2.right_coord, "Node2 right_coord");
    test.assert_equal(-1, n2.left_node, "Node2 left_node");
    test.assert_equal(-1, n2.right_node, "Node2 right_node");
    test.assert_equal(0.0, n2.expected_travel_left, "Node2 expected_travel_left");
    test.assert_equal(0.0, n2.expected_travel_right, "Node2 expected_travel_right");
    test.assert_equal(0.0, n2.fraction_incoming, "Node2 fraction_incoming");
    
    test.print_summary();
    
    return test.get_failed_count() == 0 ? 0 : 1;
}
