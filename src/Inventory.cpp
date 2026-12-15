#include "Inventory.h"
#include "Exceptions.h"
#include <utility>

bool Inventory::isFull() const {
    return items.size() >= MAX_CAPACITY;
}

bool Inventory::isEmpty() const {
    return items.empty();
}

std::size_t Inventory::getItemCount() const {
    return items.size();
}

void Inventory::checkIndex(std::size_t index) const {
    if (index >= items.size()) {
        throw InvalidActionException("Invalid item index.");
    }
}

void Inventory::addItem(std::unique_ptr<Item> item) {
    if (!item) {
        throw InvalidActionException("Cannot add a null item.");
    }
    if (isFull()) {
        throw InvalidActionException("Inventory is full.");
    }
    items.push_back(std::move(item));
}

void Inventory::useItem(std::size_t index, Character& character) {
    checkIndex(index);
    // Consume the item only after its effect succeeds.
    items[index]->use(character);
    items.erase(items.begin() + index);
}

void Inventory::transferItem(std::size_t index, Inventory& destination) {
    checkIndex(index);
    if (this == &destination) {
        throw InvalidActionException("Cannot transfer to the same inventory.");
    }
    if (destination.isFull()) {
        throw InvalidActionException("Destination inventory is full.");
    }
    destination.items.push_back(std::move(items[index]));
    items.erase(items.begin() + index);
}

const Item* Inventory::getItem(std::size_t index) const {
    checkIndex(index);
    return items[index].get();
}
