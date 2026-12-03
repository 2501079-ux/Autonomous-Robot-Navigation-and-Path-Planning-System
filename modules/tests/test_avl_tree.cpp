#include "ds/AvlTree.hpp"
#include "test_support.hpp"

int main() {
    AvlTree tree;
    for (int value = 0; value < 1000; ++value) {
        require(tree.insert(value), "unique AVL insert should succeed");
    }
    require(tree.size() == 1000, "AVL size should track unique values");
    require(tree.contains(512), "AVL should find inserted value");
    require(!tree.insert(512), "AVL should ignore duplicates");
    for (int value = 0; value < 1000; value += 2) {
        require(tree.erase(value), "AVL should erase present value");
    }
    require(!tree.erase(0), "AVL should report a missing value");
    require(tree.size() == 500, "AVL size should track removals");
    require(!tree.contains(512), "erased value should not be found");
    require(tree.contains(513), "remaining value should still be found");
    tree.clear();
    require(tree.size() == 0, "clear should empty the AVL tree");
}
