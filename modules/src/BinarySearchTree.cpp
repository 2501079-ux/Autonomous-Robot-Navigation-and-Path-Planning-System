#include "ds/BinarySearchTree.hpp"

#include <stdexcept>

BinarySearchTree::~BinarySearchTree() {
    clear();
}

bool BinarySearchTree::insert(int value) {
    if (!insert(root_, value)) {
        return false;
    }
    ++size_;
    return true;
}

bool BinarySearchTree::insert(Node*& node, int value) {
    if (node == nullptr) {
        node = new Node(value);
        return true;
    }
    if (value == node->value) {
        return false;
    }
    return value < node->value ? insert(node->left, value)
                               : insert(node->right, value);
}

bool BinarySearchTree::contains(int value) const noexcept {
    return contains(root_, value);
}

bool BinarySearchTree::contains(const Node* node, int value) noexcept {
    while (node != nullptr) {
        if (node->value == value) {
            return true;
        }
        node = value < node->value ? node->left : node->right;
    }
    return false;
}

int BinarySearchTree::minimum() const {
    if (root_ == nullptr) {
        throw std::underflow_error("minimum requested from an empty tree");
    }
    const Node* node = root_;
    while (node->left != nullptr) {
        node = node->left;
    }
    return node->value;
}

int BinarySearchTree::maximum() const {
    if (root_ == nullptr) {
        throw std::underflow_error("maximum requested from an empty tree");
    }
    const Node* node = root_;
    while (node->right != nullptr) {
        node = node->right;
    }
    return node->value;
}

std::vector<int> BinarySearchTree::inOrder() const {
    std::vector<int> result;
    result.reserve(size_);
    collectInOrder(root_, result);
    return result;
}

void BinarySearchTree::collectInOrder(const Node* node, std::vector<int>& result) {
    if (node == nullptr) {
        return;
    }
    collectInOrder(node->left, result);
    result.push_back(node->value);
    collectInOrder(node->right, result);
}

std::size_t BinarySearchTree::size() const noexcept {
    return size_;
}

void BinarySearchTree::clear() noexcept {
    destroy(root_);
    root_ = nullptr;
    size_ = 0;
}

void BinarySearchTree::destroy(Node* node) noexcept {
    if (node == nullptr) {
        return;
    }
    destroy(node->left);
    destroy(node->right);
    delete node;
}
