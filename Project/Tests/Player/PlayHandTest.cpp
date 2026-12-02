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
#include <vector>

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

TEST_CASE("mustReplace") {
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

        ph.clear();
        CHECK_FALSE(ph.mustReplace(1));
        CHECK_FALSE(ph.mustReplace(2));
    }
}


// _____________________________________________________________________________
// peekCard
// _____________________________________________________________________________

TEST_CASE("peekCard") {
    PlayHand ph;
    Card c1(Rank::Ace,Suit::Clubs);
    Card c2(Rank::Joker,Suit::Clubs);
    Card c3(Rank::King,Suit::Spades);

    SUBCASE("Card 1") {
        for (int i = 1; i <= 4; i++) {
            //skips 1, its not = c1
            CHECK(*ph.peekCard(i) == c1);
        }

        ph.setCard(1,c2);

        for (int i = 1; i <= 4; i++) {//skips 1, its not = c1
            if (i == 1)  CHECK(*ph.peekCard(i) == c2);
            else CHECK(*ph.peekCard(i) == c1);
        }
    }
    SUBCASE("Card 2") {
        for (int i = 1; i <= 4; i++) {
            //skips 1, its not = c1
            CHECK(*ph.peekCard(i) == c1);
        }

        for (int i = 3; i <= 4; i++) {
            ph.setCard(i,c3);
        }

        for (int i = 1; i <= 4; i++) {//skips 1, its not = c1
            if (i >= 3)  CHECK(*ph.peekCard(i) == c3);
            else CHECK(*ph.peekCard(i) == c1);
        }
    }
    SUBCASE("Card 3") {
        for (int i = 1; i <= 4; i++) {
            //skips 1, its not = c1
            CHECK(*ph.peekCard(i) == c1);
        }

        for (int i = 2; i <= 4; i++) {
            ph.setCard(i,c2);
        }

        for (int i = 1; i <= 4; i++) {//skips 1, its not = c1
            if (i >= 2)  CHECK(*ph.peekCard(i) == c2);
            else CHECK(*ph.peekCard(i) == c1);
        }
    }
    SUBCASE("Card 4") {
        for (int i = 1; i <= 4; i++) {
            //skips 1, its not = c1
            CHECK(*ph.peekCard(i) == c1);
        }

        for (int i = 1; i <= 4; i++) {
            ph.setCard(i,c2);
        }

        for (int i = 1; i <= 4; i++) {//skips 1, its not = c1
            if (i >= 1)  CHECK(*ph.peekCard(i) == c2);
            else CHECK(*ph.peekCard(i) == c1);
        }
    }
}

// _____________________________________________________________________________
// peekTemp
// _____________________________________________________________________________

TEST_CASE("peekTemp") {
    PlayHand ph;
    Card c1(Rank::Ace,Suit::Clubs);
    Card c2(Rank::Joker,Suit::Clubs);
    Card c3(Rank::King,Suit::Spades);

    SUBCASE("Card 1") {
        for (int i = 1; i <= 4; i++) {
            //skips 1, its not = c1
            CHECK(*ph.peekCard(i) == c1);
        }

        CHECK(ph.peekTemp(1) == nullptr);
        CHECK(ph.peekTemp(2) == nullptr);

        ph.addCard(c2,DeckChoice::DrawPile);

        CHECK(*ph.peekTemp(1) == c2);
        CHECK(ph.peekTemp(2) == nullptr);

        SUBCASE("Card 2") {
            ph.addCard(c3,DeckChoice::DrawPile);

            CHECK(*ph.peekTemp(1) == c2);
            CHECK(*ph.peekTemp(2) == c3);
            SUBCASE("Card 3") {
                CHECK(ph.addCard(c2,DeckChoice::DiscardPile) == 0);

                CHECK(*ph.peekTemp(1) == c2);
                CHECK(*ph.peekTemp(2) == c3);

                SUBCASE("remove the temps with takeTemp") {
                    (void)ph.takeTemp(1);
                    (void)ph.takeTemp(2);
                    CHECK(ph.peekTemp(1) == nullptr);
                    CHECK(ph.peekTemp(2) == nullptr);
                }

                SUBCASE("remove the temps with clear") {
                    ph.addCard(c2,DeckChoice::DrawPile);
                    ph.addCard(c3,DeckChoice::DrawPile);
                    ph.clear();
                    CHECK(ph.peekTemp(1) == nullptr);
                    CHECK(ph.peekTemp(2) == nullptr);
                }
            }
        }
    }
}

// _____________________________________________________________________________
// swapPositions
// _____________________________________________________________________________

TEST_CASE("swapPositions") {
    PlayHand ph;
    Card c1(Rank::Ace,Suit::Clubs);
    Card c2(Rank::Joker,Suit::Diamonds);
    Card c3(Rank::King,Suit::Spades);
    Card c4(Rank::Six,Suit::Hearts);

    std::vector<Card> cards = {c2,c3,c4,c1};

    SUBCASE("all Positions") {
        ph.addCard(c1,DeckChoice::DrawPile);
        ph.addCard(c2,DeckChoice::DiscardPile);

        for (int i = 1; i <= 4; i++) {
            //skips 1, its not = c1
            CHECK(*ph.peekCard(i) == c1);
        }

        for (int i = 0; i < 4; i++) {
            ph.setCard(i+1,cards[i]);
        }

        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                ph.swapPositions(i+1,j+1);
                std::swap(cards[i],cards[j]);

                CHECK(*ph.peekCard(i+1) == cards[i]);
                CHECK(*ph.peekCard(j+1) == cards[j]);
            }
        }

        SUBCASE("Temp Check 1") {
            CHECK(*ph.peekTemp(1) == c1);
            CHECK(*ph.peekTemp(2) == c2);
        }

        SUBCASE("Known Check") {
            ph.setKnown(1,true);
            ph.swapPositions(1,4);
            CHECK_FALSE(ph.isKnown(1));
            CHECK(ph.isKnown(4));
            CHECK(*ph.peekCard(1) == cards[3]);
            CHECK(*ph.peekCard(4) == cards[0]);
        }

        SUBCASE("Invalid values Check") {
            for (int i = 0; i < 4; i++) {
                for (int j = 5; j <= 10; j++) {
                    ph.swapPositions(i,j);
                    CHECK(*ph.peekCard(i+1) == cards[i]);
                }
            }
            SUBCASE("Temp Check 2") {
                CHECK(*ph.peekTemp(1) == c1);
                CHECK(*ph.peekTemp(2) == c2);
            }
        }

    }
}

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
