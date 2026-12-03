#pragma once

#include <cstddef>

class AvlTree {
public:
    AvlTree() = default;
    ~AvlTree();

    AvlTree(const AvlTree&) = delete;
    AvlTree& operator=(const AvlTree&) = delete;

    bool insert(int value);
    bool erase(int value);
    bool contains(int value) const noexcept;
    std::size_t size() const noexcept;
    void clear() noexcept;

private:
    struct Node {
        explicit Node(int item) : value(item) {}
        int value;
        int height = 1;
        Node* left = nullptr;
        Node* right = nullptr;
    };

    Node* root_ = nullptr;
    std::size_t size_ = 0;

    static int height(const Node* node) noexcept;
    static int balanceFactor(const Node* node) noexcept;
    static void updateHeight(Node* node) noexcept;
    static Node* rotateLeft(Node* node) noexcept;
    static Node* rotateRight(Node* node) noexcept;
    static Node* rebalance(Node* node) noexcept;
    static Node* insert(Node* node, int value, bool& inserted);
    static Node* erase(Node* node, int value, bool& erased);
    static Node* detachMinimum(Node* node, Node*& minimum);
    static void destroy(Node* node) noexcept;
};
