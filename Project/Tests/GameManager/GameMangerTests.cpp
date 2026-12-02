//
// Created by jethr on 12/1/2026.
//
#include <sstream>

#include "doctest.h"
#include "GameManager.hpp"
#include <type_traits>

/*
TEST_CASE("Name of What is being Tested") {
    SUBCASE("Each Part of what is being Tested") {
       Do Test code
            INFO(value);    //shows the values in the test output for debugging, main for loops
            CHECK(bool (result == expected));
        }
    }
}
*/

// _____________________________________________________________________________
// Constructor(s) and destructor
// _____________________________________________________________________________
//Constructor
TEST_CASE("Constructors") {
    SUBCASE("PowerCards = False") {
        GameManager gm(false);
        CHECK(gm.getScoreLimit() == int(GameManager::DEFAULT_SCORE_LIMIT)); // 100
        CHECK(gm.getRoundLimit() == int(GameManager::DEFAULT_ROUND_LIMIT)); // 4
    }
    SUBCASE("PowerCards = True") {
        GameManager gm(true);
        CHECK(gm.getScoreLimit() == int(GameManager::DEFAULT_SCORE_LIMIT)); // 100
        CHECK(gm.getRoundLimit() == int(GameManager::DEFAULT_ROUND_LIMIT)); // 4
    }
}

//Destructor
TEST_CASE("Destructor") {
    SUBCASE("No power Cards") {
        GameManager *gm = new GameManager(false);
        bool didntCrash = false;
        delete gm;
        didntCrash = true;
        CHECK(didntCrash);
    }
    SUBCASE("With power Cards") {
        GameManager *gm = new GameManager(true);
        bool didntCrash = false;
        delete gm;
        didntCrash = true;
        CHECK(didntCrash);
    }
}

//No coping
TEST_CASE("Test Coping cant happen") {
    SUBCASE("with Constructor") {
        CHECK_FALSE(std::is_copy_constructible<GameManager>::value);
    }
    SUBCASE("with =") {
        CHECK_FALSE(std::is_copy_assignable<GameManager>::value);
    }
}

// _____________________________________________________________________________
// setup
// _____________________________________________________________________________
TEST_CASE("SETUP") {
    std::streambuf *oldCin  = std::cin.rdbuf();  // allows to cin automatically
    std::streambuf *oldCout = std::cout.rdbuf(nullptr); // hide the menus (silences count)
    SUBCASE("2 people, round limit on") {
        std::istringstream input1("2\n1\nPlayer1\n1\nPlayer2\n1\n1\n");
        std::cin.rdbuf(input1.rdbuf()); //answers cin (buffer is full)
        GameManager gm(false);
        gm.setup();
        CHECK(gm.getRoundLimit() == int(GameManager::DEFAULT_ROUND_LIMIT)); // 4
        std::istringstream input2("3\n1\nNew1\n1\nNew2\n1\nNew3\n1\n1\n");
        std::cin.rdbuf(input2.rdbuf());
        gm.setup();
        CHECK(gm.getPlayerCount() == 3); //Old players wear deleted
    }
    SUBCASE("2 bots, round limit off") {
        std::istringstream input("2\n2\n2\n2\n1\n");
        std::cin.rdbuf(input.rdbuf());
        GameManager gm(false);
        gm.setup();
        CHECK(gm.getRoundLimit() == 0);
    }
    SUBCASE("invalid inputs are asked again") {
        std::istringstream input("9\nabc\n2\n2\n2\n1\n1\n"); // 9 and abc rejected
        std::cin.rdbuf(input.rdbuf());
        GameManager gm(false);
        gm.setup();
        CHECK(gm.getRoundLimit() == int(GameManager::DEFAULT_ROUND_LIMIT));
    }

    std::cin.rdbuf(oldCin); // fixes cin (global var)
    std::cout.rdbuf(oldCout); // unsilence cout
}

