// Full production integration checks. No tests/stubs headers, no graphical dependency.
#include "Game.h"
#include "Character.h"
#include "Warrior.h"
#include "Archer.h"
#include "Mage.h"
#include "Battlefield.h"
#include "CombatSystem.h"
#include "Inventory.h"
#include "Position.h"

#include <algorithm>
#include <cstdlib>
#include <exception>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

namespace {
int passed = 0;

void check(bool condition, const std::string& message) {
    if (!condition) throw std::runtime_error(message);
}

template<class F>
void rejects(F fn, const std::string& why) {
    bool rejected = false;
    try { fn(); }
    catch (const std::exception&) { rejected = true; }
    check(rejected, "Expected rejection: " + why);
}

void report(const std::string& label) {
    ++passed;
    std::cout << "PASS: " << label << '\n';
}

Character& unit(Game& g, int player, int index) {
    Character* ptr = g.getPlayer(player).getCharacter(index);
    check(ptr != nullptr, "Missing unit");
    return *ptr;
}

// Used only for isolated encounter setup, not for the normal-start autoplay.
void relocate(Game& g, Character& character, Position to) {
    check(!g.getBattlefield().isObstacle(to) &&
          !g.getBattlefield().isOccupied(to), "Target test square must be free");
    g.getBattlefield().removeCharacter(character);
    character.setPosition(to);
    g.getBattlefield().placeCharacter(character);
}

void testInitialState() {
    Game g;
    g.initialize();
    check(g.getTurnNumber() == 1 && g.getCurrentPlayerIndex() == 0, "Initial turn wrong");
    check(!g.isGameOver(), "Game prematurely ended");
    for (int p = 0; p < 2; ++p) {
        check(g.getPlayer(p).getLivingCharacterCount() == 3, "Each player needs 3 characters");
        check(unit(g,p,0).getType()=="Warrior" && unit(g,p,0).getHealth()==100, "Warrior stats");
        check(unit(g,p,1).getType()=="Archer" && unit(g,p,1).getHealth()==70, "Archer stats");
        check(unit(g,p,2).getType()=="Mage" && unit(g,p,2).getHealth()==60, "Mage stats");
        check(unit(g,p,0).getInventory().getItemCount()==1 &&
              unit(g,p,1).getInventory().getItemCount()==1 &&
              unit(g,p,2).getInventory().getItemCount()==0, "Starting potions");
    }
    check(g.getBattlefield().isObstacle(Position(2,3)) &&
          g.getBattlefield().isObstacle(Position(4,4)), "Obstacles missing");
    check(g.getBattlefield().getCharacterAt(Position(0,0))==&unit(g,0,0), "P1 placement");
    check(g.getBattlefield().getCharacterAt(Position(7,7))==&unit(g,1,2), "P2 placement");
    report("Normal 8x8 setup, characters, stats, obstacles, inventories");
}

void testMoveAndRetry() {
    Game g; g.initialize();
    g.selectCharacter(0);
    rejects([&]{g.moveActiveCharacter(Position(0,1));}, "occupied destination");
    rejects([&]{g.moveActiveCharacter(Position(-1,0));}, "out of bounds");
    rejects([&]{g.moveActiveCharacter(Position(3,0));}, "exceeds movement range");
    check(g.getTurnNumber()==1 && !g.hasMoved(), "Invalid move consumed turn");
    g.moveActiveCharacter(Position(2,0));
    check(g.hasMoved() && unit(g,0,0).getPosition()==Position(2,0), "Legal 2-square move failed");
    rejects([&]{g.moveActiveCharacter(Position(3,0));}, "second move");
    g.passTurn();
    check(g.getCurrentPlayerIndex()==1 && g.getTurnNumber()==2, "Turn did not alternate");
    report("Movement bounds, occupied squares, single move, retry, turn switch");
}

void testRealInventory() {
    Game g; g.initialize();
    Character& warrior=unit(g,0,0);
    Character& archer=unit(g,0,1);
    g.selectCharacter(0);
    rejects([&]{g.useActiveCharacterItem(0);}, "potion at full health");
    check(warrior.getInventory().getItemCount()==1 && g.getTurnNumber()==1,
          "Failed potion must remain in inventory and keep turn");
    g.transferActiveCharacterItem(0,archer);
    check(warrior.getInventory().isEmpty() && archer.getInventory().getItemCount()==2,
          "Adjacent item transfer failed");
    check(g.getCurrentPlayerIndex()==1, "Transfer must finish action");
    g.selectCharacter(0);g.passTurn();
    archer.setHealth(35);
    g.selectCharacter(1);g.useActiveCharacterItem(0);
    check(archer.getHealth()==65 && archer.getInventory().getItemCount()==1,
          "Potion should heal 30 and consume exactly one item");
    report("Full-health rejection, real transfer, healing, consumption");
}

void testMageHeal() {
    Game g;g.initialize();
    Character& ally=unit(g,0,0);
    Mage* mage=dynamic_cast<Mage*>(&unit(g,0,2));
    check(mage!=nullptr,"Mage polymorphism");
    ally.setHealth(40);
    g.selectCharacter(2);g.useActiveSpecialAbility(&ally);
    check(ally.getHealth()==60 && mage->getHealsRemaining()==1, "First Mage heal (20 HP)");
    g.selectCharacter(2);g.passTurn();
    g.selectCharacter(2);g.useActiveSpecialAbility(&ally);
    check(ally.getHealth()==80 && mage->getHealsRemaining()==0, "Second Mage heal");
    g.selectCharacter(2);g.passTurn();
    g.selectCharacter(2);
    rejects([&]{g.useActiveSpecialAbility(&ally);}, "third Mage heal");
    check(g.getCurrentPlayerIndex()==0 && mage->getHealsRemaining()==0, "Failed heal consumed turn");
    report("Mage heals 20 HP at range 2, twice only, failed heal preserves turn");
}

void testShieldAndDefend() {
    Game g;g.initialize();
    Character& blueWarrior=unit(g,0,0);
    Character& redWarrior=unit(g,1,0);
    Warrior* w=dynamic_cast<Warrior*>(&blueWarrior);
    check(w!=nullptr,"Warrior polymorphism");
    relocate(g, redWarrior, Position(1,0));
    g.selectCharacter(0);g.useActiveSpecialAbility();
    check(w->isShieldActive(),"Warrior shield activation");
    g.selectCharacter(0);g.attackWithActiveCharacter(blueWarrior);
    check(blueWarrior.getHealth()==88 && !w->isShieldActive(),
          "Shield should halve 25 to 12 damage and expire on hit");
    g.selectCharacter(0);g.defendWithActiveCharacter();
    check(blueWarrior.isDefending(), "Defend not enabled");
    g.selectCharacter(0);g.attackWithActiveCharacter(blueWarrior);
    check(blueWarrior.getHealth()==70 && !blueWarrior.isDefending(),
          "Defend should reduce 25 damage by 25% (18 taken), then expire");
    report("Real attacks through Shield and Defend; duration and reduction");
}

void testArcherCooldown() {
    Game g;g.initialize();
    Archer* blueArcher=dynamic_cast<Archer*>(&unit(g,0,1));
    Character& target=unit(g,1,0);
    check(blueArcher!=nullptr, "Archer polymorphism");
    relocate(g,target,Position(1,1));
    g.selectCharacter(1);g.useActiveSpecialAbility(&target);
    check(target.getHealth()==65 && blueArcher->getPowerShotCooldown()==2,
          "Power Shot should do 35 and be unavailable for two future Archer turns");
    g.selectCharacter(0);g.passTurn();
    g.selectCharacter(1);rejects([&]{g.useActiveSpecialAbility(&target);},"Power Shot first cooldown turn");
    g.passTurn();
    g.selectCharacter(0);g.passTurn();
    g.selectCharacter(1);rejects([&]{g.useActiveSpecialAbility(&target);},"Power Shot second cooldown turn");
    g.passTurn();
    g.selectCharacter(0);g.passTurn();
    g.selectCharacter(1);g.useActiveSpecialAbility(&target);
    check(target.getHealth()==30, "Power Shot should be available on following Archer turn");
    report("Archer Power Shot damage, two intervening cooldown turns");
}

void testAttackAndVictory() {
    Game g;g.initialize();
    Character& redWarrior=unit(g,1,0);
    Character& redArcher=unit(g,1,1);
    Character& redMage=unit(g,1,2);
    // Accelerate to a near-complete match: preserve real attack and victory mechanisms.
    redArcher.setHealth(0);g.getBattlefield().removeCharacter(redArcher);
    redMage.setHealth(0);g.getBattlefield().removeCharacter(redMage);
    relocate(g,redWarrior,Position(1,0));
    redWarrior.setHealth(20);
    g.selectCharacter(0);g.attackWithActiveCharacter(redWarrior);
    check(!redWarrior.isAlive(),"Final hit failed to eliminate target");
    check(g.getBattlefield().getCharacterAt(Position(1,0))==nullptr,"Dead unit remains on board");
    check(g.isGameOver() && g.getWinnerId()==1,"Victory was not detected");
    rejects([&]{g.selectCharacter(0);},"actions after game over");
    report("Real finishing attack, removal, winner, terminated game");
}

// Simple deterministic bot; starts with the *unmodified* official setup.
// It chooses legal movement, then normal attacks, via public Game APIs.
// This is a smoke test for a complete match, not a demonstration of strong AI.
bool lineClearAfterMove(const Battlefield& board, const Character& mover,
                        Position destination, const Character& target) {
    const Position end=target.getPosition();
    if (!(destination.getRow()==end.getRow() || destination.getColumn()==end.getColumn()))
        return false;
    const int dr=(end.getRow()>destination.getRow())-(end.getRow()<destination.getRow());
    const int dc=(end.getColumn()>destination.getColumn())-(end.getColumn()<destination.getColumn());
    for(int r=destination.getRow()+dr,c=destination.getColumn()+dc;
        r!=end.getRow() || c!=end.getColumn();r+=dr,c+=dc) {
        const Position p(r,c);
        if(board.isObstacle(p)) return false;
        const Character* occupant=board.getCharacterAt(p);
        if(occupant && occupant!=&mover) return false;
    }
    return true;
}

struct MoveChoice {
    int index=-1;
    Position destination{0,0};
    Character* target=nullptr;
    int distance=std::numeric_limits<int>::max();
    int score=std::numeric_limits<int>::min();
};

MoveChoice chooseTurn(Game& game) {
    MoveChoice bestAttack;
    MoveChoice bestAdvance;
    const Battlefield& board=game.getBattlefield();
    const int current=game.getCurrentPlayerIndex();
    const auto& allies=game.getPlayer(current).getCharacters();
    const auto& enemies=game.getPlayer(1-current).getCharacters();
    for(int i=0;i<static_cast<int>(allies.size());++i) {
        Character& actor=*allies[i];
        if(!actor.isAlive()) continue;
        const Position origin=actor.getPosition();
        int oldDistance=100;
        for(const auto& enemy:enemies)
            if(enemy->isAlive()) oldDistance=std::min(oldDistance,origin.distanceTo(enemy->getPosition()));
        for(int r=0;r<8;++r)for(int c=0;c<8;++c) {
            Position dest(r,c);
            if(dest!=origin && !board.canMove(actor,dest)) continue;
            int nearest=100;
            Character* vulnerable=nullptr;
            int lowestHP=10000;
            for(const auto& enemy:enemies) {
                if(!enemy->isAlive())continue;
                const int dist=dest.distanceTo(enemy->getPosition());
                nearest=std::min(nearest,dist);
                if(dist<=actor.getAttackRange() &&
                   lineClearAfterMove(board,actor,dest,*enemy) &&
                   enemy->getHealth()<lowestHP) {
                    vulnerable=enemy.get();lowestHP=enemy->getHealth();
                }
            }
            const int steps=origin.distanceTo(dest);
            if(vulnerable) {
                // Prefer eliminating weak targets, using fewer move steps.
                const int attackScore=100000-10*lowestHP-steps;
                if(attackScore>bestAttack.score) {
                    bestAttack.index=i;bestAttack.destination=dest;
                    bestAttack.target=vulnerable;bestAttack.score=attackScore;
                }
            }
            // Move toward opponent, preferring substantial progress each turn.
            const int gain=oldDistance-nearest;
            const int advanceScore=100*gain-nearest*2-steps;
            if(advanceScore>bestAdvance.score) {
                bestAdvance.index=i;bestAdvance.destination=dest;
                bestAdvance.distance=nearest;bestAdvance.score=advanceScore;
            }
        }
    }
    return bestAttack.index>=0 ? bestAttack : bestAdvance;
}

void testCompleteMatchFromInitialBoard() {
    Game game;game.initialize();
    const int limit=350;
    int moves=0,attacks=0;
    for(int turn=0;turn<limit && !game.isGameOver();++turn) {
        MoveChoice choice=chooseTurn(game);
        check(choice.index>=0,"Automated match could not select a living character");
        game.selectCharacter(choice.index);
        Character& actor=*game.getActiveCharacter();
        if(choice.destination!=actor.getPosition()) {
            game.moveActiveCharacter(choice.destination);
            ++moves;
        }
        if(choice.target && game.getCombatSystem().canAttack(actor,*choice.target,game.getBattlefield())) {
            game.attackWithActiveCharacter(*choice.target);
            ++attacks;
        } else {
            game.passTurn();
        }
    }
    check(game.isGameOver(), "Automated normal-start match did not finish within 350 turns; bot may be stuck or rules may block play");
    check(game.getWinnerId()==1 || game.getWinnerId()==2,"No winner after complete match");
    check(moves>0 && attacks>0,"Full match must contain movement and combat");
    std::cout << "INFO: Normal-start simulation: " << game.getTurnNumber()
              << " turns, " << moves << " moves, " << attacks
              << " attacks, Player " << game.getWinnerId() << " wins\n";
    report("Complete two-player match from untouched starting board");
}
}

int main(int argc,char** argv) {
    try {
        testInitialState();
        testMoveAndRetry();
        testRealInventory();
        testMageHeal();
        testShieldAndDefend();
        testArcherCooldown();
        testAttackAndVictory();
        if(argc>1 && std::string(argv[1])=="--autoplay")testCompleteMatchFromInitialBoard();
        std::cout << "\n" << passed << " production integration groups passed.\n";
        return 0;
    } catch(const std::exception& e) {
        std::cerr << "\nFAIL after " << passed << " passing groups: " << e.what() << '\n';
        return 1;
    }
}
