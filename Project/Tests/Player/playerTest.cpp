//
// Skeleton created by jethr on 12/1/2026.
//

//
// Tests created by ayden on 12/1/2026.
//


//Template:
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

#include "player.hpp"
#include <iostream>
#include <sstream>
#include <cstdlib>
#include "doctest.h"

// _____________________________________________________________________________
// Constructor(s) and destructor
// _____________________________________________________________________________

Player defaultPlayer; // p2 . Nothing to test for now
Player namedPlayer("p1"); // p1. Nothing to test for now

// _____________________________________________________________________________
// getName
// _____________________________________________________________________________
TEST_CASE("getName") {
    SUBCASE("named") {
        std::string getNameTest = namedPlayer.getName();
        INFO(getNameTest);
        CHECK(getNameTest == "p1");
    }
}
// _____________________________________________________________________________
// setName
// _____________________________________________________________________________
TEST_CASE("setName") {
    SUBCASE("default") {
        defaultPlayer.setName("p2");
        INFO(defaultPlayer.getName());
        CHECK(defaultPlayer.getName() == "p2");
    }
    SUBCASE("named") {
        namedPlayer.setName("p1upd");
        INFO(namedPlayer.getName());
        CHECK(namedPlayer.getName() == "p1upd");
    }
}
// _____________________________________________________________________________
// getHand
// _____________________________________________________________________________
TEST_CASE("getHand") {
    SUBCASE("default") {
        defaultPlayer.getHand().printRevealed(std::cout);
    }
    SUBCASE("named") {
        namedPlayer.getHand().printRevealed(std::cout);
    }
}
// _____________________________________________________________________________
// getHand + const getHand
// _____________________________________________________________________________
TEST_CASE("const getHand") {
    SUBCASE("default") {
        const Player& constp2ref = defaultPlayer; // create const reference
        constp2ref.getHand().printRevealed(std::cout);
    }
    SUBCASE("named") {
        const Player& constp1ref = namedPlayer; // repeat for named player
        constp1ref.getHand().printRevealed(std::cout);
    }
}
// _____________________________________________________________________________
// getTotalScore
// _____________________________________________________________________________
TEST_CASE("getTotalScore") {
    SUBCASE("default") {
        CHECK(defaultPlayer.getTotalScore() == 0);
    }
    SUBCASE("named") {
        CHECK(namedPlayer.getTotalScore() == 0);
    }
}
// _____________________________________________________________________________
// getIsOut
// _____________________________________________________________________________
TEST_CASE("isOut") {
    SUBCASE("default") {
        CHECK_FALSE(defaultPlayer.getIsOut());
    }
    SUBCASE("named") {
        CHECK_FALSE(namedPlayer.getIsOut());
    }
}
// _____________________________________________________________________________
// isBot
// _____________________________________________________________________________
TEST_CASE("isBot") {
    SUBCASE("default") {
        CHECK_FALSE(defaultPlayer.isBot());
    }
    SUBCASE("named") {
        CHECK_FALSE(namedPlayer.isBot());
    }
}
// _____________________________________________________________________________
// whichDeck
// whole test uses defaultPlayer
// _____________________________________________________________________________
TEST_CASE("whichDeck") {

    Card topDiscard{};
    std::streambuf* originalStream = std::cin.rdbuf(); // displace original cin.rdbuf()

    SUBCASE("1: discard pile") {
        std::istringstream fakeInput("1\n"); // create new istringstream
        std::cin.rdbuf(fakeInput.rdbuf()); // set to cin.rdbuf()
        CHECK(defaultPlayer.whichDeck(topDiscard) == DeckChoice::DiscardPile);
    }

    SUBCASE("2: draw pile") {
        std::istringstream fakeInput("2\n"); // create new istringstream
        std::cin.rdbuf(fakeInput.rdbuf()); // set to cin.rdbuf()
        CHECK(defaultPlayer.whichDeck(topDiscard) == DeckChoice::DrawPile);
    }

    SUBCASE("invalid input: prompt again") {
        std::istringstream fakeInput("3\n2\n"); // create new istringstream
        std::cin.rdbuf(fakeInput.rdbuf()); // set to cin.rdbuf()
        CHECK(defaultPlayer.whichDeck(topDiscard) == DeckChoice::DrawPile);
    }

    std::cin.rdbuf(originalStream); // revert back to original cin.rdbuf()
}
// _____________________________________________________________________________
// swapCardPos
// _____________________________________________________________________________
TEST_CASE("swapCardPos") {
    Card card{};
    std::streambuf* originalStream = std::cin.rdbuf(); // displace original cin.rdbuf()

    SUBCASE("!mustreplace (may discard) with 0 (discard)") {
        std::istringstream fakeInput("0\n"); // create new istringstream
        std::cin.rdbuf(fakeInput.rdbuf()); // set to cin.rdbuf()
        CHECK(defaultPlayer.swapCardPos(card, false) == 0);
    }
    SUBCASE("!mustreplace non discard case (input 1-4)") {
        std::istringstream fakeInput("1\n"); // create new istringstream
        std::cin.rdbuf(fakeInput.rdbuf()); // set to cin.rdbuf()
        CHECK(defaultPlayer.swapCardPos(card, false) == 1);
    }
    SUBCASE("mustreplace (no discard allowed. invalid input causes reprompt)") {
        std::istringstream fakeInput("0\n4\n"); // create new istringstream
        std::cin.rdbuf(fakeInput.rdbuf()); // set to cin.rdbuf()
        CHECK(defaultPlayer.swapCardPos(card, true) == 4);
    }

    std::cin.rdbuf(originalStream);
}
// _____________________________________________________________________________
// swapCardWith
// _____________________________________________________________________________
TEST_CASE("swapCardWith") {
    std::streambuf* originalStream = std::cin.rdbuf(); // displace original cin.rdbuf()

    SUBCASE("valid input (1 or 2)") {
        std::istringstream fakeInput("1\n"); // create new istringstream
        std::cin.rdbuf(fakeInput.rdbuf()); // set to cin.rdbuf()
        CHECK(defaultPlayer.swapCardWith() == 1);
    }
    SUBCASE("invalid input (non 1 or 2)") {
        std::istringstream fakeInput("5\n2\n"); // create new istringstream
        std::cin.rdbuf(fakeInput.rdbuf()); // set to cin.rdbuf()
        CHECK(defaultPlayer.swapCardWith() == 2);
    }

    std::cin.rdbuf(originalStream);
}
// _____________________________________________________________________________
// choosePosition
// _____________________________________________________________________________
TEST_CASE("choosePosition") {
    std::streambuf* originalStream = std::cin.rdbuf(); // displace original cin.rdbuf()

    SUBCASE("valid input (in [1, 4])") {
        std::istringstream fakeInput("3\n"); // create new istringstream
        std::cin.rdbuf(fakeInput.rdbuf()); // set to cin.rdbuf()
        CHECK(defaultPlayer.choosePosition("enter a number between 1 and 4") == 3);
    }
    SUBCASE("invalid input (outside [1, 4])") {
        std::istringstream fakeInput("0\n2\n"); // create new istringstream
        std::cin.rdbuf(fakeInput.rdbuf()); // set to cin.rdbuf()
        CHECK(defaultPlayer.choosePosition("enter a number between 1 and 4") == 2);
    }

    std::cin.rdbuf(originalStream);
}
// _____________________________________________________________________________
// chooseOpponent
// _____________________________________________________________________________
TEST_CASE("chooseOpponent") {
    const int numPlayers = 3;
    const int self = 0;
    Player p1, p2, p3;
    Player* players[] = {&p1, &p2, &p3};
    p3.addScore(1);
    p3.updateIsOut(1);  // p3 is out to test isOut check

    std::streambuf* originalStream = std::cin.rdbuf(); // displace original cin.rdbuf()
    
    SUBCASE("self swap (invalid)") {
        std::istringstream fakeInput("1\n2\n"); // create new istringstream
        std::cin.rdbuf(fakeInput.rdbuf()); // set to cin.rdbuf()
        CHECK(p1.chooseOpponent(players, numPlayers, self) == 1);
    }
    SUBCASE("swap with a player who's out (invalid)") {
        std::istringstream fakeInput("3\n2\n"); // create new istringstream
        std::cin.rdbuf(fakeInput.rdbuf()); // set to cin.rdbuf()
        CHECK(p1.chooseOpponent(players, numPlayers, self) == 1);
    }
    SUBCASE("swap with a valid player") {
        std::istringstream fakeInput ("2\n"); // create new istringstream
        std::cin.rdbuf(fakeInput.rdbuf()); // set to cin.rdnbuf()
        CHECK(p1.chooseOpponent(players, numPlayers, self) == 1);
    }

    std::cin.rdbuf(originalStream);
}
// _____________________________________________________________________________
// askYesNo
// _____________________________________________________________________________
TEST_CASE("askYesNo") {
    std::streambuf* originalStream = std::cin.rdbuf();

    SUBCASE("yes (1)") {
        std::istringstream fakeInput("1\n");
        std::cin.rdbuf(fakeInput.rdbuf());
        CHECK(defaultPlayer.askYesNo("sample question") == true);
    }
    SUBCASE("no (2)") {
        std::istringstream fakeInput("2\n");
        std::cin.rdbuf(fakeInput.rdbuf());
        CHECK(defaultPlayer.askYesNo("sample question") == false);
    }

    std::cin.rdbuf(originalStream);
}
// _____________________________________________________________________________
// knock
// _____________________________________________________________________________
TEST_CASE("knock") {
    std::streambuf* originalStream = std::cin.rdbuf(); // displace original cin.rdbuf()

    SUBCASE("end turn (1)") {
        std::istringstream fakeInput("1\n"); // create new istringstream
        std::cin.rdbuf(fakeInput.rdbuf()); // set to cin.rdbuf()
        CHECK(defaultPlayer.knock() == false);
    }
    SUBCASE("knock (2)") {
        std::istringstream fakeInput("2\n"); // create new istringstream
        std::cin.rdbuf(fakeInput.rdbuf()); // set to cin.rdbuf()
        CHECK(defaultPlayer.knock() == true);
    }

    std::cin.rdbuf(originalStream);
}
// _____________________________________________________________________________
// addScore
// _____________________________________________________________________________
TEST_CASE("addScore") {
    const int roundScore = 1;
    defaultPlayer.addScore(roundScore);
    CHECK(defaultPlayer.getTotalScore() == roundScore);
    CHECK(defaultPlayer.getWorstRound() == roundScore);
}
// _____________________________________________________________________________
// recordFirstTurnKnock
// _____________________________________________________________________________
TEST_CASE("recordFirstTurnKnock") {
    SUBCASE("koft = true, grace round") {
        CHECK(defaultPlayer.recordFirstTurnKnock(true) == 0);
    }
    SUBCASE("koft = true beyond grace round") {
        CHECK(defaultPlayer.recordFirstTurnKnock(true) == 2);
    }
    SUBCASE("koft = false resets streak") {
        CHECK(defaultPlayer.recordFirstTurnKnock(false) == 0);
    }
}
// _____________________________________________________________________________
// updateIsOut
// _____________________________________________________________________________
TEST_CASE("updateIsOut") {
    defaultPlayer.addScore(2); // totalScore is now 3 (1 from addScore test + 2)

    SUBCASE("totalScore >= scoreLimit (player is out)") {
        defaultPlayer.updateIsOut(3);
        CHECK(defaultPlayer.getIsOut() == true);
    }
    SUBCASE("totalScore < scoreLimit (player is not out)") {
        defaultPlayer.updateIsOut(4);
        CHECK(defaultPlayer.getIsOut() == false);
    }
}
// _____________________________________________________________________________
// getWorstRound
// _____________________________________________________________________________
TEST_CASE("getWorstRound") {
    CHECK(defaultPlayer.getWorstRound() == 1);
}
// _____________________________________________________________________________
// readInt
// _____________________________________________________________________________
TEST_CASE("readInt") {
    std::streambuf* originalCin = std::cin.rdbuf();
    std::ostringstream capturedOut;
    std::streambuf* originalCout = std::cout.rdbuf(capturedOut.rdbuf());

    SUBCASE("valid in [min, max]") {
        std::istringstream fakeInput("2\n");
        std::cin.rdbuf(fakeInput.rdbuf());
        CHECK(Player::readInt(1, 4) == 2);
    }

    SUBCASE("boundary of [min, max]") {
        std::istringstream minInput("1\n");
        std::cin.rdbuf(minInput.rdbuf());
        CHECK(Player::readInt(1, 4) == 1);

        std::istringstream maxInput("4\n");
        std::cin.rdbuf(maxInput.rdbuf());
        CHECK(Player::readInt(1, 4) == 4);
    }

    SUBCASE("outside of [min, max]") {
        std::istringstream fakeInput("0\n1\n");
        std::cin.rdbuf(fakeInput.rdbuf());
        CHECK(Player::readInt(1, 5) == 1);
    }

    SUBCASE("not even an integer") {
        std::istringstream fakeInput("\na\n2\n");
        std::cin.rdbuf(fakeInput.rdbuf());
        CHECK(Player::readInt(1, 4) == 2);
    }

    std::cout.rdbuf(originalCout);
    std::cin.rdbuf(originalCin);
}
