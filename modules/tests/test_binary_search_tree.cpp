#include "ds/BinarySearchTree.hpp"
#include "test_support.hpp"

#include <stdexcept>

int main() {
    BinarySearchTree tree;
    require(tree.insert(8), "first insert should succeed");
    require(tree.insert(3), "unique insert should succeed");
    require(tree.insert(12), "unique insert should succeed");
    require(!tree.insert(8), "duplicate insert should be ignored");
    require(tree.size() == 3, "tree size should count unique values");
    require(tree.contains(3), "tree should find inserted values");
    require(!tree.contains(4), "tree should not find missing values");
    require(tree.minimum() == 3, "minimum should be the leftmost value");
    require(tree.maximum() == 12, "maximum should be the rightmost value");
    int ordered[3] = {};
    require(tree.inOrder(ordered, 3) == 3,
            "in-order traversal should return each value");
    require(ordered[0] == 3 && ordered[1] == 8 && ordered[2] == 12,
            "in-order traversal should be sorted");
    tree.clear();
    bool threw = false;
    try {
        tree.minimum();
    } catch (const std::underflow_error&) {
        threw = true;
    }
    require(threw, "minimum on an empty tree should throw");
}
