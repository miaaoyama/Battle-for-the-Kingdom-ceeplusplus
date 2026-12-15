#ifndef INVENTORY_H
#define INVENTORY_H

#include "Item.h"
#include <cstddef>
#include <memory>
#include <vector>

class Inventory {
public:
    Inventory() = default;

    bool isFull() const;
    bool isEmpty() const;
    std::size_t getItemCount() const;
    void addItem(std::unique_ptr<Item> item);
    void useItem(std::size_t index, Character& character);
    void transferItem(std::size_t index, Inventory& destination);
    const Item* getItem(std::size_t index) const;

private:
    static constexpr std::size_t MAX_CAPACITY = 3;
    std::vector<std::unique_ptr<Item>> items;

    void checkIndex(std::size_t index) const;
};

#endif
