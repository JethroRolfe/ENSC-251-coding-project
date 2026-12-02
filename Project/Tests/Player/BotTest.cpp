//
// Created by Jet on 11/21/2026.
//
#include "Bot.hpp"
#include "DeckManager.hpp"
#include "doctest.h"
#include "TestHelper.hpp"

//
// Created by jethr on 12/1/2026.
//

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
TEST_CASE("Constructor") {
    Bot b1("bot");
    CHECK(b1.getName() == "bot");
    CHECK(b1.getTotalScore() == 0);
    CHECK_FALSE(b1.getIsOut());
}

// _____________________________________________________________________________
// isBot
// _____________________________________________________________________________
TEST_CASE("isBot") {
    Bot  b1("bot");
    Player *b2 = &b1;
    CHECK(b1.isBot());
    CHECK(b2->isBot());
}
// _____________________________________________________________________________
// whichDeck
// _____________________________________________________________________________
TEST_CASE("whichDeck") {
    std::streambuf *oldCout = std::cout.rdbuf(nullptr);
    Bot b1("bot");
    for (const Card &c : TestHelper::allCardTypes()) {
        INFO(c);
        if (!c.isFaceCard() && c.rankValue() <= 5) CHECK(b1.whichDeck(c) == DeckChoice::DiscardPile);
        else CHECK(b1.whichDeck(c) == DeckChoice::DrawPile);
    }
    std::cout.rdbuf(oldCout);
}

// _____________________________________________________________________________
// swapCardPos
// _____________________________________________________________________________
TEST_CASE("swapCardPos") {
    std::streambuf *oldCout = std::cout.rdbuf(nullptr);
    Bot b1("bot");
    Card c1(Rank::Ten, Suit::Clubs);
    Card c2(Rank::Ten, Suit::Diamonds);
    Card c3(Rank::Ten, Suit::Hearts);
    Card c4(Rank::Ace, Suit::Clubs);
    b1.getHand().setCard(1, c1);
    b1.getHand().setCard(2, c2);
    b1.getHand().setCard(3, c3);
    b1.getHand().setCard(4, c4);

    SUBCASE("nothing known") {
        int low = b1.swapCardPos(Card(Rank::Ace, Suit::Clubs), false);
        CHECK(low >= 1);
        CHECK(low <= 4);
        CHECK(b1.swapCardPos(Card(Rank::Ten, Suit::Spades), false) == 0);
        CHECK(b1.swapCardPos(Card(Rank::Ten, Suit::Spades), true) != 0);
    }
    SUBCASE("known worse card") {
        for (int pos = 1; pos <= PlayHand::HAND_SIZE; pos++) b1.getHand().setKnown(pos, true);
        CHECK(b1.swapCardPos(Card(Rank::Two, Suit::Clubs), false) == 3);
    }
    std::cout.rdbuf(oldCout);
}

// _____________________________________________________________________________
// swapCardWith
// _____________________________________________________________________________
TEST_CASE("swapCardWith") {
    Bot b1("bot");
    Card c1(Rank::Ten, Suit::Clubs);
    Card c2(Rank::Ace, Suit::Clubs);

    SUBCASE("only temp 1") {
        b1.getHand().addCard(c1, DeckChoice::DrawPile);
        CHECK(b1.swapCardWith() == 1);
    }
    SUBCASE("only temp 2") {
        b1.getHand().addCard(c1, DeckChoice::DrawPile);
        b1.getHand().addCard(c2, DeckChoice::DrawPile);
        (void)b1.getHand().takeTemp(1);
        CHECK(b1.swapCardWith() == 2);
    }
    SUBCASE("both: lower card first") {
        b1.getHand().addCard(c1, DeckChoice::DrawPile);
        b1.getHand().addCard(c2, DeckChoice::DrawPile);
        CHECK(b1.swapCardWith() == 2);
    }
    SUBCASE("both: lower card first (other order)") {
        b1.getHand().addCard(c2, DeckChoice::DrawPile);
        b1.getHand().addCard(c1, DeckChoice::DrawPile);
        CHECK(b1.swapCardWith() == 1);
    }
}

