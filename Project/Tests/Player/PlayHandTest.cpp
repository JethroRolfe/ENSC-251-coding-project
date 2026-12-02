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
#include "doctest.h"
#include "PlayHand.hpp"
// _____________________________________________________________________________
// Constructor(s) and destructor
// _____________________________________________________________________________
TEST_CASE("Constructor") {
    SUBCASE("Default") {
        PlayHand ph;
        Card c1(Rank::Ace,Suit::Clubs);
        for (int i = 1; i <= 4; i++) {
            CHECK(c1 == *ph.peekCard(i));
            CHECK_FALSE(ph.isKnown(i));
        }
        CHECK_FALSE(ph.mustReplace(1));
        CHECK_FALSE(ph.mustReplace(2));
        CHECK_FALSE(ph.hasTemp(1));
        CHECK_FALSE(ph.hasTemp(2));
        CHECK(ph.peekTemp(1) == nullptr);
        CHECK(ph.peekTemp(2) == nullptr);
        CHECK(ph.handScore() == c1.rankValue()*4);
    }
}

// _____________________________________________________________________________
// setCard
// _____________________________________________________________________________
TEST_CASE("setCard") {
    PlayHand ph;
    Card c1(Rank::Ace,Suit::Clubs);
    Card c2(Rank::Seven,Suit::Diamonds);
    Card c3(Rank::Joker,Suit::Hearts);

    SUBCASE("Card 1") {

        for (int i = 1; i <= 4; i++) {
            CHECK(c1 == *ph.peekCard(i));
        }
        CHECK(ph.setCard(1,c2) == c1);

        CHECK(*ph.peekCard(1) == c2);
        CHECK(*ph.peekCard(2) == c1);
        CHECK(*ph.peekCard(3) == c1);
        CHECK(*ph.peekCard(4) == c1);
        CHECK(ph.peekTemp(1) == nullptr);
        CHECK(ph.peekTemp(2) == nullptr);

        for (int i = 1; i <= 4; i++) {
            CHECK_FALSE(ph.isKnown(i));
        }
        SUBCASE("Card 2") {
            CHECK(ph.setCard(3,c3) == c1);
            CHECK(*ph.peekCard(1) == c2);
            CHECK(*ph.peekCard(2) == c1);
            CHECK(*ph.peekCard(3) == c3);
            CHECK(*ph.peekCard(4) == c1);
            CHECK(ph.peekTemp(1) == nullptr);
            CHECK(ph.peekTemp(2) == nullptr);

            for (int i = 1; i <= 4; i++) {
                CHECK_FALSE(ph.isKnown(i));
            }
        }
    }
}
// _____________________________________________________________________________
// addCard
// _____________________________________________________________________________

TEST_CASE("addCard") {
    PlayHand ph;
    Card c1(Rank::Ace,Suit::Clubs);
    Card c2(Rank::Joker,Suit::Clubs);
    Card c3(Rank::King,Suit::Spades);

    SUBCASE("Card1") {
        CHECK(ph.addCard(c2,DeckChoice::DiscardPile) == 1);
        CHECK(*ph.peekTemp(1) == c2);
        CHECK(ph.peekTemp(2) == nullptr);
        CHECK(ph.mustReplace(1));
        CHECK_FALSE(ph.mustReplace(2));

        for (int i = 1; i <= 4; i++) {
            CHECK(*ph.peekCard(i) == c1);
        }
        SUBCASE("Card 2") {
            CHECK(ph.addCard(c3,DeckChoice::DrawPile) == 2);
            CHECK(*ph.peekTemp(1) == c2);
            CHECK(*ph.peekTemp(2) == c3);
            CHECK(ph.mustReplace(1));
            CHECK_FALSE(ph.mustReplace(2));

            CHECK(*ph.peekCard(1) == c1);
            CHECK(*ph.peekCard(2) == c1);
            CHECK(*ph.peekCard(3) == c1);
            CHECK(*ph.peekCard(4) == c1);

            for (int i = 1; i <= 4; i++) {
                CHECK(*ph.peekCard(i) == c1);
            }
        }
    }
}


