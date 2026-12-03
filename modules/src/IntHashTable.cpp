#include "ds/IntHashTable.hpp"

#include <stdexcept>

IntHashTable::IntHashTable(std::size_t bucketCount)
    : buckets_(new Entry*[bucketCount == 0 ? 1 : bucketCount]()),
      bucketCount_(bucketCount == 0 ? 1 : bucketCount) {}

IntHashTable::~IntHashTable() {
    clear();
    delete[] buckets_;
}

std::size_t IntHashTable::bucketIndex(int key) const noexcept {
    const auto unsignedKey = static_cast<unsigned int>(key);
    return static_cast<std::size_t>(unsignedKey) % bucketCount_;
}

void IntHashTable::insert(int key, int value) {
    for (Entry* entry = buckets_[bucketIndex(key)]; entry != nullptr;
         entry = entry->next) {
        if (entry->key == key) {
            entry->value = value;
            return;
        }
    }

    if ((size_ + 1) * 4 > bucketCount_ * 3) {
        rehash(bucketCount_ * 2);
    }
    const std::size_t index = bucketIndex(key);
    buckets_[index] = new Entry{key, value, buckets_[index]};
    ++size_;
}

bool IntHashTable::contains(int key) const noexcept {
    for (Entry* entry = buckets_[bucketIndex(key)]; entry != nullptr;
         entry = entry->next) {
        if (entry->key == key) {
            return true;
        }
    }
    return false;
}

int IntHashTable::at(int key) const {
    for (Entry* entry = buckets_[bucketIndex(key)]; entry != nullptr;
         entry = entry->next) {
        if (entry->key == key) {
            return entry->value;
        }
    }
    throw std::out_of_range("hash table key does not exist");
}

bool IntHashTable::erase(int key) noexcept {
    Entry** item = &buckets_[bucketIndex(key)];
    while (*item != nullptr) {
        if ((*item)->key == key) {
            Entry* removed = *item;
            *item = removed->next;
            delete removed;
            --size_;
            return true;
        }
        item = &(*item)->next;
    }
    return false;
}

std::size_t IntHashTable::size() const noexcept {
    return size_;
}

void IntHashTable::clear() noexcept {
    for (std::size_t index = 0; index < bucketCount_; ++index) {
        Entry* entry = buckets_[index];
        while (entry != nullptr) {
            Entry* next = entry->next;
            delete entry;
            entry = next;
        }
        buckets_[index] = nullptr;
    }
    size_ = 0;
}

void IntHashTable::rehash(std::size_t bucketCount) {
    Entry** replacement = new Entry*[bucketCount]();
    for (std::size_t index = 0; index < bucketCount_; ++index) {
        Entry* entry = buckets_[index];
        while (entry != nullptr) {
            Entry* next = entry->next;
            const auto unsignedKey = static_cast<unsigned int>(entry->key);
            const std::size_t newIndex =
                static_cast<std::size_t>(unsignedKey) % bucketCount;
            entry->next = replacement[newIndex];
            replacement[newIndex] = entry;
            entry = next;
        }
    }
    delete[] buckets_;
    buckets_ = replacement;
    bucketCount_ = bucketCount;
}
