#include "conveyer.h"
#include <cassert>
#include <cstdint>
#include <iostream>
#include <map>
#include <vector>

using namespace std;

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
        prev_it->second.left + (conveyer.A - prev_it->first + 1) +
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
        prev_it->second.left + (conveyer.B - prev_it->first + 1) +
        prev_it->second.right + (next_right - conveyer.B)
      ) / 2;
  }
}

// Insert conveyer into the spanning tree, to represent the interval exposed to the sky at our current height, fixing up
// any intervals of lower trees, and add to the nodes vector.
//
// At all times, the keys will be the leftmost coordinate that can fall onto the conveyer or ground (remembering that
// if an item drops on the left coordinate it never hits the belt, only interior coordinates of the belt can travel),
// And propagate up the total travel expected from any item that hits the left or right side of this conveyer.
//
// This roughly computes to computing the forward probabilities of the forward-backward algorithm.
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
    left_iter->second.right += next(left_iter)->first - conveyer.A - 1;
  }
  
  // Adjust the right interval's left travel to include travel underneath the current conveyer
  // to the left
  if (prev_right->second.ground) {
    if (right_iter == travel.end() || right_iter->first > conveyer.B) {
      right_iter = travel.emplace(conveyer.B, ConveyerTravel(0, 0, prev_right->second.node_num, true)).first;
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
  nodes.emplace_back(left, right, conveyer.A, conveyer.B, left_iter->second.node_num, right_iter->second.node_num, 0, 0, 0);

  // erase all the elements that will be occluded by this conveyer
  travel.erase(next(left_iter), right_iter);

  // now insert our new interval
  travel.emplace(conveyer.A + 1, ConveyerTravel(left, right, nodes.size() - 1, false));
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
    if (conveyer.A + 1 == conveyer.B) {
#if DEBUG > 1
      cout << "Skipping conveyer " << conveyer.A << " " << conveyer.B << " " << conveyer.height << endl;
#endif
       continue;
    }
    
    double left = get_left_travel(conveyer, travel);
    double right = get_right_travel(conveyer, travel);
    
    insert_tree(travel, nodes, conveyer, left, right);
  }
  
  return {travel, nodes};
}

// This calculates the expected distances for all conveyers being random, and then annotates any
// conveyers with exposure to the sky with their initial expected values.
double calculate_expected_distance(const map<int, ConveyerTravel>& travel, vector<Node>& nodes) {
  double cur_expected_value = 0.0;
  
  for (auto it = travel.begin(); it != travel.end(); it++) {
    int next_interval_start;
    if (next(it) == travel.end())
      next_interval_start = 1000001;
    else
      next_interval_start = next(it)->first;
    
    // If this is an interval at ground, there will be no travel
    if (it->second.node_num == -1)
      continue;

    // The map key (it->first) is one plus the left coordinate of the conveyer, since an
    // item dropping at the left coordinate will fall straight through.
    //
    // So if a conveyer spans [1, 3], next_interval_start will be 3, it->first will be 2,
    // and the interval length will be 1.  Balls will fall onto the conveyer only at coordinate 2,
    // so this is the number we want.
    int interval_length = next_interval_start - it->first;
    
    // annotate the expected value that comes from nodes falling down from the sky
    Node& node = nodes[it->second.node_num];

    node.fraction_incoming = interval_length;

    // We want to compute E[left_drop*1[ball_drops_on_this_belt] + travel_left_on_belt]
    // This is left_drop * P(ball_drops_on_this_belt) + \sum_{i=1}^{interval_length} i * P(ball drops at i)
    // The second term is (interval_length+1) * interval_length / 2 * fraction_incoming
    // Therefore, altogether we have (left_drop * interval_length+ (interval_length+1) * interval_length/2) * (1/1000000)
    // This simplifies to (left_drop + (interval_length+1)*0.5) * fraction_incoming
    node.expected_travel_left = (it->second.left + (interval_length + 1) * 0.5) * node.fraction_incoming;
    node.expected_travel_right = (it->second.right + (interval_length + 1) * 0.5) * node.fraction_incoming;

    // If we are changing the direction of the belt at random, half go right, half go left, so take the average
    // of the two terms to compute that expectation.
    double segment_expected_value = (node.expected_travel_left + node.expected_travel_right) * 0.5;

#if DEBUG > 1
    cout << "Segment " << it->first
      << " [Node " << it->second.node_num << "] (l=" << it->second.left << ", r=" << it->second.right << ", len=" << interval_length << ") "
      << " (l=" << node.expected_travel_left << ", r=" << node.expected_travel_right << ", expected_value=" << segment_expected_value << ")"
      << endl;
#endif

    cur_expected_value += segment_expected_value;
  }
  
  return cur_expected_value;
}

