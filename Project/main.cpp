//
// Created by Dimitris on 11/28/2026.
//
#include <iostream>
#include "GameManager/GameManager.hpp"

int main() {
    std::cout << "=========================================\n"
              << "        RAT-A-TAT CAT  (ENSC 251)\n"
              << "=========================================\n";

    bool playAgain = true;
    while (playAgain) {
        std::cout << "\nWhich game do you want to play?\n"
                  << "1) Minimum game (no power cards, 42 card deck)\n"
                  << "2) Full game (Jack = Peek, Queen = Swap, King = Draw 2)\n";
        bool powerCards = (Player::readInt(1, 2) == 2);

        //one game, then play again or quit
        GameManager game(powerCards);
        game.setup();
        game.play();

        std::cout << "\nPress 1 to play again or 2 to quit.\n";
        playAgain = (Player::readInt(1, 2) == 1);
    }

    std::cout << "Thanks for playing!\n";
    return 0;
}
