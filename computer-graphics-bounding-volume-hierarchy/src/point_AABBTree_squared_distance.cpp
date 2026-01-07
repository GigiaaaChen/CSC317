#include "point_AABBTree_squared_distance.h"
#include "point_box_squared_distance.h"
#include <queue>
#include <utility>
#include <vector>
#include <functional>

bool point_AABBTree_squared_distance(
    const Eigen::RowVector3d & query,
    const std::shared_ptr<AABBTree> & root,
    const double min_sqrd,
    const double max_sqrd,
    double & sqrd,
    std::shared_ptr<Object> & descendant)
{
  ////////////////////////////////////////////////////////////////////////////
  if (!root) return false;

  typedef std::pair<double, std::shared_ptr<Object>> Item;
  std::priority_queue<Item, std::vector<Item>, std::greater<Item>> Q;

  bool found = false;
  descendant.reset();
  double best_sqrd = max_sqrd;

  double d_root = point_box_squared_distance(query, root->box);
  if (d_root <= best_sqrd) {
    Q.push(Item(d_root, std::static_pointer_cast<Object>(root)));
  }

  while (!Q.empty()) {
    Item top = Q.top(); 
    Q.pop();
    double current_distance = top.first;
    if (current_distance >= best_sqrd) continue;

    std::shared_ptr<AABBTree> subtree = std::dynamic_pointer_cast<AABBTree>(top.second);
    if (subtree) {
      if (subtree->left) {
        double d_left = point_box_squared_distance(query, subtree->left->box);
        if (d_left <= best_sqrd) Q.push(Item(d_left, subtree->left));
      }
      if (subtree->right) {
        double d_right = point_box_squared_distance(query, subtree->right->box);
        if (d_right <= best_sqrd) Q.push(Item(d_right, subtree->right));
      }
    } else {
      double temp_sqrd = best_sqrd;
      std::shared_ptr<Object> leaf_descendant;
      bool valid_distance = top.second->point_squared_distance(
          query, min_sqrd, best_sqrd, temp_sqrd, leaf_descendant);
      if (valid_distance && temp_sqrd < best_sqrd) {
        best_sqrd = temp_sqrd;
        if (leaf_descendant)
          descendant = leaf_descendant;
        else
        descendant = top.second;
        found = true;
      }
    }
  }

  if (found) { 
    sqrd = best_sqrd; 
    return true; 
  }
  return false;
  ////////////////////////////////////////////////////////////////////////////
}
