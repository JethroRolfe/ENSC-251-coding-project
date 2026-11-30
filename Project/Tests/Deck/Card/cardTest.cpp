//
// Created by Jet on 11/21/2026.
//
#include "doctest.h"
#include "../../TestHelper.hpp"
#include <sstream>

// _____________________________________________________________________________
// Constructors
// _____________________________________________________________________________
TEST_CASE("Constructors") {
    SUBCASE("Default constructor is Ace of Clubs") {
        Card c;                                                  // default card
        CHECK(c == TestHelper::makeCard(1, 0));
    }

    SUBCASE("Card(Rank, Suit) stores what it is given") {
        std::streambuf *oldCerr = std::cerr.rdbuf(nullptr); // silence cerr
        for (const Card &c : TestHelper::allCardTypes()) { // go through allCardTypes
            Card copy(static_cast<Rank>(c.getRank()), static_cast<Suit>(c.getSuit()));
            INFO("rank " << c.getRank() << ", suit " << c.getSuit());
            CHECK(copy.getRank() == c.getRank()); //  new card rank = original rank
            CHECK(copy.getSuit() == c.getSuit()); //  new card suit = original suit
        }

        // choosen values
        const Card below = TestHelper::makeCard(-1, 0);           // one below   (rank -1)
        const Card above = TestHelper::makeCard(14, 3);           // one above   (rank 14)
        const Card random1(Rank::Three, Suit::Diamonds);          // one random value
        const Card random2(Rank::Nine, Suit::Hearts);             // one random value
        CHECK(below.getRank() == -1);                             // rank = -1 (kept even though invalid)
        CHECK(above.getRank() == 14);                             // rank = 14 (kept even though invalid)
        CHECK(random1.getRank() == 3);                            // rank = 3
        CHECK(random2.getSuit() == 2);                            // suit = Hearts
        std::cerr.rdbuf(oldCerr); // undo the silence to cerr
    }

    SUBCASE("Card(index, suitSize) matches every valid card") {
        for (const Card &c : TestHelper::allCardTypes()) { // go through allCardTypes
            if (c.isJoker()) continue;                      // skip jokers
            const int index = (c.getRank() - 1) * 4 + c.getSuit(); // create the index
            INFO(c << " = index " << index);
            CHECK(Card(index, 4) == c);                     // card(index) = original card
        }

        // choosen values
        std::streambuf *oldCerr = std::cerr.rdbuf(nullptr); // silence cerr
        CHECK_FALSE(Card(-1, 4).isValid());                         // one below   (index -1: suit -1)
        CHECK_FALSE(Card(52, 4).isValid());                         // one above   (index 52: rank 14)
        CHECK(Card(9, 4)  == Card(Rank::Three, Suit::Diamonds));    // one random value (index 9)
        CHECK(Card(34, 4) == Card(Rank::Nine, Suit::Hearts));       // one random value (index 34)
        std::cerr.rdbuf(oldCerr); // undo the silence to cerr
    }
}

// _____________________________________________________________________________
// isValid
// _____________________________________________________________________________
TEST_CASE("isValid") {
    SUBCASE("isValid matches isInRange for every value plus the edges") {
        std::streambuf *oldCerr = std::cerr.rdbuf(nullptr); // silence cerr
        for (const Card &c : TestHelper::allCardTypes()) { // go through allCardTypes
            INFO("rank " << c.getRank() << ", suit " << c.getSuit());
            CHECK(c.isValid() == TestHelper::isInRange(c.getRank(), c.getSuit())); // isValid = isInRange
        }

        // choosen values
        CHECK_FALSE(TestHelper::makeCard(-1, 0).isValid());          // one below   (rank -1)
        CHECK_FALSE(TestHelper::makeCard(14, 3).isValid());          // one above   (rank 14)
        CHECK(Card(Rank::Three, Suit::Diamonds).isValid());          // one random value
        CHECK(Card(Rank::Nine, Suit::Hearts).isValid());             // one random value
        std::cerr.rdbuf(oldCerr); // undo the silence to cerr
    }

    SUBCASE("every valid card is valid") {
        for (const Card &c : TestHelper::allCardTypes()) { // go through allCardTypes
            INFO(c);
            CHECK(c.isValid());                             // isValid = true (allCardTypes)
        }

        // choosen values
        std::streambuf *oldCerr = std::cerr.rdbuf(nullptr); // silence cerr
        CHECK_FALSE(TestHelper::makeCard(1, -1).isValid());          // one below   (suit -1)
        CHECK_FALSE(TestHelper::makeCard(1, 4).isValid());           // one above   (suit 4)
        CHECK(Card(Rank::Three, Suit::Diamonds).isValid());          // one random value
        CHECK(Card(Rank::Nine, Suit::Hearts).isValid());             // one random value
        std::cerr.rdbuf(oldCerr); // undo the silence to cerr
    }
}

