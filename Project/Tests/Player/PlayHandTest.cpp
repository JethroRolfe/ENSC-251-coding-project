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
#include <sstream>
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

TEST_CASE("isValidPos") {
    PlayHand ph;

    SUBCASE("all valid Positions") {
        for (int i = -9; i <= 9; i++) {
            if (i < 1 || i > 4) {
                CHECK_FALSE(ph.isValidPos(i));
            } else
                CHECK(ph.isValidPos(i));
        }
        }
    SUBCASE("Very invalid Positions") {
        CHECK_FALSE(ph.isValidPos(-100));
        CHECK_FALSE(ph.isValidPos(100));
        CHECK_FALSE(ph.isValidPos(INT_MIN));
        CHECK_FALSE(ph.isValidPos(INT_MAX));

    }
}


// _____________________________________________________________________________
// isKnown
// _____________________________________________________________________________

TEST_CASE("isKnown") {
    PlayHand ph;
    SUBCASE("False for all pos in new hand") {
        for (int i = -9; i <= 9; i++) {
            CHECK_FALSE(ph.isKnown(i));
        }
    }
    SUBCASE("SetKnow changes to is Know") {
        for (int i = -9; i <= 9; i++) {
            if (i >= 1 && i <= 4) {
                ph.setKnown(i,true);
                CHECK(ph.isKnown(i));
                ph.setKnown(i,false);
                CHECK_FALSE(ph.isKnown(i));
            }
            CHECK_FALSE(ph.isKnown(i));

        }
    }
}

// _____________________________________________________________________________
// setKnown
// _____________________________________________________________________________

TEST_CASE("setKnown") {
    PlayHand ph;
    SUBCASE("Set to True") {
        for (int i = 1; i <= 4; i++) {
            ph.setKnown(i,true);
            if (i >= 1) {
                for (int j = 1; j <= i; j++) {
                    CHECK(ph.isKnown(j));
                }
                for (int k = 4; k > i; k--) {
                    CHECK_FALSE(ph.isKnown(k));
                }
            }
        }
    }
    SUBCASE("Set to false") {
        for (int i = 1; i <= 4; i++) {
            ph.setKnown(i,true);
        }
        for (int i = 1; i <= 4; i++) {
            ph.setKnown(i,false);
            if (i >= 1) {
                for (int j = 1; j <= i; j++) {
                    CHECK_FALSE(ph.isKnown(j));
                }
                for (int k = 4; k > i; k--) {
                    CHECK(ph.isKnown(k));
                }
            }
        }
    }
}

// _____________________________________________________________________________
// clear
// _____________________________________________________________________________

TEST_CASE("clear") {
    PlayHand ph;

    Card c0(Rank::Ace,Suit::Clubs);
    Card c1(Rank::Ten,Suit::Clubs);
    Card c2(Rank::Joker,Suit::Diamonds);
    Card c3(Rank::King,Suit::Spades);
    Card c4(Rank::Six,Suit::Hearts);

    std::vector<Card> cards = {c1,c2,c3,c4};

    SUBCASE("clear") {
        for (int i = 1; i <= 4; i++) {
            ph.setCard(i,cards[i - 1]);
            CHECK_FALSE(*ph.peekCard(i) == c0);
            }
        ph.addCard(c1,DeckChoice::DiscardPile);
        ph.addCard(c1,DeckChoice::DiscardPile);

        CHECK(ph.mustReplace(1));
        CHECK(ph.mustReplace(2));

        ph.clear();
        for (int i = 1; i <= 4; i++) {
            CHECK(*ph.peekCard(i) == c0);
        }
        CHECK(ph.peekTemp(1) == nullptr);
        CHECK(ph.peekTemp(2) == nullptr);

        CHECK_FALSE(ph.mustReplace(1));
        CHECK_FALSE(ph.mustReplace(2));
    }
}

// _____________________________________________________________________________
// printHidden
// _____________________________________________________________________________

