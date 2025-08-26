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
  conveyers.reserve(N);

  for (int i = 0; i < N; i++) {
    assert(H[i] > 0);
    assert(A[i] >= 0);
    assert(B[i] >= 0);
    assert(A[i] < B[i]);
    assert(B[i] <= 1000000);

    conveyers.emplace_back(H[i], A[i], B[i]);
  }
  
  return conveyers;
}

// expected value of travel after falling off of left side of conveyer
double get_left_travel(const Conveyer& conveyer, const ConveyerTree& travel, const vector<Node>& nodes) {

  // If the leftmost point falls to ground, use it.  Otherwise, find the previous point.
  auto it = travel.lower_bound(ConveyerTreeKey(conveyer.A, 0));

  if (it == travel.end() || it->first.x > conveyer.A || !it->second.ground) {
    assert(it != travel.begin());
    it--;
  }

  if (it->second.ground) {
    return 0.;
  } else {
    int next_right = nodes[it->second.node_num].right_coord;
    assert(next_right > conveyer.A || (next_right == conveyer.A && it->second.ground));
    
    // (conveyer.A - it->first.x) is the distance from the left side of the conveyer to the left side of the interval
    // (next_right - conveyer.A) is the distance from the right side of the interval to the right side of the conveyer
    // This reduces to next_right - it->first.x
    int coord_diff = next_right - it->first.x;
    
    // Group floating-point operations to minimize precision loss
    double result = (it->second.left + it->second.right + coord_diff) * 0.5;
    return result;
  }
}

// expected value of travel after falling off of right side of conveyer
double get_right_travel(const Conveyer& conveyer, const ConveyerTree& travel, const vector<Node>& nodes) {
  auto it = travel.lower_bound(ConveyerTreeKey(conveyer.B, 0));

  assert(it == travel.end() || it->first.x >= conveyer.B);

  if (it == travel.end() || it->first.x > conveyer.B || (it->first.x == conveyer.B && !it->second.ground)) {
    assert(it != travel.begin());
    it--;
  }
    
  if (it->second.ground)
    return 0.;
  else {
    int next_right = nodes[it->second.node_num].right_coord;
    // since we can't drop onto the right coordinate of a non-ground interval, this should always be true
    assert(next_right > conveyer.B);
    
    // (next_right - it->first.x) is the distance from the left side of the interval to the right side of the conveyer
    int coord_diff = next_right - it->first.x;
    
    // Group floating-point operations to minimize precision loss
    double result = (it->second.left + it->second.right + coord_diff) * 0.5;
    return result;
  }
}

// Insert conveyer into the spanning tree, to represent the interval exposed to the sky at our current height, fixing up
// any intervals of lower trees, and add to the nodes vector.
//
// When finished, this will contain the highest conveyers (or ground) exposed to the sky for any x coordinate.
//
// At all times, the keys will be the leftmost coordinate that can fall onto the conveyer or ground (remembering that
// if an item drops on the left coordinate it never hits the belt, only interior coordinates of the belt can travel),
// And propagate up the total travel expected from any item that hits the left or right side of this conveyer.
//
// This roughly computes to computing the forward probabilities of the forward-backward algorithm.
void insert_tree(ConveyerTree& travel, vector<Node>& nodes, const Conveyer& conveyer, double left, double right) {
    
  // First, find the iterators to the left and right
  auto right_iter = travel.lower_bound(ConveyerTreeKey(conveyer.B, 0));
  auto prev_right = std::prev(right_iter);
  
  // left_iter will represent the conveyer/ground the item will fall onto from the left side of this conveyer.
  // Either the x coordinate has to be less, or it is the same but is the ground at height 0.
  // Since we process items in order of height, something with a lower x coordinate but higher height
  // will always be in between.  This is meant to skip over any other conveyers with the same left x
  // coordinate, but lower height, except for the ground.
  auto left_iter = travel.lower_bound(ConveyerTreeKey(conveyer.A, 0));

  // These assertions test structural invariants that we maintain.
  assert(left_iter != travel.begin() || left_iter->second.ground);
  assert(left_iter == travel.end() || left_iter->first.x >= conveyer.A);

  // If there the x coordinate is greater than the conveyer.A, we need to go further to the left.
  if (left_iter == travel.end() || left_iter->first.x > conveyer.A || !left_iter->second.ground)
    left_iter--;

  assert(left_iter->first.x < conveyer.A || left_iter->second.ground);


  // general strategy: fixup the intervals to the left and right to their new values,
  // remove all the items the new conveyer will overlap below, then insert the new conveyer.
  
  // Adjust the left interval's right travel to include travel underneath the current conveyer to
  // the right.
  if (!left_iter->second.ground) {
    // Should be true via invariants, if this is not ground but test at runtime to be sure
    assert(next(left_iter) != travel.end());

    // The extra travel from dropping
    left_iter->second.right += next(left_iter)->first.x - conveyer.A;
  }
  
  // Adjust the right interval's left travel to include travel underneath the current conveyer
  // to the left
  if (prev_right->second.ground) {
    if (right_iter == travel.end() || right_iter->first.x > conveyer.B) {
      right_iter = travel.emplace(ConveyerTreeKey(conveyer.B, 0), ConveyerTravel(0, 0, prev_right->second.node_num, true)).first;
    }
  } else if (right_iter == travel.end() || right_iter->first.x > conveyer.B) {
    // this might be a wholly moot point, if this is entirely overlapped, but it's not
    // worth special casing since it will be deleted anyway
    double prev_left = prev_right->second.left;
    prev_left += (conveyer.B - prev_right->first.x);
    right_iter = travel.emplace(ConveyerTreeKey(conveyer.B, prev_right->first.height), ConveyerTravel(prev_left, prev_right->second.right, prev_right->second.node_num, false)).first;
  }

  // Create data structure that will be used to walk backwards to find the minimum expected travel
  nodes.emplace_back(left, right, conveyer.A, conveyer.B, left_iter->second.node_num, right_iter->second.node_num, 0, 0, 0);

  // erase all the elements that will be occluded by this conveyer.  Everything after left_iter, including everything before right_iter
  travel.erase(next(left_iter), right_iter);

  // now insert our new interval
  travel.emplace(ConveyerTreeKey(conveyer.A, conveyer.height), ConveyerTravel(left, right, nodes.size() - 1, false));
}

