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

int main() {
    testPlayerInitialization();
    testEmptyRoster();
    testInvalidCharacterIndex();
    testNullCharacter();

    std::cout << "\nAll Player tests passed!\n";

    return 0;
}
