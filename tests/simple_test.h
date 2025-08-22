#ifndef SIMPLE_TEST_H
#define SIMPLE_TEST_H

#include <iostream>
#include <string>
#include <cmath>

using namespace std;

// Simple test framework
class SimpleTest {
private:
    int passed = 0;
    int failed = 0;
    string test_suite_name;
    
public:
    SimpleTest(const string& suite_name = "Tests") : test_suite_name(suite_name) {}
    
    void assert_true(bool condition, const string& test_name) {
        if (condition) {
            cout << "✓ PASS: " << test_name << endl;
            passed++;
        } else {
            cout << "✗ FAIL: " << test_name << endl;
            failed++;
        }
    }
    
    void assert_false(bool condition, const string& test_name) {
        if (!condition) {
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
        cout << "\n=== " << test_suite_name << " Summary ===" << endl;
        cout << "Passed: " << passed << endl;
        cout << "Failed: " << failed << endl;
        cout << "Total: " << (passed + failed) << endl;
        
        if (failed == 0) {
            cout << "🎉 All " << test_suite_name << " passed!" << endl;
        } else {
            cout << "❌ Some " << test_suite_name << " failed!" << endl;
        }
    }
    
    int get_failed_count() const {
        return failed;
    }
    
    int get_passed_count() const {
        return passed;
    }
    
    int get_total_count() const {
        return passed + failed;
    }
};

#endif // SIMPLE_TEST_H
