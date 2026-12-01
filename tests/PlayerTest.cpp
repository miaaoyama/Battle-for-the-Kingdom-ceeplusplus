#include "Player.h"
#include "Character.h"

#include <cassert>
#include <iostream>
#include <stdexcept>

void testPlayerInitialization() {
    Player player(1, "Player 1");

    assert(player.getId() == 1);
    assert(player.getName() == "Player 1");
    assert(player.getCharacters().empty());

    std::cout << "PASS: Player initialization\n";
}

void testEmptyRoster() {
    Player player(1, "Player 1");

    assert(!player.hasLivingCharacters());
    assert(player.getLivingCharacterCount() == 0);

    std::cout << "PASS: Empty character roster\n";
}

void testInvalidCharacterIndex() {
    Player player(1, "Player 1");

    assert(player.getCharacter(-1) == nullptr);
    assert(player.getCharacter(0) == nullptr);
    assert(player.getCharacter(10) == nullptr);

    std::cout << "PASS: Invalid character index\n";
}

void testNullCharacter() {
    Player player(1, "Player 1");

    bool exceptionCaught = false;

    try {
        player.addCharacter(nullptr);
    } catch (const std::invalid_argument&) {
        exceptionCaught = true;
    }

    assert(exceptionCaught);
    assert(player.getCharacters().empty());

    std::cout << "PASS: Null character rejection\n";
}


void testCharacterOwnership() {
    Player player(1, "Player 1");

    player.addCharacter(std::make_unique<Character>(1));
    assert(player.getCharacters().size() == 1);

    bool rejected = false;

    try {
        player.addCharacter(std::make_unique<Character>(2));
    } catch (const std::invalid_argument&) {
        rejected = true;
    }

    assert(rejected);
    assert(player.getCharacters().size() == 1);

    std::cout << "PASS: Character ownership\n";
}

void testRosterCapacity() {
    Player player(1, "Player 1");

    for (int i = 0; i < 3; ++i) {
        player.addCharacter(std::make_unique<Character>(1));
    }

    bool rejected = false;

    try {
        player.addCharacter(std::make_unique<Character>(1));
    } catch (const std::logic_error&) {
        rejected = true;
    }

    assert(rejected);
    assert(player.getCharacters().size() == 3);

    std::cout << "PASS: Maximum roster capacity\n";
}

void testLivingCharacterCount() {
    Player player(1, "Player 1");

    player.addCharacter(std::make_unique<Character>(1));
    player.addCharacter(std::make_unique<Character>(1));

    assert(player.getLivingCharacterCount() == 2);

    player.getCharacter(0)->eliminate();

    assert(player.getLivingCharacterCount() == 1);
    assert(player.hasLivingCharacters());

    player.getCharacter(1)->eliminate();

    assert(player.getLivingCharacterCount() == 0);
    assert(!player.hasLivingCharacters());

    std::cout << "PASS: Living character count\n";
}

int main() {
    testPlayerInitialization();
    testEmptyRoster();
    testInvalidCharacterIndex();
    testNullCharacter();
    testCharacterOwnership();
    testRosterCapacity();
    testLivingCharacterCount();

    std::cout << "\nAll Player tests passed!\n";

    return 0;
}
