#ifndef GAME_H
#define GAME_H

#include "Player.h"
#include <cstddef>
#include <memory>
#include <string>

class Character;
class Battlefield;
class Position;
class CombatSystem;

class Game {
private:
    Player players[2];
    std::unique_ptr<Battlefield> battlefield;
    std::unique_ptr<CombatSystem> combatSystem;

    int currentPlayerIndex;
    int turnNumber;
    bool gameOver;
    Character* activeCharacter;
    bool movedThisTurn;
    bool actedThisTurn;

public:
    Game();
    ~Game();

    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;

    void initialize();
    void beginTurn();
    void selectCharacter(int index);
    bool hasMoved() const;
    bool hasActed() const;
    void markMoved();
    void moveActiveCharacter(const Position& destination);
    void markActed();
    void attackWithActiveCharacter(Character& target);
    void useActiveSpecialAbility(Character* target = nullptr);
    void useActiveCharacterItem(std::size_t index);
    void transferActiveCharacterItem(
        std::size_t index, Character& recipient
    );
    void defendWithActiveCharacter();
    void passTurn();
    Character* getActiveCharacter();
    const Character* getActiveCharacter() const;
    void endTurn();

    bool checkVictory() const;
    int getWinnerId() const;
    bool isGameOver() const;

    Player& getCurrentPlayer();
    const Player& getCurrentPlayer() const;

    Player& getPlayer(int index);
    const Player& getPlayer(int index) const;

    int getTurnNumber() const;
    int getCurrentPlayerIndex() const;

    Battlefield& getBattlefield();
    const Battlefield& getBattlefield() const;

    CombatSystem& getCombatSystem();
    const CombatSystem& getCombatSystem() const;
};

#endif
