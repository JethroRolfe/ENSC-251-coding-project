//
// Created by Jet on 11/21/2026.
//
#include "doctest.h"
#include "../TestHelper.hpp"
#include "../../Deck/DeckManager.hpp"
#include <algorithm>
#include <sstream>
#include <vector>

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
// Constructor and deck size
// _____________________________________________________________________________
TEST_CASE("Constructor and deck size") {
    SUBCASE("DeckManager() during minimum game") {
        DeckManager dm(false);  //deckManger with no power cards
        CHECK(dm.getDeckSize() == 42);    //deck size = 42
        CHECK(dm.discardIsEmpty());       //discard pile is empty
        CHECK(dm.getDrawPileSize() == 0); //draw pile is empty
    }

    SUBCASE("DeckManager() during full game") {
        DeckManager dm(true);   //deckManger with power cards
        CHECK(dm.getDeckSize() == 54);    //deck size = 54
        CHECK(dm.discardIsEmpty());       //discard pile is empty
        CHECK(dm.getDrawPileSize() == 0); //draw pile is empty
    }
}

// _____________________________________________________________________________
// setDeckSize
// _____________________________________________________________________________
TEST_CASE("setDeckSize") {
    std::streambuf *oldCerr = std::cerr.rdbuf(nullptr); // silence cerr

    SUBCASE("valid sizes") {
        DeckManager dm(true);
        for (const Card &c : TestHelper::allCardTypes()) { //all card types
            if (c.isJoker()) continue;
            dm.setDeckSize(c.getRank(), c.getSuit() + 1, 2);
            CHECK(dm.getDeckSize() == c.getRank() * (c.getSuit() + 1) + 2); //check deck sizes
        }

        DeckManager below, above, random1, random2;
        below.setDeckSize(0, 4, 2);         //invalid rank size (below)
        above.setDeckSize(14, 4, 2);        //invalid rank size (above)
        random1.setDeckSize(5, 2, 1);       //random value
        random2.setDeckSize(1, 1, 0);
        CHECK(below.getDeckSize() == 42);                           //size = 42, invalid size become default
        CHECK(above.getDeckSize() == 42);                           // same above
        CHECK(random1.getDeckSize() == 11);                         // 5*2 + 1 = 11
        CHECK(random2.getDeckSize() == 1);                          // 1*1 + 0 = 1
    }

    SUBCASE("invalid sizes") {
        DeckManager dm;
        dm.setDeckSize(10, 0, 2);
        CHECK(dm.getDeckSize() == 42);                              //size = 42, invalid size become default
        dm.setDeckSize(10, 5, 2);
        CHECK(dm.getDeckSize() == 42);                              //same as above
        dm.setDeckSize(10, 4, -1);
        CHECK(dm.getDeckSize() == 42);                              //same as above
    }

    SUBCASE("startNewRound uses the new size") {
        DeckManager dm;
        dm.setDeckSize(5, 2, 0); // 5*2 + 0 = 10
        dm.startNewRound();
        CHECK(dm.getDrawPileSize() + dm.getDiscardSize() == 10); // total cards = 10
    }

    std::cerr.rdbuf(oldCerr); //undo the silence on cerr
}

