#ifndef CONSOLEUI_H
#define CONSOLEUI_H

#include <iostream>
#include <string>

class Game;
class Inventory;

class ConsoleUI {
private:
    std::istream& in;
    std::ostream& out;

    // Reads and validates numerical input.
    int readNumber(const std::string& prompt,
                   int minimum, int maximum);

    // Displays the battlefield and game information.
    void display(const Game& game) const;

    // Displays character statistics.
    void displayCharacters(const Game& game) const;

    // Displays inventory information.
    void displayInventory(const Inventory& inventory) const;

    // Handles action selection.
    bool chooseAction(Game& game);

    // Manages one player's turn.
    bool playTurn(Game& game);

public:
    // Constructor for console input and output.
    ConsoleUI(std::istream& input, std::ostream& output);

    // Starts and manages the game interface.
    void run();
};

#endif