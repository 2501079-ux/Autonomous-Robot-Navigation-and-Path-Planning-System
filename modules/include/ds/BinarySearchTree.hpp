#pragma once

#include <cstddef>

class BinarySearchTree {
public:
    BinarySearchTree() = default;
    ~BinarySearchTree();

    BinarySearchTree(const BinarySearchTree&) = delete;
    BinarySearchTree& operator=(const BinarySearchTree&) = delete;

    bool insert(int value);
    bool contains(int value) const noexcept;
    int minimum() const;
    int maximum() const;
    std::size_t inOrder(int* output, std::size_t capacity) const;
    std::size_t size() const noexcept;
    void clear() noexcept;

private:
    struct Node {
        explicit Node(int item) : value(item) {}
        int value;
        Node* left = nullptr;
        Node* right = nullptr;
    };

    Node* root_ = nullptr;
    std::size_t size_ = 0;

    static void destroy(Node* node) noexcept;
    static bool insert(Node*& node, int value);
    static bool contains(const Node* node, int value) noexcept;
    static void collectInOrder(const Node* node, int* output, std::size_t& index);
};
