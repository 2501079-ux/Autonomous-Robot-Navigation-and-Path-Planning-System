#pragma once

#include <cstddef>

class IntHashTable {
public:
    explicit IntHashTable(std::size_t bucketCount = 16);
    ~IntHashTable();

    IntHashTable(const IntHashTable&) = delete;
    IntHashTable& operator=(const IntHashTable&) = delete;

    void insert(int key, int value);
    bool contains(int key) const noexcept;
    int at(int key) const;
    bool erase(int key) noexcept;
    std::size_t size() const noexcept;
    void clear() noexcept;

private:
    struct Entry {
        int key;
        int value;
        Entry* next;
    };

    Entry** buckets_;
    std::size_t bucketCount_;
    std::size_t size_ = 0;

    std::size_t bucketIndex(int key) const noexcept;
    void rehash(std::size_t bucketCount);
};
