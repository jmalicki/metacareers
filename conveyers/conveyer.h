#ifndef CONVEYER_H
#define CONVEYER_H

#include <vector>
#include <map>
#include <iostream>

using namespace std;

// Initial representation of a conveyer.  A and B are the left and right coordinates of the conveyer.
struct Conveyer {
  int32_t height;
  int32_t A;
  int32_t B;

  Conveyer(int height, int A, int B) : height(height), A(A), B(B) {}
};

// Represents the travel of a conveyer.
struct ConveyerTravel {
  // expected drop off of left side of conveyer 
  double left;
  // expected drop off of right side of conveyer
  double right;
  // index of the node for this conveyer
  int32_t node_num; 
  // Boolean indicating whether this interval is on the ground, and will thus not travel.
  bool ground;
  
  ConveyerTravel(double left, double right, int32_t node_num, bool ground) 
    : left(left), right(right), node_num(node_num), ground(ground) {}
};

// Represents a node in the acyclic directed graph of conveyers.
struct Node {
  // Expected value of further travel once an item falls off of the left side of the node
  double expected_value_left_drop;
  // Expected value of further travel once an item falls off of the right side of the node
  double expected_value_right_drop;
  // x coordinate of the left side of the node
  int32_t left_coord;
  // x coordinate of the right side of the node
  int32_t right_coord;
  // Index of the node that items falling off the left will fall onto
  int32_t left_node;
  // Index of the node that items falling off the right will fall onto
  int32_t right_node;
  // Expected value of travel from items on this conveyer if it only travels to the left
  double expected_travel_left;
  // Expected value of travel from items on this conveyer if it only travels to the right
  double expected_travel_right; 

  // The fraction of randomly dropped items that will be incoming to the node, scaled by 1e6.  This represents the interval length directly and will be a number between 0 and 1e6 inclusive.
  double fraction_incoming_scaled;

  Node(double expected_value_left_drop, double expected_value_right_drop, int32_t left_coord, int32_t right_coord, int32_t left_node, int32_t right_node, double expected_travel_left, double expected_travel_right, double fraction_incoming_scaled) 
    : expected_value_left_drop(expected_value_left_drop), expected_value_right_drop(expected_value_right_drop), 
      left_coord(left_coord), right_coord(right_coord), 
      left_node(left_node), right_node(right_node), 
      expected_travel_left(expected_travel_left), expected_travel_right(expected_travel_right), 
      fraction_incoming_scaled(fraction_incoming_scaled) {}
};

struct ConveyerTreeKey {
  int32_t x;
  int32_t height;

  ConveyerTreeKey(int32_t x, int32_t height) : x(x), height(height) {}

  bool operator<(const ConveyerTreeKey& other) const {
    return x < other.x || (x == other.x && height < other.height);
  }

  bool operator==(const ConveyerTreeKey& other) const {
    return x == other.x && height == other.height;
  }
};

typedef map<ConveyerTreeKey, ConveyerTravel> ConveyerTree;

// Function declarations
vector<Conveyer> make_conveyers(int N, vector<int>&& H, vector<int>&& A, vector<int>&& B);
double get_left_travel(const Conveyer& conveyer, const ConveyerTree& travel, const vector<Node>& nodes);
double get_right_travel(const Conveyer& conveyer, const ConveyerTree& travel, const vector<Node>& nodes);
void insert_tree(ConveyerTree& travel, vector<Node>& nodes, const Conveyer& conveyer, double left, double right);
pair<ConveyerTree, vector<Node>> make_tree(vector<Conveyer>&& conveyers);
double calculate_expected_distance(const map<ConveyerTreeKey, ConveyerTravel>& travel, vector<Node>& nodes);
void propagate_expected_travel(Node& node, vector<Node>& nodes);
double find_largest_belt_fixing_difference(vector<Node>& nodes);
double getMinExpectedHorizontalTravelDistance(int N, vector<int> H, vector<int> A, vector<int> B);

#endif // CONVEYER_H
