#include "ds/IntHashTable.hpp"

#include <stdexcept>

IntHashTable::IntHashTable(std::size_t bucketCount)
    : buckets_(bucketCount == 0 ? 1 : bucketCount) {}

std::size_t IntHashTable::bucketIndex(int key) const noexcept {
    const auto unsignedKey = static_cast<unsigned int>(key);
    return static_cast<std::size_t>(unsignedKey) % buckets_.size();
}

void IntHashTable::insert(int key, int value) {
    auto& bucket = buckets_[bucketIndex(key)];
    for (auto& entry : bucket) {
        if (entry.first == key) {
            entry.second = value;
            return;
        }
    }

    if ((size_ + 1) * 4 > buckets_.size() * 3) {
        rehash(buckets_.size() * 2);
    }
    buckets_[bucketIndex(key)].emplace_back(key, value);
    ++size_;
}

bool IntHashTable::contains(int key) const noexcept {
    const auto& bucket = buckets_[bucketIndex(key)];
    for (const auto& entry : bucket) {
        if (entry.first == key) {
            return true;
        }
    }
    return false;
}

int IntHashTable::at(int key) const {
    const auto& bucket = buckets_[bucketIndex(key)];
    for (const auto& entry : bucket) {
        if (entry.first == key) {
            return entry.second;
        }
    }
    throw std::out_of_range("hash table key does not exist");
}

bool IntHashTable::erase(int key) noexcept {
    auto& bucket = buckets_[bucketIndex(key)];
    for (auto item = bucket.begin(); item != bucket.end(); ++item) {
        if (item->first == key) {
            bucket.erase(item);
            --size_;
            return true;
        }
    }
    return false;
}

std::size_t IntHashTable::size() const noexcept {
    return size_;
}

void IntHashTable::clear() noexcept {
    for (auto& bucket : buckets_) {
        bucket.clear();
    }
    size_ = 0;
}

void IntHashTable::rehash(std::size_t bucketCount) {
    std::vector<std::vector<Entry>> replacement(bucketCount);
    for (const auto& bucket : buckets_) {
        for (const auto& entry : bucket) {
            const auto unsignedKey = static_cast<unsigned int>(entry.first);
            const auto index = static_cast<std::size_t>(unsignedKey) % bucketCount;
            replacement[index].push_back(entry);
        }
    }
    buckets_.swap(replacement);
}
