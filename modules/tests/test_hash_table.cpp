#include "ds/IntHashTable.hpp"
#include "test_support.hpp"

#include <stdexcept>

int main() {
    IntHashTable table(2);
    for (int key = -10; key <= 50; ++key) {
        table.insert(key, key * 3);
    }
    require(table.size() == 61, "insert should retain all unique keys");
    require(table.at(-10) == -30, "negative keys should be supported");
    table.insert(5, 42);
    require(table.size() == 61, "updating a key should not change size");
    require(table.at(5) == 42, "insert should update existing values");
    require(table.erase(5), "erase should remove existing keys");
    require(!table.contains(5), "erased key should not be found");
    bool threw = false;
    try {
        table.at(5);
    } catch (const std::out_of_range&) {
        threw = true;
    }
    require(threw, "missing-key lookup should throw");
}
