#include "ds/AvlTree.hpp"

AvlTree::~AvlTree() {
    clear();
}

int AvlTree::height(const Node* node) noexcept {
    return node == nullptr ? 0 : node->height;
}

int AvlTree::balanceFactor(const Node* node) noexcept {
    return height(node->left) - height(node->right);
}

void AvlTree::updateHeight(Node* node) noexcept {
    node->height = 1 + (height(node->left) > height(node->right)
                            ? height(node->left)
                            : height(node->right));
}

AvlTree::Node* AvlTree::rotateRight(Node* node) noexcept {
    Node* pivot = node->left;
    node->left = pivot->right;
    pivot->right = node;
    updateHeight(node);
    updateHeight(pivot);
    return pivot;
}

AvlTree::Node* AvlTree::rotateLeft(Node* node) noexcept {
    Node* pivot = node->right;
    node->right = pivot->left;
    pivot->left = node;
    updateHeight(node);
    updateHeight(pivot);
    return pivot;
}

AvlTree::Node* AvlTree::rebalance(Node* node) noexcept {
    if (node == nullptr) {
        return nullptr;
    }
    updateHeight(node);
    const int balance = balanceFactor(node);
    if (balance > 1) {
        if (balanceFactor(node->left) < 0) {
            node->left = rotateLeft(node->left);
        }
        return rotateRight(node);
    }
    if (balance < -1) {
        if (balanceFactor(node->right) > 0) {
            node->right = rotateRight(node->right);
        }
        return rotateLeft(node);
    }
    return node;
}

bool AvlTree::insert(int value) {
    bool inserted = false;
    root_ = insert(root_, value, inserted);
    if (inserted) {
        ++size_;
    }
    return inserted;
}

AvlTree::Node* AvlTree::insert(Node* node, int value, bool& inserted) {
    if (node == nullptr) {
        inserted = true;
        return new Node(value);
    }
    if (value < node->value) {
        node->left = insert(node->left, value, inserted);
    } else if (value > node->value) {
        node->right = insert(node->right, value, inserted);
    } else {
        return node;
    }
    return rebalance(node);
}

bool AvlTree::erase(int value) {
    bool erased = false;
    root_ = erase(root_, value, erased);
    if (erased) {
        --size_;
    }
    return erased;
}

AvlTree::Node* AvlTree::erase(Node* node, int value, bool& erased) {
    if (node == nullptr) {
        return nullptr;
    }
    if (value < node->value) {
        node->left = erase(node->left, value, erased);
    } else if (value > node->value) {
        node->right = erase(node->right, value, erased);
    } else {
        erased = true;
        Node* left = node->left;
        Node* right = node->right;
        delete node;
        if (right == nullptr) {
            return left;
        }
        Node* successor = nullptr;
        right = detachMinimum(right, successor);
        successor->left = left;
        successor->right = right;
        return rebalance(successor);
    }
    return rebalance(node);
}

AvlTree::Node* AvlTree::detachMinimum(Node* node, Node*& minimum) {
    if (node->left == nullptr) {
        minimum = node;
        return node->right;
    }
    node->left = detachMinimum(node->left, minimum);
    return rebalance(node);
}

bool AvlTree::contains(int value) const noexcept {
    const Node* node = root_;
    while (node != nullptr) {
        if (node->value == value) {
            return true;
        }
        node = value < node->value ? node->left : node->right;
    }
    return false;
}

std::size_t AvlTree::size() const noexcept {
    return size_;
}

void AvlTree::clear() noexcept {
    destroy(root_);
    root_ = nullptr;
    size_ = 0;
}

void AvlTree::destroy(Node* node) noexcept {
    if (node == nullptr) {
        return;
    }
    destroy(node->left);
    destroy(node->right);
    delete node;
}