void propagate_expected_travel(Node& node, vector<Node>& nodes) {
  if (node.left_node != -1) {
    Node& left_node = nodes[node.left_node];
    
    left_node.fraction_incoming += node.fraction_incoming * 0.5;
    left_node.expected_travel_left += (node.left_coord - left_node.left_coord + left_node.expected_value_left_drop) * node.fraction_incoming * 0.5;
    left_node.expected_travel_right += (left_node.right_coord - node.left_coord + left_node.expected_value_right_drop) * node.fraction_incoming * 0.5;
  }

  if (node.right_node != -1) {
    Node& right_node = nodes[node.right_node];
    right_node.fraction_incoming += node.fraction_incoming * 0.5;
    double left_travel_update = (node.right_coord - right_node.left_coord + right_node.expected_value_left_drop) * node.fraction_incoming * 0.5;
    assert(left_travel_update >= 0.0);
    right_node.expected_travel_left += left_travel_update;
    double right_travel_update = (right_node.right_coord - node.right_coord + right_node.expected_value_right_drop) * node.fraction_incoming * 0.5;
    assert(right_travel_update >= 0.0);
    right_node.expected_travel_right += right_travel_update;
  }
}

// Compute the largest savings in expected travel distance if we fix one belt.
// Since we have already computed the forward expected travel times for everything being random,
// We can look at one belt at a time, and tell the difference in total expected value if we fix its direction
// versus letting it be random.  We compute this over all belts, and take the maximum difference.  This is
// what we save over the total expected travel distance by optimizing the belt choice to fix.
//
// This is similar to finding the backward probabilities of the forward-backward algorithm.
//
// The probability of balls falling on various ranges of this belt, and their change in the expectation,
// is necessary to know how much travel can be saved by fixing a belt direction.  Since several conveyers
// could fall onto the belt, and it could also have items falling from the sky, this is computed iteratively by
// summing all of them.
//
// Since by construction, nodes are added from low heights to high, if we process the nodes vector backwards,
// the expected travel distance of a node will include any items dropping above by the time we process it.
//
// At the end, we have the total expected travel distance for all belts, and the total expected travel distance
// for all belts if we fix the direction of one belt.  The difference is the maximum savings we can get by fixing
// one belt.
double find_largest_belt_fixing_difference(vector<Node>& nodes) {

  double max_difference = 0;

  for (auto it = nodes.rbegin(); it != nodes.rend(); it++) {
    if (it->fraction_incoming == 0) {
#if DEBUG > 1
      cout << "Node " << (nodes.rend() - it - 1) << " has no incoming items" << endl;
#endif
      continue;
    }

    // First, propagate the expected density over the conveyer downwards
    propagate_expected_travel(*it, nodes);

    // Now check the max difference
    double average = (it->expected_travel_left + it->expected_travel_right) * 0.5;
    double difference = max(average - it->expected_travel_left, average - it->expected_travel_right);
    max_difference = max(max_difference, difference);

#if DEBUG > 1
    cout << "Node " << (nodes.rend() - it - 1) << " Max difference: " << max_difference << endl;
#endif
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
  return (expected_distance - max_difference) / 1000001;
}
