#include "conveyer.h"
#include "simple_test.h"

using namespace std;

int main() {
    SimpleTest test("Make Conveyers Tests");
    
    cout << "Running make_conveyers Unit Tests for Conveyer Project\n" << endl;
    
    // Test make_conveyers function
    cout << "--- Testing make_conveyers Function ---" << endl;
    
    // Test with multiple conveyers
    vector<int> H = {10, 20, 30};
    vector<int> A = {1, 5, 10};
    vector<int> B = {3, 8, 15};
    
    vector<Conveyer> conveyers = make_conveyers(3, std::move(H), std::move(A), std::move(B));
    test.assert_equal(3, (int)conveyers.size(), "make_conveyers size");
    test.assert_equal(10, conveyers[0].height, "make_conveyers first height");
    test.assert_equal(1, conveyers[0].A, "make_conveyers first A");
    test.assert_equal(3, conveyers[0].B, "make_conveyers first B");
    
    test.assert_equal(20, conveyers[1].height, "make_conveyers second height");
    test.assert_equal(5, conveyers[1].A, "make_conveyers second A");
    test.assert_equal(8, conveyers[1].B, "make_conveyers second B");
    
    test.assert_equal(30, conveyers[2].height, "make_conveyers third height");
    test.assert_equal(10, conveyers[2].A, "make_conveyers third A");
    test.assert_equal(15, conveyers[2].B, "make_conveyers third B");
    
    // Test with single conveyer
    vector<int> H_single = {5};
    vector<int> A_single = {2};
    vector<int> B_single = {7};
    
    vector<Conveyer> single_conveyer = make_conveyers(1, std::move(H_single), std::move(A_single), std::move(B_single));
    test.assert_equal(1, (int)single_conveyer.size(), "make_conveyers single size");
    test.assert_equal(5, single_conveyer[0].height, "make_conveyers single height");
    test.assert_equal(2, single_conveyer[0].A, "make_conveyers single A");
    test.assert_equal(7, single_conveyer[0].B, "make_conveyers single B");
    
    // Test with empty input
    vector<int> H_empty = {};
    vector<int> A_empty = {};
    vector<int> B_empty = {};
    
    vector<Conveyer> empty_conveyers = make_conveyers(0, std::move(H_empty), std::move(A_empty), std::move(B_empty));
    test.assert_equal(0, (int)empty_conveyers.size(), "make_conveyers empty size");
    
    // Test with large coordinates
    vector<int> H_large = {100, 200};
    vector<int> A_large = {100000, 500000};
    vector<int> B_large = {300000, 800000};
    
    vector<Conveyer> large_conveyers = make_conveyers(2, std::move(H_large), std::move(A_large), std::move(B_large));
    test.assert_equal(2, (int)large_conveyers.size(), "make_conveyers large size");
    test.assert_equal(100, large_conveyers[0].height, "make_conveyers large first height");
    test.assert_equal(100000, large_conveyers[0].A, "make_conveyers large first A");
    test.assert_equal(300000, large_conveyers[0].B, "make_conveyers large first B");
    test.assert_equal(200, large_conveyers[1].height, "make_conveyers large second height");
    test.assert_equal(500000, large_conveyers[1].A, "make_conveyers large second A");
    test.assert_equal(800000, large_conveyers[1].B, "make_conveyers large second B");
    
    test.print_summary();
    
    return test.get_failed_count() == 0 ? 0 : 1;
}
