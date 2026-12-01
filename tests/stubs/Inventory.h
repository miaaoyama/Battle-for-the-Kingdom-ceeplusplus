#ifndef TEST_STUB_INVENTORY_H
#define TEST_STUB_INVENTORY_H

#include <cstddef>
#include <stdexcept>

class Character;

class Inventory {
private:
    bool useAllowed = true;
    int useCalls = 0;
    int transferCalls = 0;
    int receivedCalls = 0;
    bool transferAllowed = true;
    std::size_t lastIndex = 0;

public:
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
