#include "ConsoleUI.h"
#include <iostream>
#include <exception>

int main() {
    try {
        // Create the console interface.
        ConsoleUI ui(std::cin, std::cout);

        // Start the game.
        ui.run();

        return 0;
    }
    catch (const std::exception& error) {
        // Handle unexpected errors.
        std::cerr << "Unable to continue the game: "
                  << error.what() << '\n';

        return 1;
    }
}