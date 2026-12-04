#ifndef PLAYER_H
#define PLAYER_H

#include <string>
#include <vector>
#include <memory>

class Character;

class Player {
private:
    int id;
    std::string name;
    std::vector<std::unique_ptr<Character>> characters;

public:
    Player(int id, const std::string& name);
    ~Player();

    Player(const Player&) = delete;
    Player& operator=(const Player&) = delete;

    int getId() const;
    const std::string& getName() const;

    void addCharacter(std::unique_ptr<Character> character);

    const std::vector<std::unique_ptr<Character>>&
    getCharacters() const;

    Character* getCharacter(int index);
    const Character* getCharacter(int index) const;

    bool hasLivingCharacters() const;
    int getLivingCharacterCount() const;
};

#endif
