//#include <bits/stdc++.h>

#include <cassert>
#include <cstdint>
#include <iostream>
#include <map>
#include <vector>

using namespace std;
// Write any include statements here

struct Conveyer {
  int32_t height;
  int32_t A;
  int32_t B;

  Conveyer(int height, int A, int B) { this->height = height; this->A = A; this->B = B; }
};

struct ConveyerTravel {
  double left;
  double right;
  int32_t node_num;
  bool ground ;
  
  ConveyerTravel(double left, double right, int32_t node_num, bool ground) { this->left = left; this->right = right; this->ground = ground; this->node_num = node_num; }
};

struct Node {
  double left_expected_value;
  double right_expected_value;
  int32_t left_coord;
  int32_t right_coord;
  int32_t left_node;
  int32_t right_node;

  // these will accumlate the expected travel if this points left, vs. right,
  // and the average of these will be the normal expected value.
  // At the end, we will compare the left vs. right expected value to their average,
  // and chooose the node with the greatest difference as the one we will set the
  // direction of, and thus the final answer will be the total expected value across
  // the top of the tree that is exposed to the sky, minus the difference of the best conveyer
  double expected_travel_left;
  double expected_travel_right; 
  double fraction_incoming;

  Node(double left_expected_value, double right_expected_value, int32_t left_coord, int32_t right_coord, int32_t left_node, int32_t right_node, double expected_travel_left, double expected_travel_right, double fraction_incoming) { 
    this->left_expected_value = left_expected_value;
    this->right_expected_value = right_expected_value;
    this->left_coord = left_coord;
    this->right_coord = right_coord;
    this->left_node = left_node;
    this->right_node = right_node;
    this->expected_travel_left = expected_travel_left;
    this->expected_travel_right = expected_travel_right;
    this->fraction_incoming = fraction_incoming;
  }
};

// zip three lists
vector<Conveyer> make_conveyers(int N, vector<int>&& H, vector<int>&& A, vector<int>&& B) {
  vector<Conveyer> conveyers;

  for (int i = 0; i < N; i++) {
    conveyers.emplace_back(H[i], A[i], B[i]);
  }
  
  return conveyers;
}

// expected value of travel after falling off of left side of conveyer
double get_left_travel(const Conveyer& conveyer, const map<int, ConveyerTravel>& travel) {
  auto it = travel.upper_bound(conveyer.A);
  auto prev_it = std::prev(it);

  if (prev_it->second.ground) {
    return 0.;
  } else {
    int next_right;
    if (it == travel.end())
      next_right = conveyer.B;
    else
      next_right = it->first;

    return (
        prev_it->second.left + (conveyer.A - prev_it->first) +
        prev_it->second.right + (next_right - conveyer.A)
      ) / 2;
  }
}

// expected value of travel after falling off of right side of conveyer
double get_right_travel(const Conveyer& conveyer, const map<int, ConveyerTravel>& travel) {
  auto it = travel.upper_bound(conveyer.B);
  auto prev_it = std::prev(it);
    
  if (prev_it->second.ground)
    return 0.;
  else {
      int next_right;
      if (it == travel.end())
        next_right = conveyer.B;
      else
        next_right = it->first;
      
      return (
        prev_it->second.left + (conveyer.B - prev_it->first) +
        prev_it->second.right + (next_right - conveyer.B)
      ) / 2;
  }
}
  
void insert_tree(map<int, ConveyerTravel>& travel, vector<Node>& nodes, const Conveyer& conveyer, double left, double right) {
    
  // First, find the iterators to the left and right
  auto left_iter = std::prev(travel.upper_bound(conveyer.A + 1));
  auto right_iter = travel.lower_bound(conveyer.B);
  auto prev_right = std::prev(right_iter);
  
  // general strategy: fixup the intervals to the left and right to their new values,
  // remove all the items the new conveyer will overlap below, then insert the new conveyer.
  
  // Adjust the left interval's right travel to include travel underneath the current conveyer to
  // the right.
  if (!left_iter->second.ground) {
    // Should be true via invariants, if this is not ground but test at runtime to be sure
    assert(next(left_iter) != travel.end());

    // The extra travel from dropping
    left_iter->second.right += next(left_iter)->first - conveyer.A;
  }
  
  // Adjust the right interval's left travel to include travel underneath the current conveyer
  // to the left
  if (prev_right->second.ground) {
    if (right_iter == travel.end() || right_iter->first > conveyer.B) {
      right_iter =  travel.emplace(conveyer.B, ConveyerTravel(0, 0, prev_right->second.node_num, true)).first;
    }
  } else if (right_iter == travel.end() || right_iter->first > conveyer.B) {
    // this might be a wholly moot point, if this is entirely overlapped, but it's not
    // worth special casing since it will be deleted anyway
    double left = prev_right->second.left;
    if (!prev_right->second.ground) {
      left += (conveyer.B - prev_right->first);
    }
    right_iter = travel.emplace(conveyer.B, ConveyerTravel(left, prev_right->second.right, prev_right->second.node_num, false)).first;
  }

  // Create data structure that will be used to walk backwards to find the minimum expected travel
  Node& new_node = nodes.emplace_back(left, right, conveyer.A, conveyer.B, left_iter->second.node_num, prev_right->second.node_num, 0, 0, 0);

  // erase all the elements that will be occluded by this conveyer
  travel.erase(next(left_iter), right_iter);

  // now insert our new interval
  travel.emplace(conveyer.A + 1, ConveyerTravel(left, right, false, nodes.size() - 1));
}