// _____________________________________________________________________________
// rankValue, isFaceCard, isJoker
// _____________________________________________________________________________
TEST_CASE("rankValue, isFaceCard, isJoker") {
    SUBCASE("rankValue") {
        for (const Card &c : TestHelper::allCardTypes()) { // go through allCardTypes
            INFO(c);
            if (c.isJoker() || c.isFaceCard())              // if joker or power card
                CHECK(c.rankValue() == 0);                         // rankValue = 0
            else                                            // if number card
                CHECK(c.rankValue() == c.getRank() + c.getSuit()); // rankValue = rank + suit
        }

        // choosen values
        std::streambuf *oldCerr = std::cerr.rdbuf(nullptr); // silence cerr
        CHECK(TestHelper::makeCard(-1, 0).rankValue() == -1);        // one below   (-1 + 0, no check for invalid)
        CHECK(TestHelper::makeCard(14, 3).rankValue() == 17);        // one above   (14 + 3, no check for invalid)
        CHECK(Card(Rank::Three, Suit::Diamonds).rankValue() == 4);   // one random value (3 + 1)
        CHECK(Card(Rank::Nine, Suit::Hearts).rankValue() == 11);     // one random value (9 + 2)
        std::cerr.rdbuf(oldCerr); // undo the silence to cerr
    }

    SUBCASE("isFaceCard and isJoker") {
        for (const Card &c : TestHelper::allCardTypes()) { // go through allCardTypes
            const int r = c.getRank();
            INFO("rank " << r << ", suit " << c.getSuit());
            CHECK(c.isFaceCard() == (r >= 11 && r <= 13)); // isFaceCard = rank is Jack, Queen or King
            CHECK(c.isJoker()    == (r == 0));             // isJoker = rank is Joker
        }

        // choosen values
        std::streambuf *oldCerr = std::cerr.rdbuf(nullptr); // silence cerr
        CHECK_FALSE(TestHelper::makeCard(-1, 0).isJoker());          // one below   (rank -1 is not a joker)
        CHECK_FALSE(TestHelper::makeCard(14, 3).isFaceCard());       // one above   (rank 14 is not a face card)
        CHECK_FALSE(Card(Rank::Three, Suit::Diamonds).isFaceCard()); // one random value
        CHECK(Card(Rank::Queen, Suit::Hearts).isFaceCard());         // one random value
        std::cerr.rdbuf(oldCerr); // undo the silence to cerr
    }
}

// _____________________________________________________________________________
// Comparison operators
// _____________________________________________________________________________
TEST_CASE("Comparison operators") {
    SUBCASE("operator== compares rank AND suit") {
        for (const Card &a : TestHelper::allCardTypes())       // go through allCardTypes
            for (const Card &b : TestHelper::allCardTypes()) { // vs every other card
                INFO(a << "  vs  " << b);
                const bool same = a.getRank() == b.getRank() && a.getSuit() == b.getSuit(); // same rank and suit
                CHECK((a == b) == same);                        // a == b = same rank and suit
            }

        // choosen values
        std::streambuf *oldCerr = std::cerr.rdbuf(nullptr); // silence cerr
        CHECK_FALSE(TestHelper::makeCard(-1, 0) == Card(Rank::Joker, Suit::Clubs)); // one below   (rank -1 != Joker)
        CHECK_FALSE(TestHelper::makeCard(14, 3) == Card(Rank::King, Suit::Spades)); // one above   (rank 14 != King)
        CHECK(Card(Rank::Three, Suit::Diamonds) == Card(Rank::Three, Suit::Diamonds)); // one random value (same card)
        CHECK_FALSE(Card(Rank::Nine, Suit::Hearts) == Card(Rank::Nine, Suit::Clubs));  // one random value (same rank, other suit)
        std::cerr.rdbuf(oldCerr); // undo the silence to cerr
    }

    SUBCASE("operator< and operator> on every pair of cards") {
        for (const Card &a : TestHelper::allCardTypes())       // go through allCardTypes
            for (const Card &b : TestHelper::allCardTypes()) { // vs every other card
                INFO(a << "  vs  " << b);

                CHECK_FALSE((a < b && a > b));                   // a < b and a > b = false (cards cant be greater than and less then each other)
                CHECK((a < b) == (b > a));                       // a < b = b > a

                if (a.rankValue() < b.rankValue()) CHECK(a < b); // a < b = true (lower value)
                if (a.rankValue() > b.rankValue()) CHECK(a > b); // a > b = true (higher value)
                if (a.rankValue() == b.rankValue() && a.getSuit() < b.getSuit()) // same value
                    CHECK(a < b);                                // a < b = true (lower suit)
                if (a == b) {                                    // same card
                    CHECK_FALSE(a < b);                          // a < b = false
                    CHECK_FALSE(a > b);                          // a > b = false
                }
            }

        // choosen values
        std::streambuf *oldCerr = std::cerr.rdbuf(nullptr); // silence cerr
        CHECK(TestHelper::makeCard(-1, 0) < Card(Rank::Joker, Suit::Clubs));       // one below   (-1 < 0)
        CHECK(TestHelper::makeCard(14, 3) > Card(Rank::Ten, Suit::Spades));        // one above   (17 > 13)
        CHECK(Card(Rank::Three, Suit::Diamonds) < Card(Rank::Nine, Suit::Hearts)); // one random value (4 < 11)
        CHECK(Card(Rank::Ace, Suit::Spades) > Card(Rank::Three, Suit::Diamonds));  // one random value (4 = 4, Spades > Diamonds)
        std::cerr.rdbuf(oldCerr); // undo the silence to cerr
    }
}

