#ifndef CONVEYER_H
#define CONVEYER_H

#include <vector>
#include <map>
#include <iostream>

using namespace std;

struct Conveyer {
  int32_t height;
  int32_t A;
  int32_t B;

  Conveyer(int height, int A, int B) : height(height), A(A), B(B) {}
};

struct ConveyerTravel {
  double left;
  double right;
  int32_t node_num;
  bool ground;
  
  ConveyerTravel(double left, double right, int32_t node_num, bool ground) 
    : left(left), right(right), node_num(node_num), ground(ground) {}
};

struct Node {
  double left_expected_value;
  double right_expected_value;
  int32_t left_coord;
  int32_t right_coord;
  int32_t left_node;
  int32_t right_node;
  double expected_travel_left;
  double expected_travel_right; 
  double fraction_incoming;

  Node(double left_expected_value, double right_expected_value, int32_t left_coord, int32_t right_coord, int32_t left_node, int32_t right_node, double expected_travel_left, double expected_travel_right, double fraction_incoming) 
    : left_expected_value(left_expected_value), right_expected_value(right_expected_value), 
      left_coord(left_coord), right_coord(right_coord), 
      left_node(left_node), right_node(right_node), 
      expected_travel_left(expected_travel_left), expected_travel_right(expected_travel_right), 
      fraction_incoming(fraction_incoming) {}
};

// Function declarations
vector<Conveyer> make_conveyers(int N, vector<int>&& H, vector<int>&& A, vector<int>&& B);
double get_left_travel(const Conveyer& conveyer, const map<int, ConveyerTravel>& travel);
double get_right_travel(const Conveyer& conveyer, const map<int, ConveyerTravel>& travel);
void insert_tree(map<int, ConveyerTravel>& travel, vector<Node>& nodes, const Conveyer& conveyer, double left, double right);
pair<map<int, ConveyerTravel>, vector<Node>> make_tree(vector<Conveyer>&& conveyers);
double calculate_expected_distance(const map<int, ConveyerTravel>& travel, vector<Node>& nodes);
double find_largest_belt_fixing_difference(vector<Node>& nodes);
double getMinExpectedHorizontalTravelDistance(int N, vector<int> H, vector<int> A, vector<int> B);

#endif // CONVEYER_H