// _____________________________________________________________________________
// startNewRound
// _____________________________________________________________________________
TEST_CASE("startNewRound") {
    SUBCASE("sets up the piles") {
        DeckManager dm;
        dm.startNewRound();
        CHECK(dm.getDiscardSize() == 1); // discard starts at 1 face up card
        CHECK(dm.getDrawPileSize() == dm.getDeckSize() - 1); // 1 card is drawn from draw pile at the start
    }

    SUBCASE("first discard is never a power card") {
        DeckManager dm(true);
        for (int i = 0; i < 200; i++) {
            dm.startNewRound();
            CHECK_FALSE(dm.peekAtDiscard().isFaceCard()); // never a power card starting as the discard pile
        }
    }

    SUBCASE("resets both piles") {
        DeckManager dm;
        dm.startNewRound();
        for (int i = 0; i < 10; i++) dm.discard(dm.drawFromPile());
        dm.startNewRound();
        CHECK(dm.getDiscardSize() == 1); //start new round changes discard pile
        CHECK(dm.getDrawPileSize() + dm.getDiscardSize() == dm.getDeckSize()); //start new round doesnt change total size of deck
    }

    SUBCASE("every card type is in the new deck") {
        DeckManager dm(true);
        dm.startNewRound();
        std::vector<Card> cards;
        while (dm.getDrawPileSize() > 0) cards.push_back(dm.drawFromPile()); // fill cards vector with all cards in draw pile
        cards.push_back(dm.drawFromDiscard()); //add the dicard pile
        for (const Card &c : TestHelper::allCardTypes()) {
            INFO(c);
            CHECK(std::count(cards.begin(), cards.end(), c) == (c.isJoker() ? 2 : 1)); // checks the count of each card in the vector
        }                                                                              //  if isJoker we expect 2
    }                                                                                  // if !isJoker we expect 1 (eg. only one 5 of hearts in deck)
}

// _____________________________________________________________________________
// drawFromPile
// _____________________________________________________________________________
TEST_CASE("drawFromPile") {
    SUBCASE("removes the card") {
        DeckManager dm;
        dm.startNewRound();
        const int beforeDPS = dm.getDrawPileSize();   //get values before changes
        const int beforeDCPS = dm.getDiscardSize();
        dm.drawFromPile();
        CHECK(dm.getDrawPileSize() == beforeDPS - 1); //drawing from draw chages the size of the draw pile
        CHECK(dm.getDiscardSize() == beforeDCPS);     //and didnt change discard pile size
    }

    SUBCASE("refills when the draw pile is empty") {
        DeckManager dm;
        dm.setDeckSize(1, 2, 0);
        dm.startNewRound();
        Card wasTopOfDrawPile = dm.drawFromPile();    // make draw pile size = 0
        Card wasTopOfDiscardPile = dm.peekAtDiscard(); // peek at new top card
        dm.discard(wasTopOfDrawPile); //discard wasTopOfDrawPile (trigger reshuffle)
        CHECK(dm.drawFromPile() == wasTopOfDiscardPile); //Top card of discard stays
        CHECK(dm.peekAtDiscard() == wasTopOfDrawPile);   //Draw pile card was discard so is now top
        CHECK(dm.getDiscardSize() == 1);                 //Decksize didnt change
    }

    SUBCASE("both piles empty") {
        std::streambuf *oldCerr = std::cerr.rdbuf(nullptr); //silence cerr
        DeckManager dm;
        CHECK(dm.drawFromPile() == Card()); //draw pile is empty before start
        std::cerr.rdbuf(oldCerr); //undo silence cerr
    }
}