// Turn sorted list of conveyers into map of travel.
//
// Precondition: conveyers are sorted by height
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
pair<ConveyerTree, vector<Node>> make_tree(vector<Conveyer>&& conveyers) {
  ConveyerTree travel = {{ConveyerTreeKey(0, 0), ConveyerTravel(0., 0., -1, true)}};
  vector<Node> nodes;
  nodes.reserve(conveyers.size());

  for (Conveyer& conveyer : conveyers) {
    double left = get_left_travel(conveyer, travel, nodes);
    double right = get_right_travel(conveyer, travel, nodes);
    
    insert_tree(travel, nodes, conveyer, left, right);
  }
  
  return {travel, nodes};
}

// This calculates the expected distances for all conveyers being random, and then annotates any
// conveyers with exposure to the sky with their initial expected values.
double calculate_expected_distance(const ConveyerTree& travel, vector<Node>& nodes) {
  double cur_expected_value = 0.0;
  
  for (auto it = travel.begin(); it != travel.end(); it++) {
    int next_interval_start;
    if (next(it) == travel.end())
      next_interval_start = 1000000;
    else
      next_interval_start = next(it)->first.x;
    
    // If this is an interval at ground, there will be no travel
    if (it->second.node_num == -1)
      continue;

    // The map key (it->first) is the left coordinate of the conveyer, since an
    // item dropping at the left coordinate will fall straight through.

    int interval_length = next_interval_start - it->first.x;
    
    // annotate the expected value that comes from nodes falling down from the sky
    Node& node = nodes[it->second.node_num];

    node.fraction_incoming_scaled = interval_length;  // Set to interval length directly (represents fraction * 1e6)

    // We want to compute E[left_drop*1[ball_drops_on_this_belt] + travel_left_on_belt]
    // This is left_drop * P(ball_drops_on_this_belt) + \int_0^{interval_length} x + left dx
    // The second term is interval_length^2 / 2 + interval_length * left_drop
    // Therefore, altogether we have (left_drop * interval_length+ (interval_length * interval_length)/2)
    // This simplifies to (left_drop + (interval_length)*0.5) * fraction_incoming_scaled
    
    // Use integer arithmetic for interval_length * 0.5 to avoid precision loss
    double interval_half = interval_length * 0.5;
    
    // Group operations to minimize precision loss: multiply by fraction_incoming_scaled last
    node.expected_travel_left = (it->second.left + interval_half) * node.fraction_incoming_scaled;
    node.expected_travel_right = (it->second.right + interval_half) * node.fraction_incoming_scaled;

    // If we are changing the direction of the belt at random, half go right, half go left, so take the average
    // of the two terms to compute that expectation.
    double segment_expected_value = (node.expected_travel_left + node.expected_travel_right) * 0.5;

#if DEBUG > 1
    cout << "Segment " << it->first.x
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
    
    assert(left_node.left_coord < node.left_coord);
    assert(left_node.right_coord > node.left_coord);

    // Use integer arithmetic for coordinate differences to avoid precision loss
    int left_coord_diff = node.left_coord - left_node.left_coord;
    int right_coord_diff = left_node.right_coord - node.left_coord;
    
    // Precompute the scaling factor to avoid repeated multiplication
    double scale_factor = node.fraction_incoming_scaled * 0.5;
    
    left_node.fraction_incoming_scaled += scale_factor;
    left_node.expected_travel_left += (left_coord_diff + left_node.expected_value_left_drop) * scale_factor;
    left_node.expected_travel_right += (right_coord_diff + left_node.expected_value_right_drop) * scale_factor;
  }

  if (node.right_node != -1) {
    Node& right_node = nodes[node.right_node];

    assert(right_node.left_coord < node.right_coord);
    assert(right_node.right_coord > node.right_coord);

    // Use integer arithmetic for coordinate differences to avoid precision loss
    int right_left_coord_diff = node.right_coord - right_node.left_coord;
    int right_right_coord_diff = right_node.right_coord - node.right_coord;
    
    // Precompute the scaling factor to avoid repeated multiplication
    double scale_factor = node.fraction_incoming_scaled * 0.5;
    
    right_node.fraction_incoming_scaled += scale_factor;
    
    double left_travel_update = (right_left_coord_diff + right_node.expected_value_left_drop) * scale_factor;
    assert(left_travel_update >= -1e-12); // allow for floating point error
    right_node.expected_travel_left += left_travel_update;
    
    double right_travel_update = (right_right_coord_diff + right_node.expected_value_right_drop) * scale_factor;
    assert(right_travel_update >= -1e-12); // allow for floating point error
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
    if (it->fraction_incoming_scaled == 0) {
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
  return (expected_distance - max_difference) * 1e-6;  // Convert from internal coordinate system to final result
}
