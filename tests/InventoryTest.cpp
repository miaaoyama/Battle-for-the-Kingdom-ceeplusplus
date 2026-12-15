#include "Character.h"
#include "Exceptions.h"
#include "Inventory.h"
#include <cassert>
#include <iostream>
#include <memory>

class TestCharacter : public Character {
public:
    TestCharacter() : Character("Test", 1, 100, 10, 1, 1, Position(0, 0)) {}
    std::string getType() const override { return "Test"; }
    void useSpecialAbility(Battlefield&, Character*) override {}
};

class TestItem : public Item {
public:
    std::string getName() const override { return "Test item"; }
    void use(Character& target) override {
        if (!target.isAlive()) {
            throw InvalidActionException("Target is defeated.");
        }
        target.defend();
    }
};

template <typename Action>
void expectInvalid(Action action) {
    try {
        action();
    } catch (const InvalidActionException&) {
        return;
    }
    throw std::runtime_error("Expected InvalidActionException");
}

void testTransfers() {
    Inventory source;
    Inventory destination;
    assert(source.isEmpty());
    expectInvalid([&] { source.addItem(nullptr); });
    expectInvalid([&] { source.getItem(0); });
    expectInvalid([&] { source.transferItem(0, destination); });

    for (int i = 0; i < 3; ++i) {
        source.addItem(std::make_unique<TestItem>());
    }
    assert(source.isFull());
    expectInvalid([&] { source.addItem(std::make_unique<TestItem>()); });
    expectInvalid([&] { source.transferItem(0, source); });

    const Item* middle = source.getItem(1);
    const Item* last = source.getItem(2);
    source.transferItem(1, destination);
    assert(source.getItemCount() == 2 && source.getItem(1) == last);
    assert(destination.getItemCount() == 1 && destination.getItem(0) == middle);

    source.addItem(std::make_unique<TestItem>());
    expectInvalid([&] { destination.transferItem(0, source); });
    assert(destination.getItem(0) == middle && source.getItemCount() == 3);
}

void testUse() {
    TestCharacter target;
    Inventory& inventory = target.getInventory();
    inventory.addItem(std::make_unique<TestItem>());
    assert(inventory.getItem(0)->getName() == "Test item");
    expectInvalid([&] { inventory.useItem(1, target); });
    assert(!target.isDefending());
    inventory.useItem(0, target);
    assert(target.isDefending() && inventory.isEmpty());

    target.setHealth(0);
    inventory.addItem(std::make_unique<TestItem>());
    const Item* item = inventory.getItem(0);
    expectInvalid([&] { inventory.useItem(0, target); });
    assert(inventory.getItemCount() == 1 && inventory.getItem(0) == item);
}

int main() {
    testTransfers();
    testUse();
    std::cout << "All Inventory tests passed!\n";
}
