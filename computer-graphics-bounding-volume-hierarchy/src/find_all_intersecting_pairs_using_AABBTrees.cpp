#include "find_all_intersecting_pairs_using_AABBTrees.h"
#include "box_box_intersect.h"
#include <list> 

void find_all_intersecting_pairs_using_AABBTrees(
  const std::shared_ptr<AABBTree> & rootA,
  const std::shared_ptr<AABBTree> & rootB,
  std::vector<std::pair<std::shared_ptr<Object>,std::shared_ptr<Object>>> & leaf_pairs)
{
  ////////////////////////////////////////////////////////////////////////////
  if (!rootA || !rootB) return;

  using Pair = std::pair<std::shared_ptr<Object>, std::shared_ptr<Object>>;
  std::list<Pair> queue;
  Pair current_pair;
  std::shared_ptr<Object> node_A, node_B;
  std::shared_ptr<AABBTree> tree_a, tree_b;

  if (box_box_intersect(rootA->box, rootB->box)) {
    queue.push_back(Pair(rootA, rootB));
  }

  while (!queue.empty()) {
    current_pair = queue.front();
    queue.pop_front();

    node_A = current_pair.first;
    node_B = current_pair.second;
    if (!node_A || !node_B) continue;

    tree_a = std::dynamic_pointer_cast<AABBTree>(node_A);
    tree_b = std::dynamic_pointer_cast<AABBTree>(node_B);

    if (!tree_a && !tree_b) {
      leaf_pairs.push_back(Pair(node_A, node_B));
      continue;
    }

    if (!tree_a && tree_b) {
      if (tree_b->left  && box_box_intersect(node_A->box, tree_b->left->box))
        queue.push_back(Pair(node_A, tree_b->left));
      if (tree_b->right && box_box_intersect(node_A->box, tree_b->right->box))
        queue.push_back(Pair(node_A, tree_b->right));
      continue;
    }

    if (tree_a && !tree_b) {
      if (tree_a->left  && box_box_intersect(tree_a->left->box, node_B->box))
        queue.push_back(Pair(tree_a->left, node_B));
      if (tree_a->right && box_box_intersect(tree_a->right->box, node_B->box))
        queue.push_back(Pair(tree_a->right, node_B));
      continue;
    }

    if (tree_a->left && tree_b->left &&
        box_box_intersect(tree_a->left->box, tree_b->left->box))
      queue.push_back(Pair(tree_a->left, tree_b->left));

    if (tree_a->left && tree_b->right &&
        box_box_intersect(tree_a->left->box, tree_b->right->box))
      queue.push_back(Pair(tree_a->left, tree_b->right));

    if (tree_a->right && tree_b->left &&
        box_box_intersect(tree_a->right->box, tree_b->left->box))
      queue.push_back(Pair(tree_a->right, tree_b->left));

    if (tree_a->right && tree_b->right &&
        box_box_intersect(tree_a->right->box, tree_b->right->box))
      queue.push_back(Pair(tree_a->right, tree_b->right));
  }
  ////////////////////////////////////////////////////////////////////////////
}