// _____________________________________________________________________________
// replaceCard
// _____________________________________________________________________________

TEST_CASE("replaceCard") {
    PlayHand ph;
    Card c1(Rank::Ace,Suit::Clubs);
    Card c2(Rank::Joker,Suit::Clubs);
    Card c3(Rank::King,Suit::Spades);

    SUBCASE("Card 1") {
        ph.addCard(c2,DeckChoice::DiscardPile);
        CHECK(*ph.peekTemp(1) == c2);

        CHECK(ph.replaceCard(1,1) == c1);
        CHECK(ph.peekTemp(1) == nullptr);
        CHECK(ph.peekTemp(2) == nullptr);
        CHECK_FALSE(ph.hasTemp(1));
        CHECK_FALSE(ph.mustReplace(2));
        CHECK(ph.isKnown(1));

        for (int i = 2; i <= 4; i++) { //skips 1, its not = c1
            CHECK(*ph.peekCard(i) == c1);
        }

        CHECK(*ph.peekCard(1) == c2);
        CHECK(*ph.peekCard(2) == c1);
        CHECK(*ph.peekCard(3) == c1);
        CHECK(*ph.peekCard(4) == c1);

        SUBCASE("Card 2") {
            ph.addCard(c3,DeckChoice::DiscardPile);
            ph.addCard(c2,DeckChoice::DrawPile);
            CHECK(*ph.peekTemp(1) == c3);
            CHECK(*ph.peekTemp(2) == c2);

            CHECK(ph.replaceCard(1,1) == c2);
            CHECK(ph.replaceCard(2,2) == c1);
            CHECK(ph.peekTemp(1) == nullptr);
            CHECK(ph.peekTemp(2) == nullptr);
            CHECK_FALSE(ph.hasTemp(1));
            CHECK_FALSE(ph.hasTemp(2));
            CHECK(ph.isKnown(1));
            CHECK(ph.isKnown(2));

            CHECK(*ph.peekCard(1) == c3);
            CHECK(*ph.peekCard(2) == c2);
            CHECK(*ph.peekCard(3) == c1);
            CHECK(*ph.peekCard(4) == c1);
        }
    }
}

// _____________________________________________________________________________
// takeTemp
// _____________________________________________________________________________

TEST_CASE("takeTemp") {
    PlayHand ph;
    Card c1(Rank::Ace,Suit::Clubs);
    Card c2(Rank::Joker,Suit::Clubs);
    Card c3(Rank::King,Suit::Spades);

    SUBCASE("Card 1") {
        ph.addCard(c2,DeckChoice::DrawPile);
        CHECK(*ph.peekTemp(1) == c2);
        CHECK_FALSE(ph.mustReplace(1));
        CHECK_FALSE(ph.mustReplace(2));

        CHECK(ph.takeTemp(1) == c2);

        CHECK(ph.peekTemp(1) == nullptr);
        CHECK(ph.peekTemp(2) == nullptr);
        CHECK_FALSE(ph.mustReplace(1));
        CHECK_FALSE(ph.mustReplace(2));

        for (int i = 1; i <= 4; i++) { //skips 1, its not = c1
            CHECK(*ph.peekCard(i) == c1);
        }
    }

    SUBCASE("Card 2") {
        ph.addCard(c3,DeckChoice::DiscardPile);
        ph.addCard(c2,DeckChoice::DrawPile);
        CHECK(*ph.peekTemp(1) == c3);
        CHECK(*ph.peekTemp(2) == c2);
        CHECK(ph.mustReplace(1));
        CHECK_FALSE(ph.mustReplace(2));

        CHECK(ph.takeTemp(1) == Card{});
        CHECK(ph.takeTemp(2) == c2);

        CHECK(*ph.peekTemp(1) == c3);
        CHECK(ph.peekTemp(2) == nullptr);
        CHECK(ph.mustReplace(1));
        CHECK_FALSE(ph.mustReplace(2));

        for (int i = 1; i <= 4; i++) { //skips 1, its not = c1
            CHECK(*ph.peekCard(i) == c1);
        }

    }
}



