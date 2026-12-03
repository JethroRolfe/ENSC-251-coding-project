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
// named constructor tested in getName, default constructor tested in all other cases.
// _____________________________________________________________________________

// _____________________________________________________________________________
// getName
// _____________________________________________________________________________
TEST_CASE("getName") {
    Player player("pubert");
    std::string getNameTest = player.getName();
    INFO(getNameTest);
    CHECK(getNameTest == "pubert");
}
// _____________________________________________________________________________
// setName
// _____________________________________________________________________________
TEST_CASE("setName") {
    Player player{};
    player.setName("pubert");
    INFO(player.getName());
    CHECK(player.getName() == "pubert");
}
// _____________________________________________________________________________
// getHand
// _____________________________________________________________________________
TEST_CASE("getHand") {
    std::streambuf *oldCout = std::cout.rdbuf(nullptr); // silence cout
    Player player{};
    player.getHand().printRevealed(std::cout);
    std::cout.rdbuf(oldCout); //undo the silence on cout
}
// _____________________________________________________________________________
// getHand + const getHand
// _____________________________________________________________________________
TEST_CASE("const getHand") {
    std::streambuf *oldCout = std::cout.rdbuf(nullptr); // silence cout
    Player player{};
    const Player& constPlayerRef = player; // create const reference
    constPlayerRef.getHand().printRevealed(std::cout);
    std::cout.rdbuf(oldCout); //undo the silence on cout
}
// _____________________________________________________________________________
// getTotalScore
// _____________________________________________________________________________
TEST_CASE("getTotalScore") {
    Player player{};
    CHECK(player.getTotalScore() == 0);
}
// _____________________________________________________________________________
// getIsOut
// _____________________________________________________________________________
TEST_CASE("isOut") {
    Player player{};
    CHECK_FALSE(player.getIsOut());
}
// _____________________________________________________________________________
// isBot
// _____________________________________________________________________________
TEST_CASE("isBot") {
    Player player{};
    CHECK_FALSE(player.isBot());
}
// _____________________________________________________________________________
// whichDeck
// _____________________________________________________________________________
TEST_CASE("whichDeck") {
    std::streambuf *oldCout = std::cout.rdbuf(nullptr); // silence cout
    Player player{};

    Card topDiscard{};
    std::streambuf* originalStream = std::cin.rdbuf(); // displace original cin.rdbuf()

    SUBCASE("1: discard pile") {
        std::istringstream fakeInput("1\n"); // create new istringstream
        std::cin.rdbuf(fakeInput.rdbuf()); // set to cin.rdbuf()
        CHECK(player.whichDeck(topDiscard) == DeckChoice::DiscardPile);
    }

    SUBCASE("2: draw pile") {
        std::istringstream fakeInput("2\n"); // create new istringstream
        std::cin.rdbuf(fakeInput.rdbuf()); // set to cin.rdbuf()
        CHECK(player.whichDeck(topDiscard) == DeckChoice::DrawPile);
    }

    SUBCASE("invalid input: prompt again") {
        std::istringstream fakeInput("3\n2\n"); // create new istringstream
        std::cin.rdbuf(fakeInput.rdbuf()); // set to cin.rdbuf()
        CHECK(player.whichDeck(topDiscard) == DeckChoice::DrawPile);
    }

    std::cin.rdbuf(originalStream); // revert back to original cin.rdbuf()
    std::cout.rdbuf(oldCout); //undo the silence on cout
}
// _____________________________________________________________________________
// swapCardPos
// _____________________________________________________________________________
TEST_CASE("swapCardPos") {
    std::streambuf *oldCout = std::cout.rdbuf(nullptr); // silence cout
    Player player{};
    Card card{};
    std::streambuf* originalStream = std::cin.rdbuf(); // displace original cin.rdbuf()

    SUBCASE("!mustreplace (may discard) with 0 (discard)") {
        std::istringstream fakeInput("0\n"); // create new istringstream
        std::cin.rdbuf(fakeInput.rdbuf()); // set to cin.rdbuf()
        CHECK(player.swapCardPos(card, false) == 0);
    }
    SUBCASE("!mustreplace non discard case (input 1-4)") {
        std::istringstream fakeInput("1\n"); // create new istringstream
        std::cin.rdbuf(fakeInput.rdbuf()); // set to cin.rdbuf()
        CHECK(player.swapCardPos(card, false) == 1);
    }
    SUBCASE("mustreplace (no discard allowed. invalid input causes reprompt)") {
        std::istringstream fakeInput("0\n4\n"); // create new istringstream
        std::cin.rdbuf(fakeInput.rdbuf()); // set to cin.rdbuf()
        CHECK(player.swapCardPos(card, true) == 4);
    }

    std::cin.rdbuf(originalStream);
    std::cout.rdbuf(oldCout); //undo the silence on cout
}
// _____________________________________________________________________________
// swapCardWith
// _____________________________________________________________________________
TEST_CASE("swapCardWith") {
    std::streambuf *oldCout = std::cout.rdbuf(nullptr); // silence cout
    Player player{};
    std::streambuf* originalStream = std::cin.rdbuf(); // displace original cin.rdbuf()

    SUBCASE("valid input (1 or 2)") {
        std::istringstream fakeInput("1\n"); // create new istringstream
        std::cin.rdbuf(fakeInput.rdbuf()); // set to cin.rdbuf()
        CHECK(player.swapCardWith() == 1);
    }
    SUBCASE("invalid input (non 1 or 2)") {
        std::istringstream fakeInput("5\n2\n"); // create new istringstream
        std::cin.rdbuf(fakeInput.rdbuf()); // set to cin.rdbuf()
        CHECK(player.swapCardWith() == 2);
    }

    std::cin.rdbuf(originalStream);
    std::cout.rdbuf(oldCout); //undo the silence on cout
}
// _____________________________________________________________________________
// choosePosition
// _____________________________________________________________________________
TEST_CASE("choosePosition") {
    std::streambuf *oldCout = std::cout.rdbuf(nullptr); // silence cout
    Player player{};
    std::streambuf* originalStream = std::cin.rdbuf(); // displace original cin.rdbuf()

    SUBCASE("valid input (in [1, 4])") {
        std::istringstream fakeInput("3\n"); // create new istringstream
        std::cin.rdbuf(fakeInput.rdbuf()); // set to cin.rdbuf()
        CHECK(player.choosePosition("enter a number between 1 and 4") == 3);
    }
    SUBCASE("invalid input (outside [1, 4])") {
        std::istringstream fakeInput("0\n2\n"); // create new istringstream
        std::cin.rdbuf(fakeInput.rdbuf()); // set to cin.rdbuf()
        CHECK(player.choosePosition("enter a number between 1 and 4") == 2);
    }

    std::cin.rdbuf(originalStream);
    std::cout.rdbuf(oldCout); //undo the silence on cout
}
// _____________________________________________________________________________
// chooseOpponent
// _____________________________________________________________________________
TEST_CASE("chooseOpponent") {
    std::streambuf *oldCout = std::cout.rdbuf(nullptr); // silence cout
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
    std::cout.rdbuf(oldCout); //undo the silence on cout
}
// _____________________________________________________________________________
// askYesNo
// _____________________________________________________________________________
TEST_CASE("askYesNo") {
    std::streambuf *oldCout = std::cout.rdbuf(nullptr); // silence cout
    Player player{};
    std::streambuf* originalStream = std::cin.rdbuf();

    SUBCASE("yes (1)") {
        std::istringstream fakeInput("1\n");
        std::cin.rdbuf(fakeInput.rdbuf());
        CHECK(player.askYesNo("sample question") == true);
    }
    SUBCASE("no (2)") {
        std::istringstream fakeInput("2\n");
        std::cin.rdbuf(fakeInput.rdbuf());
        CHECK(player.askYesNo("sample question") == false);
    }

    std::cin.rdbuf(originalStream);
    std::cout.rdbuf(oldCout); //undo the silence on cout
}
// _____________________________________________________________________________
// knock
// _____________________________________________________________________________
TEST_CASE("knock") {
    std::streambuf *oldCout = std::cout.rdbuf(nullptr); // silence cout
    Player player{};
    std::streambuf* originalStream = std::cin.rdbuf(); // displace original cin.rdbuf()

    SUBCASE("end turn (1)") {
        std::istringstream fakeInput("1\n"); // create new istringstream
        std::cin.rdbuf(fakeInput.rdbuf()); // set to cin.rdbuf()
        CHECK(player.knock() == false);
    }
    SUBCASE("knock (2)") {
        std::istringstream fakeInput("2\n"); // create new istringstream
        std::cin.rdbuf(fakeInput.rdbuf()); // set to cin.rdbuf()
        CHECK(player.knock() == true);
    }

    std::cin.rdbuf(originalStream);
    std::cout.rdbuf(oldCout); //undo the silence on cout
}
// _____________________________________________________________________________
// addScore
// _____________________________________________________________________________
TEST_CASE("addScore") {
    Player player{};
    const int roundScore = 1;
    player.addScore(roundScore);
    CHECK(player.getTotalScore() == roundScore);
    CHECK(player.getWorstRound() == roundScore);
}
// _____________________________________________________________________________
// recordFirstTurnKnock
// _____________________________________________________________________________
TEST_CASE("recordFirstTurnKnock") {
    Player player{};
    SUBCASE("koft = true, grace round") {
        CHECK(player.recordFirstTurnKnock(true) == 0); // free knock
    }
    SUBCASE("koft = true beyond grace round") {
        CHECK(player.recordFirstTurnKnock(true) == 0); // free knock
        CHECK(player.recordFirstTurnKnock(true) == 2); // first non-free knock (knock 2)
    }
    SUBCASE("koft = false resets streak") {
        CHECK(player.recordFirstTurnKnock(true) == 0); // free knock
        CHECK(player.recordFirstTurnKnock(false) == 0); // reset counter
        // if it wasn't reset then this should fail since firstTurnKnocks should ++
        CHECK(player.recordFirstTurnKnock(true) == 0);
    }
}
// _____________________________________________________________________________
// updateIsOut
// _____________________________________________________________________________
TEST_CASE("updateIsOut") {
    Player player{};
    player.addScore(3); // totalScore is now 3

    SUBCASE("totalScore >= scoreLimit (player is out)") {
        player.updateIsOut(3); // 3 >= 3, player is out
        CHECK(player.getIsOut() == true);
    }
    SUBCASE("totalScore < scoreLimit (player is not out)") {
        player.updateIsOut(4); // 3 not >= 4, player is not out
        CHECK(player.getIsOut() == false);
    }
}
// _____________________________________________________________________________
// getWorstRound
// _____________________________________________________________________________
TEST_CASE("getWorstRound") {
    Player player{};
    player.addScore(2);  
    CHECK(player.getWorstRound() == 2);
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
