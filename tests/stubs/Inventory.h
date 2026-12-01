#ifndef TEST_STUB_INVENTORY_H
#define TEST_STUB_INVENTORY_H

#include <cstddef>
#include <memory>
#include <vector>
#include <stdexcept>

class Character;

class Item {
public:
    virtual ~Item() = default;
};

class Inventory {
private:
    std::vector<std::unique_ptr<Item>> items;
    bool useAllowed = true;
    int useCalls = 0;
    int transferCalls = 0;
    int receivedCalls = 0;
    bool transferAllowed = true;
    std::size_t lastIndex = 0;

public:
    void addItem(std::unique_ptr<Item> item) {
        if (!item) {
            throw std::invalid_argument("Null item.");
        }
        items.push_back(std::move(item));
    }

    std::size_t getItemCount() const {
        return items.size();
    }

    void useItem(std::size_t index, Character&) {
        if (!useAllowed) {
            throw std::runtime_error("Item use rejected.");
        }

        ++useCalls;
        lastIndex = index;
    }

    void transferItem(
        std::size_t index, Inventory& destination
    ) {
        if (!transferAllowed) {
            throw std::runtime_error("Transfer rejected.");
        }

        ++transferCalls;
        ++destination.receivedCalls;
        lastIndex = index;
    }

    void setTransferAllowed(bool allowed) {
        transferAllowed = allowed;
    }

    int getTransferCalls() const {
        return transferCalls;
    }

    int getReceivedCalls() const {
        return receivedCalls;
    }

    void setUseAllowed(bool allowed) {
        useAllowed = allowed;
    }

    int getUseCalls() const {
        return useCalls;
    }

    std::size_t getLastIndex() const {
        return lastIndex;
    }
};

#endif
