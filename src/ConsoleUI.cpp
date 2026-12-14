#include "ConsoleUI.h"
#include "Exceptions.h"
#include "Game.h"
#include "Archer.h"
#include "Battlefield.h"
#include "Mage.h"
#include "Warrior.h"
#include "Inventory.h"

#include <iostream>
#include <sstream>

ConsoleUI::ConsoleUI(std::istream& input, std::ostream& output)
    : in(input), out(output) {}

int ConsoleUI::readNumber(const std::string& prompt, int minimum, int maximum) {
    while (true) {
        out << prompt << " > " << std::flush;
        std::string line;
        if (!std::getline(in, line)) return -1;

        std::istringstream parser(line);
        parser >> std::ws;
        if (parser.peek() == 'q' || parser.peek() == 'Q') {
            parser.get();
            if ((parser >> std::ws).eof()) return -1;
        } else {
            int value;
            char extra;
            if ((parser >> value) && !(parser >> extra)
                && value >= minimum && value <= maximum) {
                return value;
            }
        }
        out << "Enter a whole number from " << minimum << " to " << maximum
            << " or Q to quit.\n";
    }
}

namespace {
std::string ability(const Character& unit) {
    if (unit.getType() == "Warrior") return "Shield";
    if (unit.getType() == "Archer") return "Power Shot";
    return "Heal";
}
}

void ConsoleUI::displayInventory(const Inventory& inventory) const {
    // The current game has only one item type.
    out << "  Potions " << inventory.getItemCount() << "/3";
}

void ConsoleUI::displayCharacters(const Game& game) const {
    for (int i = 0; i < 2; ++i) {
        const Player& player = game.getPlayer(i);
        out << '\n' << player.getName() << '\n';
        int number = 1;
        for (const auto& unit : player.getCharacters()) {
            out << number++ << ". " << unit->getName() << "  HP " << unit->getHealth()
                << '/' << unit->getMaxHealth();
            if (!unit->isAlive()) {
                out << "  Eliminated\n";
                continue;
            }
            out << "  " << unit->getPosition() << "  ATK " << unit->getAttackStrength()
                << "  Move " << unit->getMovementRange() << "  Range " << unit->getAttackRange();
            displayInventory(unit->getInventory());
            if (unit->isDefending()) out << "  Defending";
            if (const auto* warrior = dynamic_cast<const Warrior*>(unit.get())) {
                if (warrior->isShieldActive()) out << "  Shield active";
            } else if (const auto* archer = dynamic_cast<const Archer*>(unit.get())) {
                out << "  Power Shot cooldown " << archer->getPowerShotCooldown();
            } else if (const auto* mage = dynamic_cast<const Mage*>(unit.get())) {
                out << "  Heals left " << mage->getHealsRemaining();
            }
            out << '\n';
        }
    }
}

void ConsoleUI::display(const Game& game) const {
    out << "\nTurn " << game.getTurnNumber() << "    " << game.getCurrentPlayer().getName()
        << "\n\n" << game.getBattlefield()
        << "W A M = Player 1    w a m = Player 2    X = obstacle    . = empty\n";
    displayCharacters(game);
}

bool ConsoleUI::chooseAction(Game& game) {
    Character& unit = *game.getActiveCharacter();
    out << "\n" << unit.getName() << "  " << unit.getPosition() << '\n';
    if (!game.hasMoved()) out << "1. Move   ";
    out << "2. Attack   3. " << ability(unit) << "   4. Use potion\n"
        << "5. Transfer item   6. Defend   7. Pass   8. View board and teams\n";
    const int option = readNumber("Choose an action", game.hasMoved() ? 2 : 1, 8);
    if (option == -1) return false;

    const auto count = unit.getInventory().getItemCount();
    if ((option == 4 || option == 5) && count == 0)
        throw InvalidActionException("This character has no items.");
    if (option == 4 && unit.getHealth() == unit.getMaxHealth())
        throw InvalidActionException("Already at maximum health.");

    Character* target = nullptr;
    if (option == 1 || option == 2 || option == 5 ||
        (option == 3 && unit.getType() != "Warrior")) {
        if (option == 1) out << "Destination";
        else if (option == 5) out << "Adjacent ally";
        else if (option == 3 && unit.getType() == "Mage") out << "Ally or yourself";
        else out << "Enemy";
        out << " (0-7)\n";
        int row = readNumber("Row", 0, 7);
        if (row == -1) return false;
        int col = readNumber("Column", 0, 7);
        if (col == -1) return false;
        Position square(row, col);
        if (option == 1) {
            game.moveActiveCharacter(square);
            out << "Moved to " << square << ".\n";
            display(game);
            return true;
        }
        target = game.getBattlefield().getCharacterAt(square);
        if (!target) throw InvalidActionException("No character on that square.");
    }

    // Player retains ownership even after removal from the battlefield.
    const int oldHealth = target ? target->getHealth() : unit.getHealth();
    switch (option) {
        case 2:
            game.attackWithActiveCharacter(*target);
            out << unit.getName() << " attacked.\n";
            break;
        case 3:
            game.useActiveSpecialAbility(target);
            out << unit.getName() << " used " << ability(unit) << ".\n";
            break;
        case 4:
            game.useActiveCharacterItem(0);
            out << "Potion used. HP " << oldHealth << " -> " << unit.getHealth() << '\n';
            break;
        case 5:
            game.transferActiveCharacterItem(0, *target);
            out << "Transferred a potion to " << target->getName() << ".\n";
            break;
        case 6:
            game.defendWithActiveCharacter();
            out << unit.getName() << " is defending.\n";
            break;
        case 7:
            game.passTurn();
            out << "Turn passed.\n";
            break;
        case 8:
            display(game);
            break;
    }
    if (target && option != 5) {
        out << "Player " << target->getOwnerId() << " " << target->getName()
            << " HP " << oldHealth << " -> " << target->getHealth() << '\n';
        if (!target->isAlive()) out << target->getName() << " was eliminated.\n";
    }
    return true;
}

bool ConsoleUI::playTurn(Game& game) {
    game.beginTurn();
    display(game);
    // Selection starts character effects once. Invalid actions keep that selection.
    while (!game.getActiveCharacter()) {
        int choice = readNumber("\nChoose your character (1-3)", 1, 3);
        if (choice == -1) return false;
        try {
            game.selectCharacter(choice - 1);
        } catch (const std::logic_error& error) {
            out << error.what() << '\n';
        }
    }
    // Successful actions clear the active character in Game::endTurn().
    while (game.getActiveCharacter()) {
        try {
            if (!chooseAction(game)) return false;
        } catch (const InvalidMoveException& error) {
            out << "Invalid move. " << error.what() << '\n';
        } catch (const InvalidActionException& error) {
            out << "Invalid action. " << error.what() << '\n';
        } catch (const std::logic_error& error) {
            out << error.what() << " Try again.\n";
        } catch (const std::runtime_error& error) {
            out << error.what() << " Check range, path and obstacles.\n";
        }
    }
    return true;
}

void ConsoleUI::run() {
    out << "BATTLE FOR THE KINGDOM\nEnter Q at any prompt to quit.\n";
    while (readNumber("\n1. Start a new game   2. Exit", 1, 2) == 1) {
        Game game;
        game.initialize();
        while (!game.isGameOver()) {
            if (!playTurn(game)) return;
        }
        display(game);
        out << "\nPlayer " << game.getWinnerId() << " wins!\n";
    }
}