// _____________________________________________________________________________
// Discard pile: discard, peekAtDiscard, drawFromDiscard, discardIsEmpty
// _____________________________________________________________________________
TEST_CASE("Discard pile") {
    SUBCASE("discard puts every card on top") {
        DeckManager dm;
        for (const Card &c : TestHelper::allCardTypes()) { // go through all card types
            dm.discard(c);
            CHECK(dm.peekAtDiscard() == c);
            CHECK_FALSE(dm.discardIsEmpty()); //cant be empty
        }

        std::streambuf *oldCerr = std::cerr.rdbuf(nullptr); //silence cerr
        dm.discard(TestHelper::makeCard(-1, 0));
        CHECK(dm.peekAtDiscard() == TestHelper::makeCard(-1, 0));
        dm.discard(TestHelper::makeCard(14, 3));
        CHECK(dm.peekAtDiscard() == TestHelper::makeCard(14, 3));
        dm.discard(Card(Rank::Three, Suit::Diamonds));
        CHECK(dm.peekAtDiscard() == Card(Rank::Three, Suit::Diamonds));
        dm.discard(Card(Rank::Nine, Suit::Hearts));
        CHECK(dm.peekAtDiscard() == Card(Rank::Nine, Suit::Hearts));
        std::cerr.rdbuf(oldCerr); //undo silence of cerr
    }

    SUBCASE("peekAtDiscard does not remove the card") {
        DeckManager dm;
        dm.discard(Card(Rank::Five, Suit::Hearts));
        CHECK(dm.peekAtDiscard() == Card(Rank::Five, Suit::Hearts));
        CHECK(dm.peekAtDiscard() == Card(Rank::Five, Suit::Hearts));
        CHECK(dm.getDiscardSize() == 1);
    }

    SUBCASE("drawFromDiscard is last in first out") {
        DeckManager dm;
        const std::vector<Card> types = TestHelper::allCardTypes(); //full vector with all card types
        for (const Card &c : types) dm.discard(c);
        for (int i = static_cast<int>(types.size()) - 1; i >= 0; i--) //last to first
            CHECK(dm.drawFromDiscard() == types[i]); // top = last
        CHECK(dm.discardIsEmpty()); //should be empty (went through size of the vector)
    }

    SUBCASE("drawFromDiscard on an empty discard pile") {
        std::streambuf *oldCerr = std::cerr.rdbuf(nullptr); //silence cerr
        DeckManager dm;
        CHECK(dm.drawFromDiscard() == Card()); //empty draw from discard
        CHECK(dm.discardIsEmpty()); //discard is empty
        std::cerr.rdbuf(oldCerr); //undo silence
    }
}

// _____________________________________________________________________________
// refillDrawPile
// _____________________________________________________________________________
TEST_CASE("refillDrawPile") {
    SUBCASE("moves everything except the top card") {
        DeckManager dm;
        const std::vector<Card> types = TestHelper::allCardTypes(); //vector of card types
        for (const Card &c : types) dm.discard(c);
        dm.refillDrawPile();
        CHECK(dm.getDiscardSize() == 1); //top card stays
        CHECK(dm.peekAtDiscard() == types.back()); //top card is = to last card added
        CHECK(dm.getDrawPileSize() == 6); // type of cards (7) - discard pile(1) = 6
    }

    SUBCASE("different discard pile sizes") {
        const int sizes[4] = {0, 2, 5, 41};
        for (int n : sizes) {
            DeckManager dm;
            for (int i = 0; i < n; i++) dm.discard(Card(Rank::Two, Suit::Clubs)); //fill discard pile with 2 of clubs
            dm.refillDrawPile();
            INFO(n << " discards");
            CHECK(dm.getDrawPileSize() == (n > 1 ? n - 1 : n));
            CHECK(dm.getDiscardSize() == (n > 1 ? 1 : n));
        }
    }
}

// _____________________________________________________________________________
// deal
// _____________________________________________________________________________
TEST_CASE("deal") {
    SUBCASE("fills positions 1-4 with the top 4 cards") {
        DeckManager dm;
        dm.startNewRound();
        DeckManager copy = dm;
        PlayHand hand;
        dm.deal(hand); //fulls hand
        for (int pos = 1; pos <= 4; pos++)
            CHECK(*hand.peekCard(pos) == copy.drawFromPile()); //hand pos = order of original deck
        CHECK(dm.getDrawPileSize() == copy.getDrawPileSize()); //draw the same amount for cards as deal()
    }

    SUBCASE("deal to different numbers of players") {
        std::streambuf *oldCerr = std::cerr.rdbuf(nullptr); //silence cerr
        const int players[4] = {0, 11, 2, 6}; //int = total players in that game
        const int left[4]    = {41, 0, 33, 17}; //left is the expected cards left
        for (int i = 0; i < 4; i++) {
            DeckManager dm;
            dm.startNewRound();
            for (int p = 0; p < players[i]; p++) {
                PlayHand hand;
                dm.deal(hand); //deal to all players
            }
            INFO(players[i] << " players");
            CHECK(dm.getDrawPileSize() == left[i]); // cards left = cards expected
        }
        std::cerr.rdbuf(oldCerr); // undo silence to cerr
    }
}

