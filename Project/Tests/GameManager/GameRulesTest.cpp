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

#include "Bot.hpp"
#include "DeckManager.hpp"
#include "GameRules.hpp"
#include "TestHelper.hpp"
#include "../doctest.h"
#include <sstream>

// _____________________________________________________________________________
// Constructor(s) and destructor
// _____________________________________________________________________________

TEST_CASE("Constructors") {
    SUBCASE("Defualt") {
        GameRules gr;
        CHECK(gr.powerCardsOn() == false);
    }
    SUBCASE("(false)") {
        GameRules gr(false);
        CHECK(gr.powerCardsOn() == false);
    }
    SUBCASE("(true)") {
        GameRules gr(true);
        CHECK(gr.powerCardsOn() == true);
    }
}

// _____________________________________________________________________________
// drawFromDiscard
// _____________________________________________________________________________

TEST_CASE("drawFromDiscard") {
    std::streambuf *oldCout = std::cout.rdbuf(nullptr); // silence cout

    SUBCASE("card from discard goes into the hand") {
        GameRules gr(false);
        DeckManager dm(false);
        dm.startNewRound();
        Bot bot("Bot");
        dm.deal(bot.getHand());      // full the hand

        Card top = dm.peekAtDiscard();
        int Before = dm.getDiscardSize();

        gr.drawFromDiscard(bot, dm);

        bool inHand = false;
        for (int pos = 1; pos <= PlayHand::HAND_SIZE; pos++) {
            if (*bot.getHand().peekCard(pos) == top) inHand = true;
        }
        CHECK(inHand);
        CHECK(dm.getDiscardSize() == Before);    // top card is replaced
        CHECK_FALSE(bot.getHand().hasTemp(1));
        CHECK_FALSE(bot.getHand().hasTemp(2));
    }
    SUBCASE("empty discard pile: nothing happens") {
        GameRules gr(false);
        DeckManager dm(false);
        Bot bot("Bot");

        gr.drawFromDiscard(bot, dm); // no startNewRound, so both piles are empty

        CHECK(dm.discardIsEmpty());
        CHECK_FALSE(bot.getHand().hasTemp(1)); // no card (ace of club) gets added to the hand
    }

    std::cout.rdbuf(oldCout); // unsilence cout
}
// _____________________________________________________________________________
// drawFromDraw
// _____________________________________________________________________________

TEST_CASE("drawFromDraw") {
    std::streambuf *oldCout = std::cout.rdbuf(nullptr); // silence cout
    std::streambuf *oldCerr = std::cerr.rdbuf(nullptr);

    SUBCASE("card from draw goes into the hand") {
        GameRules gr(false);
        DeckManager dm(false);
        dm.startNewRound();
        Bot bot("Bot");
        dm.deal(bot.getHand());      // full the hand
        Player *players[1] = {&bot};

        Card top = dm.peekAtDraw();
        int Before = dm.getDrawPileSize();
        int discardBefore = dm.getDiscardSize();

        gr.drawFromDraw(players, 1, 0, dm);

        bool inHand = false;
        for (int pos = 1; pos <= PlayHand::HAND_SIZE; pos++) {
            if (*bot.getHand().peekCard(pos) == top) inHand = true;
        }
        CHECK((inHand || dm.peekAtDiscard() == top));
        CHECK(dm.getDrawPileSize() == Before - 1);
        CHECK(dm.getDiscardSize() == discardBefore + 1);
        CHECK_FALSE(bot.getHand().hasTemp(1));
        CHECK_FALSE(bot.getHand().hasTemp(2));
    }

    SUBCASE("empty draw pile: nothing happens") {
        GameRules gr(false);
        DeckManager dm(false);
        Bot bot("Bot");
        Player *players[1] = {&bot};

        gr.drawFromDraw(players, 1, 0, dm); // no startNewRound, so both piles are empty

        CHECK(dm.getDrawPileSize() == 0);
        CHECK_FALSE(bot.getHand().hasTemp(1)); // no card (ace of club) gets added to the hand
    }

    std::cout.rdbuf(oldCout); // unsilence cout
    std::cerr.rdbuf(oldCerr);
}