// _____________________________________________________________________________
// choosePosition
// _____________________________________________________________________________
TEST_CASE("choosePosition") {
    Bot b1("bot");
    Card c1(Rank::Ten, Suit::Clubs);
    Card c2(Rank::Ten, Suit::Diamonds);
    Card c3(Rank::Ten, Suit::Hearts);
    Card c4(Rank::Ace, Suit::Clubs);
    b1.getHand().setCard(1, c1);
    b1.getHand().setCard(2, c2);
    b1.getHand().setCard(3, c3);
    b1.getHand().setCard(4, c4);

    SUBCASE("peek: first unknown position") {
        CHECK(b1.choosePosition("Which card do you want to peek at (1-4): ") == 1);
        b1.getHand().setKnown(1, true);
        b1.getHand().setKnown(2, true);
        CHECK(b1.choosePosition("Which card do you want to peek at (1-4): ") == 3);
    }
    SUBCASE("your cards: worst known position") {
        for (int pos = 1; pos <= PlayHand::HAND_SIZE; pos++) b1.getHand().setKnown(pos, true);
        CHECK(b1.choosePosition("Which of your cards do you want to swap (1-4): ") == 3);
    }
    SUBCASE("other prompt: always 1-4") {
        for (int i = 0; i < 100; i++) {
            int pos = b1.choosePosition("Which of Bot2's cards do you want to swap (1-4): ");
            INFO(pos);
            CHECK(pos >= 1);
            CHECK(pos <= 4);
        }
    }
}


// _____________________________________________________________________________
// chooseOpponent
// _____________________________________________________________________________
TEST_CASE("chooseOpponent") {
    Bot b1("bot1");
    Bot b2("bot2");
    Bot b3("bot3");
    Player *players[3] = {&b1, &b2, &b3};

    SUBCASE("never returns self") {
        for (int self = 0; self < 3; self++) {
            INFO(self);
            CHECK(b1.chooseOpponent(players, 3, self) != self);
        }
    }
    SUBCASE("skips players who are out") {
        b2.addScore(100);
        b2.updateIsOut(100);
        CHECK(b1.chooseOpponent(players, 3, 0) == 2);
    }
}

// _____________________________________________________________________________
// askYesNo
// _____________________________________________________________________________
TEST_CASE("askYesNo") {
    Bot b1("bot");
    Card c1(Rank::Ten, Suit::Spades);
    b1.getHand().setCard(1, c1);

    SUBCASE("Swap + known high card") {
        b1.getHand().setKnown(1, true);
        CHECK(b1.askYesNo("Do you want to use the Swap? "));
    }
    SUBCASE("Swap + nothing known") {
        CHECK_FALSE(b1.askYesNo("Do you want to use the Swap? "));
    }
    SUBCASE("any other question") {
        b1.getHand().setKnown(1, true);
        CHECK_FALSE(b1.askYesNo("Do you want to shuffle the draw pile?"));
        CHECK_FALSE(b1.askYesNo("Do you want to reorder your cards?"));
    }
}

// _____________________________________________________________________________
// knock
// _____________________________________________________________________________
TEST_CASE("knock") {
    std::streambuf *oldCout = std::cout.rdbuf(nullptr);
    Bot b1("bot");

    SUBCASE("nothing known") {
        CHECK_FALSE(b1.knock());
    }
    SUBCASE("all known and low") {
        Card c1(Rank::Joker, Suit::Clubs);
        Card c2(Rank::Ace, Suit::Clubs);
        for (int pos = 1; pos <= PlayHand::HAND_SIZE; pos++) {
            b1.getHand().setCard(pos, (pos % 2) ? c1 : c2); // 0 + 1 + 0 + 1 = 2
            b1.getHand().setKnown(pos, true);
        }
        CHECK(b1.knock());
    }
    SUBCASE("all known and high") {
        Card c1(Rank::Ten, Suit::Spades);
        for (int pos = 1; pos <= PlayHand::HAND_SIZE; pos++) {
            b1.getHand().setCard(pos, c1); // 13 * 4 = 52
            b1.getHand().setKnown(pos, true);
        }
        CHECK_FALSE(b1.knock());
    }
    std::cout.rdbuf(oldCout);
}