// _____________________________________________________________________________
// shuffle
// _____________________________________________________________________________
TEST_CASE("shuffle") {
    SUBCASE("keeps the same number of cards") {
        DeckManager dm;
        dm.startNewRound();
        const int before = dm.getDrawPileSize();  //size before change
        dm.shuffle();
        CHECK(dm.getDrawPileSize() == before); //shuffled dont change draw pile size
        CHECK(dm.getDrawPileSize() + dm.getDiscardSize() == dm.getDeckSize()); // total cards is unchanged
    }

    SUBCASE("changes the order") {
        DeckManager dm; //base
        dm.startNewRound();
        DeckManager original = dm; //same as base
        std::vector<Card> before;  //card vector before shuffle
        while (original.getDrawPileSize() > 0) before.push_back(original.drawFromPile());
        bool different = false;
        for (int i = 0; i < 10 && !different; i++) {
            DeckManager shuffled = dm; //same as base
            shuffled.shuffle();
            std::vector<Card> after; //card vector after shuffle
            while (shuffled.getDrawPileSize() > 0) after.push_back(shuffled.drawFromPile());
            if (after != before) different = true; //checks if vectors are the same.
        }
        CHECK(different);
    }
}

// _____________________________________________________________________________
// printDiscard
// _____________________________________________________________________________
TEST_CASE("printDiscard") {
    SUBCASE("empty discard pile") {
        DeckManager dm;
        std::ostringstream out;
        dm.printDiscard(out);
        CHECK(out.str() == "Empty Discard Pile\n");
    }

    SUBCASE("shows the top card and the size") {
        DeckManager dm;
        int size = 0;
        for (const Card &c : TestHelper::allCardTypes()) {
            dm.discard(c);
            size++;
            std::ostringstream out, expected;
            dm.printDiscard(out);
            expected << c << "\nDiscard Pile Size : " << size << "\n";
            CHECK(out.str() == expected.str()); //prints deck is empty
        }

        std::streambuf *oldCerr = std::cerr.rdbuf(nullptr); //silences cerr
        DeckManager below, above, random1, random2;
        below.discard(TestHelper::makeCard(-1, 0));
        above.discard(TestHelper::makeCard(14, 3));
        random1.discard(Card(Rank::Three, Suit::Diamonds));
        random2.discard(Card(Rank::Nine, Suit::Hearts));
        std::ostringstream o1, o2, o3, o4;
        below.printDiscard(o1);
        above.printDiscard(o2);
        random1.printDiscard(o3);
        random2.printDiscard(o4);
        CHECK(o1.str() == "unknown of Clubs\nDiscard Pile Size : 1\n");
        CHECK(o2.str() == "unknown of Spades\nDiscard Pile Size : 1\n");
        CHECK(o3.str() == "3 of Diamonds\nDiscard Pile Size : 1\n");
        CHECK(o4.str() == "9 of Hearts\nDiscard Pile Size : 1\n");
        std::cerr.rdbuf(oldCerr); //undo silence to cerr
    }
}

// _____________________________________________________________________________
// Full round
// _____________________________________________________________________________
TEST_CASE("Full round") {
    SUBCASE("never loses cards") {
        DeckManager dm;
        dm.startNewRound();
        PlayHand hand1, hand2;
        dm.deal(hand1);
        dm.deal(hand2);
        for (int turn = 0; turn < 500; turn++) { //discard alot
            dm.discard(dm.drawFromPile());
            INFO("turn " << turn);
            CHECK(dm.getDrawPileSize() + dm.getDiscardSize() + 8 == dm.getDeckSize()); //size is unchanged
        }
    }
}