// _____________________________________________________________________________
// Stream operators
// _____________________________________________________________________________
TEST_CASE("Stream operators") {
    SUBCASE("operator<< then operator>> gives the same card") {
        for (const Card &c : TestHelper::allCardTypes()) { // go through allCardTypes
            if (c.isJoker()) continue;                      // skip jokers
            std::stringstream ss;
            ss << c;                                        // print the card
            Card back;
            ss >> back;                                     // read it back
            INFO(c << " printed as \"" << ss.str() << "\"");
            CHECK(back == c);                               // card read back = original card
        }

        // choosen values
        std::streambuf *oldCerr = std::cerr.rdbuf(nullptr); // silence cerr
        std::ostringstream below, above;
        below << TestHelper::makeCard(-1, 0);
        above << TestHelper::makeCard(14, 3);
        CHECK(below.str() == "unknown of Clubs");                    // one below   (rank -1 has no name)
        CHECK(above.str() == "unknown of Spades");                   // one above   (rank 14 has no name)
        std::cerr.rdbuf(oldCerr); // undo the silence to cerr
        std::stringstream random1("3 of Diamonds"), random2("9 of Hearts");
        Card read1, read2;
        random1 >> read1;
        random2 >> read2;
        CHECK(read1 == Card(Rank::Three, Suit::Diamonds));           // one random value
        CHECK(read2 == Card(Rank::Nine, Suit::Hearts));              // one random value
    }

    SUBCASE("operator<< prints a Joker as just \"Joker\"") {
        for (const Card &c : TestHelper::allCardTypes()) { // go through allCardTypes
            if (!c.isJoker()) continue;                     // only jokers
            std::ostringstream out;
            out << c;                                       // print the joker
            CHECK(out.str() == "Joker");                    // printed = "Joker"
        }

        // choosen values
        std::streambuf *oldCerr = std::cerr.rdbuf(nullptr); // silence cerr
        std::ostringstream below, above, random1, random2;
        below   << TestHelper::makeCard(0, -1);
        above   << TestHelper::makeCard(0, 4);
        random1 << Card(Rank::Joker, Suit::Diamonds);
        random2 << Card(Rank::Joker, Suit::Spades);
        CHECK(below.str() == "Joker");                               // one below   (joker with suit -1)
        CHECK(above.str() == "Joker");                               // one above   (joker with suit 4)
        CHECK(random1.str() == "Joker");                             // one random value
        CHECK(random2.str() == "Joker");                             // one random value
        std::cerr.rdbuf(oldCerr); // undo the silence to cerr
    }

    SUBCASE("operator>> skips an invalid card and reads the next one") {
        std::streambuf *oldCerr = std::cerr.rdbuf(nullptr); // silence cerr
        std::streambuf *oldCout = std::cout.rdbuf(nullptr); // silence cout
        for (const Card &valid : TestHelper::allCardTypes()) { // go through allCardTypes
            if (valid.isJoker()) continue;               // skip jokers
            std::stringstream ss;
            ss << TestHelper::makeCard(-1, 0) << " " << valid;   // print the invalid card then the valid card
            Card returned;
            ss >> returned;                                 // read: skips invalid, reads valid
            INFO("input \"" << ss.str() << "\"");
            CHECK(returned == valid);                        // card read = valid card
        }

        // choosen values
        std::stringstream below("unknown of Clubs 3 of Diamonds");   // one below   (rank -1 printed)
        std::stringstream above("unknown of Spades 9 of Hearts");    // one above   (rank 14 printed)
        std::stringstream random1("Eleven of Clubs 5 of Hearts");    // one random value (bad rank word)
        std::stringstream random2("Ace from Clubs Ace of Clubs");    // one random value (missing "of")
        Card c1, c2, c3, c4;
        below >> c1;
        above >> c2;
        random1 >> c3;
        random2 >> c4;
        CHECK(c1 == Card(Rank::Three, Suit::Diamonds));              // card read = 3 of Diamonds
        CHECK(c2 == Card(Rank::Nine, Suit::Hearts));                 // card read = 9 of Hearts
        CHECK(c3 == Card(Rank::Five, Suit::Hearts));                 // card read = 5 of Hearts
        CHECK(c4 == Card(Rank::Ace, Suit::Clubs));                   // card read = Ace of Clubs
        std::cout.rdbuf(oldCout); // undo the silence to cout
        std::cerr.rdbuf(oldCerr); // undo the silence to cerr
    }
}