// Turn sorted list of conveyers into map of travel.
//
// The map represents intervals.  Each interval goes from the map key
// to the next map key following it.  ConveyerTravel, the value of the map,
// contains the expected travel for exiting the interval to the left and right
// sides respectively.
//
// We build this from the bottom height up, keeping the expected values as we
// go.  The map will currently represent the view from falling at the height
// at the height of the last conveyer processed (if there are multiple conveyers
// at the same height that will be in between for a bit, but they are guaranteed
// not to touch, which we depend on).
//
// When returned, We will be able to see the expected values from each side of
// any interval an item might fall onto, making it easy to calculate the final
// expected value.
pair<map<int, ConveyerTravel>, vector<Node>> make_tree(vector<Conveyer>&& conveyers) {
  map<int, ConveyerTravel> travel = {{0, ConveyerTravel(0., 0., -1, true)}};
  vector<Node> nodes;

  for (Conveyer& conveyer : conveyers) {
    // Since items only travel if they fall strictly within the interior,
    // we can skip conveyers of length 1
    if (conveyer.A + 1 == conveyer.B)
       continue;
    
    double left = get_left_travel(conveyer, travel);
    double right = get_right_travel(conveyer, travel);
    
    insert_tree(travel, nodes, conveyer, left, right);
  }
  
  return {travel, nodes};
}

double calculate_expected_distance(const map<int, ConveyerTravel>& travel, vector<Node>& nodes) {
  double cur_expected_value = 0.0;
  
  for (auto it = travel.begin(); it != travel.end(); it++) {
    int next_interval_start;
    if (next(it) == travel.end())
      next_interval_start = 1000000;
    else
      next_interval_start = next(it)->first;
    
    // If this is an interval at ground, there will be no travel
    if (it->second.node_num == -1)
      continue;

    int interval_length = next_interval_start - it->first;

    // annotate the expected value that comes from nodes falling down from the sky
    Node& node = nodes[it->second.node_num];
    node.fraction_incoming = (interval_length) / 1000000.;
    node.left_expected_value = (it->second.left + (interval_length - 1) * 0.5 + 1) * node.fraction_incoming;
    node.right_expected_value = (it->second.right + (interval_length - 1) * 0.5 + 1) * node.fraction_incoming;

    double segment_expected_value = (node.left_expected_value + node.right_expected_value) * 0.5;
    cout << "Segment " << it->first << " (" << it->second.left << ", " << it->second.right << ", " << interval_length << ") " << segment_expected_value << endl;
    cur_expected_value += segment_expected_value;
  }
  
  return cur_expected_value;
}

double find_largest_belt_fixing_difference(vector<Node>& nodes) {

  double max_difference = 0;

  for (auto it = nodes.rbegin(); it != nodes.rend(); it++) {
    if (it->fraction_incoming == 0) {
      continue;
    }

    // First, propagate the expected density over the conveyer downwards

    if (it->left_node != -1) {
      Node& left_node = nodes[it->left_node];
      
      left_node.fraction_incoming += it->fraction_incoming;
      left_node.expected_travel_left += (it->left_coord - left_node.left_coord + left_node.left_expected_value) * it->fraction_incoming;
      left_node.expected_travel_right += (left_node.right_coord - it->left_coord + left_node.right_expected_value) * it->fraction_incoming;
    }

    if (it->right_node != -1) {
      Node& right_node = nodes[it->right_node];
      right_node.fraction_incoming += it->fraction_incoming;
      right_node.expected_travel_left += (it->right_coord - right_node.left_coord + right_node.left_expected_value) * it->fraction_incoming;
      right_node.expected_travel_right += (right_node.right_coord - it->right_coord + right_node.right_expected_value) * it->fraction_incoming;
    }

    // Now check the max difference
    double average = (it->expected_travel_left + it->expected_travel_right) * 0.5;
    double difference = max(average - it->expected_travel_left, average - it->expected_travel_right);
    max_difference = max(max_difference, difference);

    cout << "Max difference: " << max_difference << endl;
  }

  return max_difference;
}
  
double getMinExpectedHorizontalTravelDistance(int N, vector<int> H, vector<int> A, vector<int> B) {
  
  vector<Conveyer> conveyers = make_conveyers(N, std::move(H), std::move(A), std::move(B));
  sort(
    conveyers.begin(), conveyers.end(),
    [](const Conveyer& a, const Conveyer& b) { return a.height < b.height; }
  );
  auto [travel, nodes] = make_tree(std::move(conveyers));
  
  double expected_distance = calculate_expected_distance(travel, nodes);
  double max_difference = find_largest_belt_fixing_difference(nodes);
  return expected_distance - max_difference;
}

// Main function moved to separate file for testing
#ifdef RUN_MAIN
int main() {
	cout << getMinExpectedHorizontalTravelDistance(0, {}, {}, {}) << endl;
	cout << getMinExpectedHorizontalTravelDistance(1, {1}, {1}, {3}) << endl;
	cout << getMinExpectedHorizontalTravelDistance(2, {10, 20}, {100000, 400000}, {600000, 800000}) << endl;

	return 0;
}
#endif