// _____________________________________________________________________________
// play
// _____________________________________________________________________________
TEST_CASE("Play") {
    std::ostringstream output;
    std::streambuf *oldCin  = std::cin.rdbuf();
    std::streambuf *oldCout = std::cout.rdbuf(output.rdbuf());

    SUBCASE("Game Ends and Prints a Winner") {
        std::istringstream input("2\n2\n2\n1\n1\n");
        std::cin.rdbuf(input.rdbuf());
        GameManager gm(true);
        gm.setup();
        gm.setRoundLimit(1);
        gm.play();
        bool didGameEnd = false;
        bool didPrintWinner = false;
        if (output.str().find("################ GAME OVER ################") != std::string::npos) didGameEnd = true;
        if (output.str().find("has won the game!") != std::string::npos
            || output.str().find("It's a tie between") != std::string::npos) didPrintWinner = true;
        CHECK(didGameEnd);
        CHECK(didPrintWinner);
    }

    std::cin.rdbuf(oldCin); // fixes cin (global var)
    std::cout.rdbuf(oldCout); // unsilence cout
}

// _____________________________________________________________________________
// setScoreLimit
// _____________________________________________________________________________

TEST_CASE("setScoreLimit") {
    std::streambuf *oldcerr  = std::cerr.rdbuf(nullptr);


    SUBCASE("valid limits") {
        GameManager gm;
        gm.setScoreLimit(1);
        CHECK(gm.getScoreLimit() == 1);
        gm.setScoreLimit(100);
        CHECK(gm.getScoreLimit() == 100);
        gm.setScoreLimit(200);
        CHECK(gm.getScoreLimit() == 200);
        gm.setScoreLimit(37);
        CHECK(gm.getScoreLimit() == 37);
    }
    SUBCASE("invalid limits") {
        GameManager gm;
        gm.setScoreLimit(0);
        CHECK(gm.getScoreLimit() == int(GameManager::DEFAULT_SCORE_LIMIT));
        gm.setScoreLimit(-1);
        CHECK(gm.getScoreLimit() == int(GameManager::DEFAULT_SCORE_LIMIT));
        gm.setScoreLimit(50);
        gm.setScoreLimit(-20);
        CHECK(gm.getScoreLimit() == 50);
    }

    std::cerr.rdbuf(oldcerr); // unsilence cout
}

// _____________________________________________________________________________
// getScoreLimit
// _____________________________________________________________________________
TEST_CASE("getScoreLimit") {
    SUBCASE("default") {
        GameManager gm;
        CHECK(gm.getScoreLimit() == int(GameManager::DEFAULT_SCORE_LIMIT));
    }
    SUBCASE("last set") {
        GameManager gm;
        gm.setScoreLimit(200);
        gm.setScoreLimit(150);
        CHECK(gm.getScoreLimit() == 150);
    }
}

// _____________________________________________________________________________
// setRoundLimit
// _____________________________________________________________________________
TEST_CASE("setRoundLimit") {
    std::streambuf *oldcerr  = std::cerr.rdbuf(nullptr);

    SUBCASE("valid limits") {
        GameManager gm;
        gm.setRoundLimit(0);
        CHECK(gm.getRoundLimit() == 0);
        gm.setRoundLimit(1);
        CHECK(gm.getRoundLimit() == 1);
        gm.setRoundLimit(4);
        CHECK(gm.getRoundLimit() == 4);
        gm.setRoundLimit(9);
        CHECK(gm.getRoundLimit() == 9);
    }
    SUBCASE("invalid limits") {
        GameManager gm;
        gm.setRoundLimit(-1);
        CHECK(gm.getRoundLimit() == int(GameManager::DEFAULT_ROUND_LIMIT));
        gm.setRoundLimit(2);
        gm.setRoundLimit(-7);
        CHECK(gm.getRoundLimit() == 2);
    }

    std::cerr.rdbuf(oldcerr);
}

// _____________________________________________________________________________
// getRoundLimit
// _____________________________________________________________________________
TEST_CASE("getRoundLimit") {
    SUBCASE("default") {
        GameManager gm;
        CHECK(gm.getRoundLimit() == int(GameManager::DEFAULT_ROUND_LIMIT));
    }
    SUBCASE("last set") {
        GameManager gm;
        gm.setRoundLimit(0);
        gm.setRoundLimit(3);
        CHECK(gm.getRoundLimit() == 3);
    }
}



