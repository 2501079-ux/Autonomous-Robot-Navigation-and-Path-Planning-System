#pragma once

#include <cstddef>
#include <utility>
#include <vector>

class IntHashTable {
public:
    explicit IntHashTable(std::size_t bucketCount = 16);

    void insert(int key, int value);
    bool contains(int key) const noexcept;
    int at(int key) const;
    bool erase(int key) noexcept;
    std::size_t size() const noexcept;
    void clear() noexcept;

private:
    using Entry = std::pair<int, int>;
    std::vector<std::vector<Entry>> buckets_;
    std::size_t size_ = 0;

    std::size_t bucketIndex(int key) const noexcept;
    void rehash(std::size_t bucketCount);
};