TEST_CASE("printHidden") {
    PlayHand ph;
    Card c0(Rank::Ace,Suit::Clubs);
    std::ostringstream output;

    ph.addCard(c0,DeckChoice::DrawPile);
    ph.addCard(c0,DeckChoice::DrawPile);

    SUBCASE("Easy Mode false") {
        ph.printHidden(output, false);
        CHECK(output.str() == "[?] [?] [?] [?]\n");
        output.str("");
        output.clear();

        ph.setKnown(1,true);
        ph.setKnown(4,true);

        ph.printHidden(output, false);
        CHECK(output.str() == "[?] [?] [?] [?]\n");
        output.str("");
        output.clear();
    }
    SUBCASE("Easy Mode True") {
        ph.printHidden(output, true);
        CHECK(output.str() == "[?] [?] [?] [?]\n");
        output.str("");
        output.clear();

        ph.setKnown(1,true);
        ph.setKnown(4,true);

        ph.printHidden(output, true);
        CHECK(output.str() == "[Ace of Clubs] [?] [?] [Ace of Clubs]\n");
        output.str("");
        output.clear();
    }

}

// _____________________________________________________________________________
// printRevealed
// _____________________________________________________________________________

TEST_CASE("printRevealed") {
    PlayHand ph;
    Card c0(Rank::Ace,Suit::Clubs);
    Card c1(Rank::Ten,Suit::Clubs);
    Card c2(Rank::Joker,Suit::Diamonds);
    Card c3(Rank::King,Suit::Spades);
    Card c4(Rank::Six,Suit::Hearts);
    std::ostringstream output;

    ph.addCard(c0,DeckChoice::DrawPile);
    ph.addCard(c0,DeckChoice::DrawPile);

    SUBCASE("Not know") {
        ph.printRevealed(output);
        CHECK(output.str() == "[Ace of Clubs] [Ace of Clubs] [Ace of Clubs] [Ace of Clubs]\n");
        output.str("");
        output.clear();

        ph.setCard(1,c1);
        ph.setCard(2,c2);
        ph.setCard(3,c3);
        ph.setCard(4,c4);

        ph.printRevealed(output);
        CHECK(output.str() == "[10 of Clubs] [Joker] [King of Spades] [6 of Hearts]\n");
        output.str("");
        output.clear();
    }
    SUBCASE("Know") {
        ph.setKnown(1,true);
        ph.setKnown(2,true);
        ph.setKnown(3,true);
        ph.setKnown(4,true);

        ph.printRevealed(output);
        CHECK(output.str() == "[Ace of Clubs] [Ace of Clubs] [Ace of Clubs] [Ace of Clubs]\n");
        output.str("");
        output.clear();

        ph.setCard(1,c1);
        ph.setCard(2,c2);
        ph.setCard(3,c3);
        ph.setCard(4,c4);

        ph.printRevealed(output);
        CHECK(output.str() == "[10 of Clubs] [Joker] [King of Spades] [6 of Hearts]\n");
        output.str("");
        output.clear();
    }
}

// _____________________________________________________________________________
// handScore
// _____________________________________________________________________________

TEST_CASE("handScore") {
    PlayHand ph;

    Card c0(Rank::Ace,Suit::Clubs);
    Card c1(Rank::Ten,Suit::Clubs);
    Card c2(Rank::Joker,Suit::Diamonds);
    Card c3(Rank::King,Suit::Spades);
    Card c4(Rank::Six,Suit::Hearts);

    std::vector<Card> cards = {c1,c2,c3,c4};

    ph.addCard(c1,DeckChoice::DrawPile);
    ph.addCard(c1,DeckChoice::DrawPile);

    SUBCASE("Default hand") {
        CHECK(ph.handScore() == c0.rankValue()*4);
    }
    SUBCASE("c1,c2,c3,c4") {
        for (int i = 1; i <= 4; i++) {
            ph.setCard(i,cards[i - 1]);
        }
        CHECK(ph.handScore() == (c1.rankValue() + c4.rankValue()));

    }
    SUBCASE("Joker = 0") {
        ph.setCard(1,c2);
        ph.setCard(2,c3);
        CHECK(ph.handScore() == (c0.rankValue() + c0.rankValue()));
    }
    SUBCASE("Swap dones't change scores") {
        ph.swapPositions(1,2);
        CHECK(ph.handScore() == c0.rankValue()*4);
    }
    SUBCASE("Temp is unchange") {
        CHECK(*ph.peekTemp(1) == c1);
        CHECK(*ph.peekTemp(2) == c1);
    }
}