// _____________________________________________________________________________
// whatPowerCard
// _____________________________________________________________________________
TEST_CASE("whatPowerCard") {
    std::streambuf *oldCout = std::cout.rdbuf(nullptr); // Bots and explainCard print

    for (const Card &c : TestHelper::allCardTypes()) {
        INFO(c);
        GameRules gr(true);
        DeckManager dm(true);
        dm.startNewRound();
        Bot bot1("Bot1");
        Bot bot2("Bot2");
        dm.deal(bot1.getHand());
        dm.deal(bot2.getHand());
        Player *players[2] = {&bot1, &bot2};

        int discardBefore = dm.getDiscardSize();

        gr.whatPowerCard(c, players, 2, 0, dm);

        CHECK_FALSE(bot1.getHand().hasTemp(1));
        CHECK_FALSE(bot1.getHand().hasTemp(2));

        switch (static_cast<Rank>(c.getRank())) {
            case Rank::Jack: {
                int known = 0;
                for (int pos = 1; pos <= PlayHand::HAND_SIZE; pos++) {
                    if (bot1.getHand().isKnown(pos)) known++;
                }
                CHECK(known == 1);
                CHECK(dm.peekAtDiscard() == c);
                break;
            }
            case Rank::Queen:
            case Rank::King:
                CHECK(dm.peekAtDiscard() == c);
                break;
            default:
                CHECK(dm.getDiscardSize() == discardBefore + 1);
                break;
        }
    }

    std::cout.rdbuf(oldCout); // unsilence cout
}

// _____________________________________________________________________________
// replacePowerCards
// _____________________________________________________________________________
TEST_CASE("replacePowerCards") {
    const std::vector<Card> cards = TestHelper::allCardTypes(); // Joker, Ace, 5, 10, Jack, Queen, King

    SUBCASE("no face cards: nothing changes") {
        GameRules gr(true);
        DeckManager dm(true);
        dm.startNewRound();
        PlayHand hand;
        for (int pos = 1; pos <= PlayHand::HAND_SIZE; pos++) {
            hand.setCard(pos, cards[pos - 1]);
        }
        int drawBefore = dm.getDrawPileSize();
        int discardBefore = dm.getDiscardSize();

        gr.replacePowerCards(hand, dm);

        for (int pos = 1; pos <= PlayHand::HAND_SIZE; pos++) {
            CHECK(*hand.peekCard(pos) == cards[pos - 1]);
        }
        CHECK(dm.getDrawPileSize() == drawBefore);
        CHECK(dm.getDiscardSize() == discardBefore);
    }
    SUBCASE("face cards: none left after") {
        GameRules gr(true);
        DeckManager dm(true);
        dm.startNewRound();
        PlayHand hand;
        for (int pos = 1; pos <= PlayHand::HAND_SIZE; pos++) {
            hand.setCard(pos, cards[pos + 2]); // 10, Jack, Queen, King
        }
        int drawBefore = dm.getDrawPileSize();
        int discardBefore = dm.getDiscardSize();

        gr.replacePowerCards(hand, dm);

        for (int pos = 1; pos <= PlayHand::HAND_SIZE; pos++) {
            INFO(pos);
            CHECK_FALSE(hand.peekCard(pos)->isFaceCard());
        }
        CHECK(*hand.peekCard(1) == cards[3]);
        CHECK(dm.getDiscardSize() >= discardBefore + 3);
        CHECK(dm.getDrawPileSize() + dm.getDiscardSize() == drawBefore + discardBefore);
    }
    SUBCASE("face card drawn as the replacement: goes to discard, draws again") {
        GameRules gr(true);
        DeckManager TopPower(true);
        TopPower.startNewRound();
        Card c1(Rank::King, Suit::Clubs);
        TopPower.AddFromPile(c1);          // King is the next card drawn
        PlayHand hand;
        hand.setCard(1, cards[4]);         // Jack
        for (int pos = 2; pos <= PlayHand::HAND_SIZE; pos++) {
            hand.setCard(pos, cards[pos - 1]); // Ace, 5, 10
        }
        int discardBefore = TopPower.getDiscardSize();

        gr.replacePowerCards(hand, TopPower);

        CHECK_FALSE(hand.peekCard(1)->isFaceCard());
        CHECK_FALSE(*hand.peekCard(1) == c1);
        CHECK(TopPower.peekAtDiscard() == cards[4]);           // Jack on top
        CHECK(TopPower.getDiscardSize() >= discardBefore + 2); // King + Jack
    }
}

