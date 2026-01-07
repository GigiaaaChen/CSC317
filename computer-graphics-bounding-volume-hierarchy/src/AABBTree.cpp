#include "AABBTree.h"
#include "insert_box_into_box.h"
#include <memory>

AABBTree::AABBTree(
  const std::vector<std::shared_ptr<Object> > & objects,
  int a_depth): 
  depth(a_depth), 
  num_leaves(objects.size())
{
  ////////////////////////////////////////////////////////////////////////////
  BoundingBox B;
  int obj_count = objects.size();
  int axis = 0;
  double longest = -1.0;
  double midpoint = 0.0;

  for (int i = 0; i < obj_count; i++) {
    insert_box_into_box(objects[i]->box, B);
  }
  this->box = B;

  if (obj_count == 0) {
    left = nullptr;
    right = nullptr;
    return;
  }
  if (obj_count == 1) {
    left = objects[0];
    right = nullptr;
    return;
  }
  if (obj_count == 2) {
    left  = objects[0];
    right = objects[1];
    return;
  }

  for (int i = 0; i < 3; i++) {
    double length = B.max_corner[i] - B.min_corner[i];
    if (length > longest) {
      longest = length;
      axis = i;
    }
  }
  midpoint = B.center()[axis];

  std::vector<std::shared_ptr<Object> > left_obj;
  std::vector<std::shared_ptr<Object> > right_obj;

  for (int i = 0; i < obj_count; i++) {
    const BoundingBox & ob = objects[i]->box;
    double center = 0.5 * (ob.min_corner[axis] + ob.max_corner[axis]);
    if (center < midpoint)
      left_obj.push_back(objects[i]);
    else
      right_obj.push_back(objects[i]);
  }

  if (left_obj.empty() || right_obj.empty()) {
    left_obj.clear();
    right_obj.clear();
    int half = obj_count / 2;
    for (int i = 0; i < obj_count; i++) {
      if (i < half) left_obj.push_back(objects[i]);
      else right_obj.push_back(objects[i]);
    }
  }

  left  = std::make_shared<AABBTree>(left_obj , depth + 1);
  right = std::make_shared<AABBTree>(right_obj, depth + 1);
  ////////////////////////////////////////////////////////////////////////////
}