// _____________________________________________________________________________
// hasTemp
// _____________________________________________________________________________

TEST_CASE("hasTemp") {
    PlayHand ph;
    Card c1(Rank::Ace,Suit::Clubs);
    Card c2(Rank::Joker,Suit::Clubs);
    Card c3(Rank::King,Suit::Spades);

    SUBCASE("Card 1 : takeCard") {
        CHECK_FALSE(ph.hasTemp(1));
        CHECK_FALSE(ph.hasTemp(2));
        ph.addCard(c2,DeckChoice::DrawPile);
        CHECK(*ph.peekTemp(1) == c2);
        CHECK_FALSE(ph.mustReplace(1));
        CHECK_FALSE(ph.mustReplace(2));

        CHECK(ph.hasTemp(1));
        CHECK_FALSE(ph.hasTemp(2));

        CHECK(ph.takeTemp(1) == c2);

        CHECK(ph.peekTemp(1) == nullptr);
        CHECK(ph.peekTemp(2) == nullptr);
        CHECK_FALSE(ph.mustReplace(1));
        CHECK_FALSE(ph.mustReplace(2));

        CHECK_FALSE(ph.hasTemp(1));
        CHECK_FALSE(ph.hasTemp(2));

        for (int i = 1; i <= 4; i++) { //skips 1, its not = c1
            CHECK(*ph.peekCard(i) == c1);
        }
    }
    SUBCASE("Card 2 : takeCard") {
        CHECK_FALSE(ph.hasTemp(1));
        CHECK_FALSE(ph.hasTemp(2));
        ph.addCard(c3,DeckChoice::DrawPile);
        ph.addCard(c2,DeckChoice::DrawPile);
        CHECK(*ph.peekTemp(1) == c3);
        CHECK_FALSE(ph.mustReplace(1));
        CHECK_FALSE(ph.mustReplace(2));

        CHECK(ph.hasTemp(1));
        CHECK(ph.hasTemp(2));

        CHECK(ph.takeTemp(1) == c3);
        CHECK(ph.takeTemp(2) == c2);

        CHECK(ph.peekTemp(1) == nullptr);
        CHECK(ph.peekTemp(2) == nullptr);
        CHECK_FALSE(ph.mustReplace(1));
        CHECK_FALSE(ph.mustReplace(2));

        CHECK_FALSE(ph.hasTemp(1));
        CHECK_FALSE(ph.hasTemp(2));

        for (int i = 1; i <= 4; i++) { //skips 1, its not = c1
            CHECK(*ph.peekCard(i) == c1);
        }
    }
}

// _____________________________________________________________________________
// mustReplace
// _____________________________________________________________________________

// _____________________________________________________________________________
// peekCard
// _____________________________________________________________________________

// _____________________________________________________________________________
// peekTemp
// _____________________________________________________________________________

// _____________________________________________________________________________
// swapPositions
// _____________________________________________________________________________

// _____________________________________________________________________________
// isValidPos
// _____________________________________________________________________________

// _____________________________________________________________________________
// isKnown
// _____________________________________________________________________________

// _____________________________________________________________________________
// setKnown
// _____________________________________________________________________________

// _____________________________________________________________________________
// clear
// _____________________________________________________________________________

// _____________________________________________________________________________
// printHidden
// _____________________________________________________________________________

// _____________________________________________________________________________
// printRevealed
// _____________________________________________________________________________

// _____________________________________________________________________________
// handScore
// _____________________________________________________________________________
