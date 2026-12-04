#include "Player.h"
#include "Character.h"

#include <stdexcept>
#include <utility>

Player::Player(int id, const std::string& name)
    : id(id), name(name) {}

Player::~Player() = default;

int Player::getId() const {
    return id;
}

const std::string& Player::getName() const {
    return name;
}

void Player::addCharacter(
    std::unique_ptr<Character> character) {

    if (!character) {
        throw std::invalid_argument("Character cannot be null.");
    }

    if (characters.size() >= 3) {
        throw std::logic_error("Player already has three characters.");
    }

    if (character->getOwnerId() != id) {
        throw std::invalid_argument("Character belongs to another player.");
    }

    characters.push_back(std::move(character));
}

const std::vector<std::unique_ptr<Character>>&
Player::getCharacters() const {
    return characters;
}

Character* Player::getCharacter(int index) {
    if (index < 0 ||
        static_cast<std::size_t>(index) >= characters.size()) {
        return nullptr;
    }

    return characters[index].get();
}

const Character* Player::getCharacter(int index) const {
    if (index < 0 ||
        static_cast<std::size_t>(index) >= characters.size()) {
        return nullptr;
    }

    return characters[index].get();
}

bool Player::hasLivingCharacters() const {
    return getLivingCharacterCount() > 0;
}

int Player::getLivingCharacterCount() const {
    int count = 0;

    for (const auto& character : characters) {
        if (character->isAlive()) {
            ++count;
        }
    }

    return count;
}