// _____________________________________________________________________________
// scoreHand
// _____________________________________________________________________________
TEST_CASE("scoreHand") {
    const std::vector<Card> cards = TestHelper::allCardTypes();

    SUBCASE("number cards") {
        GameRules gr(true);
        DeckManager dm(true);
        dm.startNewRound();
        Player p;
        for (int pos = 1; pos <= PlayHand::HAND_SIZE; pos++) {
            p.getHand().setCard(pos, cards[pos - 1]); // Joker, Ace, 5, 10
        }
        CHECK(gr.scoreHand(p, dm) == 0 + 1 + 7 + 13);
    }
    SUBCASE("4 Jokers") {
        GameRules gr(true);
        DeckManager dm(true);
        dm.startNewRound();
        Player p;
        for (int pos = 1; pos <= PlayHand::HAND_SIZE; pos++) {
            p.getHand().setCard(pos, Card(Rank::Joker, Suit::Clubs));
        }
        CHECK(gr.scoreHand(p, dm) == 0);
    }
    SUBCASE("face cards are replaced first") {
        GameRules gr(true);
        DeckManager dm(true);
        dm.startNewRound();
        Player p;
        for (int pos = 1; pos <= PlayHand::HAND_SIZE; pos++) {
            p.getHand().setCard(pos, cards[pos + 2]); // 10, Jack, Queen, King
        }
        int score = gr.scoreHand(p, dm);
        CHECK(score == p.getHand().handScore());
        CHECK(score >= 13); // 10 of spades stays, the new cards can be Jokers (0)
    }
}

// _____________________________________________________________________________
// explainCard
// _____________________________________________________________________________
TEST_CASE("explainCard") {
    GameRules gr;

    for (const Card &c : TestHelper::allCardTypes()) {
        INFO(c);
        std::ostringstream output;
        std::ostringstream expected;
        gr.explainCard(c, output);

        switch (static_cast<Rank>(c.getRank())) {
            case Rank::Jack:
                gr.explainPeek(expected);
                CHECK(output.str() == expected.str());
                break;
            case Rank::Queen:
                gr.explainSwap(expected);
                CHECK(output.str() == expected.str());
                break;
            case Rank::King:
                gr.explainDrawTwo(expected);
                CHECK(output.str() == expected.str());
                break;
            default: {
                bool didPrintNotPower = false;
                bool didPrintValue = false;
                if (output.str().find("is not a power card") != std::string::npos) didPrintNotPower = true;
                if (output.str().find(std::to_string(c.rankValue())) != std::string::npos) didPrintValue = true;
                CHECK(didPrintNotPower);
                CHECK(didPrintValue);
                break;
            }
        }
    }
}

// _____________________________________________________________________________
// explainPeek
// _____________________________________________________________________________
TEST_CASE("explainPeek") {
    GameRules gr;
    std::ostringstream output;
    gr.explainPeek(output);

    bool didPrint = false;
    if (output.str().find("Peek") != std::string::npos) didPrint = true;
    CHECK(didPrint);
}

// _____________________________________________________________________________
// explainSwap
// _____________________________________________________________________________
TEST_CASE("explainSwap") {
    GameRules gr;
    std::ostringstream output;
    gr.explainSwap(output);

    bool didPrint = false;
    if (output.str().find("Swap") != std::string::npos) didPrint = true;
    CHECK(didPrint);
}

// _____________________________________________________________________________
// explainDrawTwo
// _____________________________________________________________________________
TEST_CASE("explainDrawTwo") {
    GameRules gr;
    std::ostringstream output;
    gr.explainDrawTwo(output);

    bool didPrint = false;
    if (output.str().find("Draw 2") != std::string::npos) didPrint = true;
    CHECK(didPrint);
}

// _____________________________________________________________________________
// explainRules
// _____________________________________________________________________________
TEST_CASE("explainRules") {
    SUBCASE("powers off") {
        GameRules gr(false);
        std::ostringstream output;
        gr.explainRules(output);

        bool didPrintDraw = false;
        bool didPrintDiscard = false;
        bool didPrintPowers = false;
        if (output.str().find("draw pile") != std::string::npos) didPrintDraw = true;
        if (output.str().find("discard pile") != std::string::npos) didPrintDiscard = true;
        if (output.str().find("Peek") != std::string::npos) didPrintPowers = true;
        CHECK(didPrintDraw);
        CHECK(didPrintDiscard);
        CHECK_FALSE(didPrintPowers);
    }
    SUBCASE("powers on") {
        GameRules gr(true);
        std::ostringstream output;
        gr.explainRules(output);

        bool didPrintPeek = false;
        bool didPrintSwap = false;
        bool didPrintDrawTwo = false;
        if (output.str().find("Peek") != std::string::npos) didPrintPeek = true;
        if (output.str().find("Swap") != std::string::npos) didPrintSwap = true;
        if (output.str().find("Draw 2") != std::string::npos) didPrintDrawTwo = true;
        CHECK(didPrintPeek);
        CHECK(didPrintSwap);
        CHECK(didPrintDrawTwo);
    }
}



