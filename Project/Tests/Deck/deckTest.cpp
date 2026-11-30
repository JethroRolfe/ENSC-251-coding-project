//
// Created by Jet on 11/21/2026.
//
#include "doctest.h"
#include "../TestHelper.hpp"
#include "../../Deck/deck.hpp"
#include <algorithm>
#include <sstream>
#include <vector>

// _____________________________________________________________________________
// Helpers
// _____________________________________________________________________________

static void addAll(Deck &deck, const std::vector<Card> &cards) { // adds the cards in order
    for (const Card &c : cards) deck.addCard(c);
}

static std::vector<Card> drawAll(Deck &deck) { // draws every card, top first
    std::vector<Card> cards;
    while (!deck.isEmpty()) cards.push_back(deck.drawTopCard());
    return cards;
}

// _____________________________________________________________________________
// Empty deck
// _____________________________________________________________________________

TEST_CASE("Empty deck") {
    SUBCASE("Default constructor is an empty deck") {
        Deck d;
        CHECK(d.isEmpty());          // isEmpty = true
        CHECK(d.getNumCards() == 0); // num cards = 0
    }

    SUBCASE("drawTopCard and peekTopCard on an empty deck") {
        std::streambuf *oldCerr = std::cerr.rdbuf(nullptr); // silence cerr
        Deck d;
        CHECK(d.drawTopCard() == Card()); // drawn card = default card
        CHECK(d.peekTopCard() == Card()); // peeked card = default card
        CHECK(d.getNumCards() == 0);      // num cards = 0 (not negative)
        std::cerr.rdbuf(oldCerr); // undo the silence to cerr
    }
}

// _____________________________________________________________________________
// addCard, drawTopCard, peekTopCard
// _____________________________________________________________________________

TEST_CASE("addCard, drawTopCard, peekTopCard") {
    SUBCASE("addCard puts every card on top") {
        Deck d;
        int count = 0;
        CHECK(d.getNumCards() == 0);      // 0 cards
        for (const Card &c : TestHelper::allCardTypes()) { // go through allCardTypes
            INFO(c);
            CHECK(d.addCard(c));               // addCard = true
            count++;
            CHECK(d.peekTopCard() == c);       // top card = card added
            CHECK(d.getNumCards() == count);   // num cards = cards added
        }

        // choosen values
        std::streambuf *oldCerr = std::cerr.rdbuf(nullptr); // silence cerr
        const Card below = TestHelper::makeCard(-1, 0);           // one below   (rank -1)
        const Card above = TestHelper::makeCard(14, 3);           // one above   (rank 14)
        const Card random1(Rank::Three, Suit::Diamonds);          // one random value
        const Card random2(Rank::Nine, Suit::Hearts);             // one random value
        Deck chosen;
        CHECK(chosen.addCard(below));                             // addCard = true (even invalid)
        CHECK(chosen.peekTopCard() == below);                     // top card = one below
        CHECK(chosen.addCard(above));                             // addCard = true (even invalid)
        CHECK(chosen.peekTopCard() == above);                     // top card = one above
        CHECK(chosen.addCard(random1));                           // addCard = true
        CHECK(chosen.peekTopCard() == random1);                   // top card = random value
        CHECK(chosen.addCard(random2));                           // addCard = true
        CHECK(chosen.peekTopCard() == random2);                   // top card = random value
        CHECK(chosen.getNumCards() == 4);                         // num cards = 4
        std::cerr.rdbuf(oldCerr); // undo the silence to cerr
    }

    SUBCASE("drawTopCard is last in first out") {
        const std::vector<Card> cards = TestHelper::allCardTypes();
        Deck d;
        addAll(d, cards);
        for (int i = static_cast<int>(cards.size()) - 1; i >= 0; i--) { // go from all cards last to all cards first
            INFO(cards[i]);
            CHECK(d.drawTopCard() == cards[i]); // drawn card = last card added
            CHECK(d.getNumCards() == i);        // num cards = i
        }
        CHECK(d.isEmpty());                     // isEmpty = true (deck should be empty)

        // choosen values
        std::streambuf *oldCerr = std::cerr.rdbuf(nullptr); // silence cerr
        Deck chosen;
        chosen.addCard(TestHelper::makeCard(-1, 0));              // one below   (rank -1)
        chosen.addCard(TestHelper::makeCard(14, 3));              // one above   (rank 14)
        chosen.addCard(Card(Rank::Three, Suit::Diamonds));        // one random value
        chosen.addCard(Card(Rank::Nine, Suit::Hearts));           // one random value
        CHECK(chosen.drawTopCard() == Card(Rank::Nine, Suit::Hearts));     // drawn card = last added
        CHECK(chosen.drawTopCard() == Card(Rank::Three, Suit::Diamonds));  // drawn card = 3rd added
        CHECK(chosen.drawTopCard() == TestHelper::makeCard(14, 3));        // drawn card = 2nd added
        CHECK(chosen.drawTopCard() == TestHelper::makeCard(-1, 0));        // drawn card = 1st added
        CHECK(chosen.isEmpty());                                           // isEmpty = true
        std::cerr.rdbuf(oldCerr); // undo the silence to cerr
    }

    SUBCASE("peekTopCard does not remove the card") {
        Deck d;
        for (const Card &c : TestHelper::allCardTypes()) { // go through allCardTypes
            d.addCard(c);
            const int count = d.getNumCards();
            INFO(c);
            CHECK(d.peekTopCard() == c);       // first peek = card added
            CHECK(d.peekTopCard() == c);       // second peek = same card
            CHECK(d.getNumCards() == count);   // numCards did not unchanged
        }

        // choosen values
        std::streambuf *oldCerr = std::cerr.rdbuf(nullptr); // silence cerr
        Deck chosen;
        chosen.addCard(TestHelper::makeCard(-1, 0));              // one below   (rank -1)
        CHECK(chosen.peekTopCard() == TestHelper::makeCard(-1, 0));
        chosen.addCard(TestHelper::makeCard(14, 3));              // one above   (rank 14)
        CHECK(chosen.peekTopCard() == TestHelper::makeCard(14, 3));
        chosen.addCard(Card(Rank::Three, Suit::Diamonds));        // one random value
        CHECK(chosen.peekTopCard() == Card(Rank::Three, Suit::Diamonds));
        chosen.addCard(Card(Rank::Nine, Suit::Hearts));           // one random value
        CHECK(chosen.peekTopCard() == Card(Rank::Nine, Suit::Hearts));
        CHECK(chosen.getNumCards() == 4);                         // num cards = 4 (peeks removed nothing)
        std::cerr.rdbuf(oldCerr); // undo the silence to cerr
    }
}

// _____________________________________________________________________________
// clear
// _____________________________________________________________________________

TEST_CASE("clear") {
    SUBCASE("clear empties a deck of any size") {
        const std::vector<Card> types = TestHelper::allCardTypes();
        for (size_t n = 0; n <= types.size(); n++) { // creates a decks of 0 to 7 cards
            Deck d;
            for (size_t i = 0; i < n; i++) d.addCard(types[i]);
            d.clear();
            INFO(n << " cards");
            CHECK(d.isEmpty());          // isEmpty = true
            CHECK(d.getNumCards() == 0); // num cards = 0
        }

        // choosen values
        std::streambuf *oldCerr = std::cerr.rdbuf(nullptr); // silence cerr
        Deck chosen;
        chosen.addCard(TestHelper::makeCard(-1, 0));              // one below   (rank -1)
        chosen.addCard(TestHelper::makeCard(14, 3));              // one above   (rank 14)
        chosen.addCard(Card(Rank::Three, Suit::Diamonds));        // one random value
        chosen.addCard(Card(Rank::Nine, Suit::Hearts));           // one random value
        chosen.clear();
        CHECK(chosen.isEmpty());                                  // isEmpty = true
        chosen.clear();
        CHECK(chosen.getNumCards() == 0);                         // clear again: num cards = 0
        std::cerr.rdbuf(oldCerr); // undo the silence to cerr
    }
}

// _____________________________________________________________________________
// Copy constructor and operator=
// _____________________________________________________________________________

TEST_CASE("Copy constructor and operator=") {
    const std::vector<Card> types = TestHelper::allCardTypes();

    SUBCASE("copy constructor copies every card in order") {
        for (size_t n = 0; n <= types.size(); n++) { // creates a decks of 0 to 7 cards
            Deck a;
            for (size_t i = 0; i < n; i++) a.addCard(types[i]);
            Deck b(a);
            INFO(n << " cards");
            CHECK(b.getNumCards() == static_cast<int>(n)); // copy num cards = original num cards
            CHECK(drawAll(b) == drawAll(a));   // copy cards = original cards (same order)
        }

        // choosen values
        std::streambuf *oldCerr = std::cerr.rdbuf(nullptr); // silence cerr
        Deck chosen;
        chosen.addCard(TestHelper::makeCard(-1, 0));              // one below   (rank -1)
        chosen.addCard(TestHelper::makeCard(14, 3));              // one above   (rank 14)
        chosen.addCard(Card(Rank::Three, Suit::Diamonds));        // one random value
        chosen.addCard(Card(Rank::Nine, Suit::Hearts));           // one random value
        Deck copy(chosen);
        CHECK(drawAll(copy) == drawAll(chosen));                  // copy cards = original cards (same order)
        std::cerr.rdbuf(oldCerr); // undo the silence to cerr
    }

    SUBCASE("copy constructor is deep") {
        for (size_t n = 1; n <= types.size(); n++) { // creates a decks of 1 to 7 cards
            Deck a;
            for (size_t i = 0; i < n; i++) a.addCard(types[i]);
            const Card top = a.peekTopCard();
            Deck b(a);
            b.drawTopCard();                   // change the copy
            b.addCard(Card(Rank::Joker, Suit::Spades));
            b.addCard(Card(Rank::Joker, Suit::Spades));
            INFO(n << " cards");
            CHECK(a.getNumCards() == static_cast<int>(n)); // original num cards = unchanged
            CHECK(a.peekTopCard() == top);     // original top card = unchanged
        }

        // choosen values
        std::streambuf *oldCerr = std::cerr.rdbuf(nullptr); // silence cerr
        Deck chosen;
        chosen.addCard(TestHelper::makeCard(-1, 0));              // one below   (rank -1)
        chosen.addCard(TestHelper::makeCard(14, 3));              // one above   (rank 14)
        chosen.addCard(Card(Rank::Three, Suit::Diamonds));        // one random value
        chosen.addCard(Card(Rank::Nine, Suit::Hearts));           // one random value
        Deck copy(chosen);
        copy.clear();                                             // change the copy
        CHECK(chosen.getNumCards() == 4);                         // original num cards = unchanged
        CHECK(chosen.peekTopCard() == Card(Rank::Nine, Suit::Hearts)); // original top card = unchanged
        std::cerr.rdbuf(oldCerr); // undo the silence to cerr
    }

    SUBCASE("operator= replaces the cards already there") {
        for (size_t n = 0; n <= types.size(); n++)       // creates a decks of 0 to 7 cards
            for (size_t m = 0; m <= types.size(); m++) { // creates a decks of 0 to 7 cards
                Deck a, b;
                for (size_t i = 0; i < n; i++) a.addCard(types[i]);
                for (size_t i = 0; i < m; i++) b.addCard(types[i]);
                b = a;                              // copy a into b
                INFO("a has " << n << ", b had " << m);
                CHECK(b.getNumCards() == static_cast<int>(n)); // copy num cards = original num cards
                CHECK(drawAll(b) == drawAll(a));   // copy cards = original cards (same order)
            }

        // choosen values
        std::streambuf *oldCerr = std::cerr.rdbuf(nullptr); // silence cerr
        Deck chosen, b;
        chosen.addCard(TestHelper::makeCard(-1, 0));              // one below   (rank -1)
        chosen.addCard(TestHelper::makeCard(14, 3));              // one above   (rank 14)
        chosen.addCard(Card(Rank::Three, Suit::Diamonds));        // one random value
        chosen.addCard(Card(Rank::Nine, Suit::Hearts));           // one random value
        addAll(b, types);                                         // b had 7 cards
        b = chosen;                                               // copy chosen into b
        CHECK(b.getNumCards() == 4);                              // copy num cards = 4
        CHECK(drawAll(b) == drawAll(chosen));                     // copy cards = original cards (same order)
        std::cerr.rdbuf(oldCerr); // undo the silence to cerr
    }

    SUBCASE("operator= is deep") {
        for (size_t n = 1; n <= types.size(); n++) { // creates a decks of 1 to 7 cards
            Deck a, b;
            for (size_t i = 0; i < n; i++) a.addCard(types[i]);
            const Card top = a.peekTopCard();
            b = a;
            b.drawTopCard();                   // change the copy
            b.addCard(Card(Rank::Joker, Suit::Spades));
            b.addCard(Card(Rank::Joker, Suit::Spades));
            INFO(n << " cards");
            CHECK(a.getNumCards() == static_cast<int>(n)); // original num cards = unchanged
            CHECK(a.peekTopCard() == top);     // original top card = unchanged
        }

        // choosen values
        std::streambuf *oldCerr = std::cerr.rdbuf(nullptr); // silence cerr
        Deck chosen, b;
        chosen.addCard(TestHelper::makeCard(-1, 0));              // one below   (rank -1)
        chosen.addCard(TestHelper::makeCard(14, 3));              // one above   (rank 14)
        chosen.addCard(Card(Rank::Three, Suit::Diamonds));        // one random value
        chosen.addCard(Card(Rank::Nine, Suit::Hearts));           // one random value
        b = chosen;
        b.clear();                                                // change the copy
        CHECK(chosen.getNumCards() == 4);                         // original num cards = unchanged
        CHECK(chosen.peekTopCard() == Card(Rank::Nine, Suit::Hearts)); // original top card = unchanged
        std::cerr.rdbuf(oldCerr); // undo the silence to cerr
    }

    SUBCASE("self assignment changes nothing") {
        for (size_t n = 0; n <= types.size(); n++) { // decks of 0 to 7 cards
            Deck a, expected;
            for (size_t i = 0; i < n; i++) a.addCard(types[i]);
            for (size_t i = 0; i < n; i++) expected.addCard(types[i]);
            Deck &same = a;
            a = same;                          // a = a
            INFO(n << " cards");
            CHECK(a.getNumCards() == static_cast<int>(n)); // num cards = unchanged
            CHECK(drawAll(a) == drawAll(expected)); // cards = unchanged (same order)
        }

        // choosen values
        std::streambuf *oldCerr = std::cerr.rdbuf(nullptr); // silence cerr
        Deck chosen;
        chosen.addCard(TestHelper::makeCard(-1, 0));              // one below   (rank -1)
        chosen.addCard(TestHelper::makeCard(14, 3));              // one above   (rank 14)
        chosen.addCard(Card(Rank::Three, Suit::Diamonds));        // one random value
        chosen.addCard(Card(Rank::Nine, Suit::Hearts));           // one random value
        Deck &same = chosen;
        chosen = same;                                            // chosen = chosen
        CHECK(chosen.getNumCards() == 4);                         // num cards = unchanged
        CHECK(chosen.peekTopCard() == Card(Rank::Nine, Suit::Hearts)); // top card = unchanged
        std::cerr.rdbuf(oldCerr); // undo the silence to cerr
    }
}

// _____________________________________________________________________________
// genDeck
// _____________________________________________________________________________

TEST_CASE("genDeck") {
    SUBCASE("genDeck on every size plus the edges") {
        std::streambuf *oldCerr = std::cerr.rdbuf(nullptr); // silence cerr: invalid sizes print errors
        for (const Card &type : TestHelper::allCardTypes()) { // go through allCardTypes
            if (type.isJoker()) continue;                      // skip jokers
            const int ranks = type.getRank();                  // deck goes up to this rank
            const int suits = type.getSuit() + 1;              // deck goes up to this suit
            const int jokers = 2;
            Deck d;
            d.addCard(Card(Rank::Two, Suit::Clubs));           // cards already in the deck
            INFO("genDeck(" << ranks << ", " << suits << ", " << jokers << ")");

            CHECK(d.genDeck(ranks, suits, jokers));            // genDeck = true only for valid sizes
            CHECK(d.getNumCards() == ranks * suits + jokers);  // num cards = ranks x suits + jokers

            const std::vector<Card> cards = drawAll(d);
            for (int r = 1; r <= ranks; r++)
                for (int s = 0; s < suits; s++)
                    CHECK(std::count(cards.begin(), cards.end(), TestHelper::makeCard(r, s)) == 1); // each rank/suit = once
            CHECK(std::count(cards.begin(), cards.end(), Card(Rank::Joker, Suit::Clubs)) == jokers); // jokers = numJokers
        }

        // choosen values
        Deck below, above, random1, random2;
        CHECK_FALSE(below.genDeck(0, 4, 2));                  // one below   (rankSize 0)
        CHECK(below.isEmpty());                               // invalid: deck = empty
        CHECK_FALSE(above.genDeck(14, 4, 2));                 // one above   (rankSize 14)
        CHECK(above.isEmpty());                               // invalid: deck = empty
        CHECK(random1.genDeck(10, 4, 2));                     // one random value (minimum game)
        CHECK(random1.getNumCards() == 42);                   // num cards = 10 x 4 + 2
        CHECK(random2.genDeck(13, 4, 2));                     // one random value (power cards)
        CHECK(random2.getNumCards() == 54);                   // num cards = 13 x 4 + 2
        std::cerr.rdbuf(oldCerr); // undo the silence to cerr
    }

    SUBCASE("genDeck is random") {
        Deck first;
        first.genDeck(13, 4, 2);
        const std::vector<Card> firstOrder = drawAll(first);
        bool different = false;
        for (int i = 0; i < 10 && !different; i++) { // try up to 10 new decks
            Deck d;
            d.genDeck(13, 4, 2);
            if (drawAll(d) != firstOrder) different = true;
        }
        CHECK(different); // a new deck = different order
    }
}

// _____________________________________________________________________________
// shuffle
// _____________________________________________________________________________

TEST_CASE("shuffle") {
    SUBCASE("shuffle keeps the same cards") {
        const std::vector<Card> types = TestHelper::allCardTypes();
        for (size_t n = 0; n <= types.size(); n++) { // decks of 0 to 7 cards
            Deck d;
            for (size_t i = 0; i < n; i++) d.addCard(types[i]);
            d.shuffle();
            INFO(n << " cards");
            CHECK(d.getNumCards() == static_cast<int>(n));              // num cards = unchanged
            const std::vector<Card> cards = drawAll(d);
            for (size_t i = 0; i < n; i++)
                CHECK(std::count(cards.begin(), cards.end(), types[i]) == 1); // cards = same cards (any order)
        }

        // choosen values
        std::streambuf *oldCerr = std::cerr.rdbuf(nullptr); // silence cerr
        const Card below = TestHelper::makeCard(-1, 0);           // one below   (rank -1)
        const Card above = TestHelper::makeCard(14, 3);           // one above   (rank 14)
        const Card random1(Rank::Three, Suit::Diamonds);          // one random value
        const Card random2(Rank::Nine, Suit::Hearts);             // one random value
        Deck chosen;
        addAll(chosen, {below, above, random1, random2});
        chosen.shuffle();
        const std::vector<Card> cards = drawAll(chosen);
        CHECK(cards.size() == 4);                                 // num cards = unchanged
        CHECK(std::count(cards.begin(), cards.end(), below) == 1);   // one below still there
        CHECK(std::count(cards.begin(), cards.end(), above) == 1);   // one above still there
        CHECK(std::count(cards.begin(), cards.end(), random1) == 1); // random value still there
        CHECK(std::count(cards.begin(), cards.end(), random2) == 1); // random value still there
        std::cerr.rdbuf(oldCerr); // undo the silence to cerr
    }

    SUBCASE("shuffle changes the order") {
        Deck original;
        addAll(original, TestHelper::allCardTypes());
        const std::vector<Card> before = drawAll(original);
        bool different = false;
        for (int i = 0; i < 10 && !different; i++) { // try up to 10 shuffles
            Deck d;
            addAll(d, TestHelper::allCardTypes());
            d.shuffle();
            if (drawAll(d) != before) different = true;
        }
        CHECK(different); // shuffled = different order
    }
}

// _____________________________________________________________________________
// printDeck
// _____________________________________________________________________________

TEST_CASE("printDeck") {
    SUBCASE("printDeck numbers every card from the top") {
        const std::vector<Card> types = TestHelper::allCardTypes();
        for (size_t n = 0; n <= types.size(); n++) { // decks of 0 to 7 cards
            Deck d;
            for (size_t i = 0; i < n; i++) d.addCard(types[i]);

            std::ostringstream expected;                     // build what it should print
            for (size_t i = 0; i < n; i++)
                expected << i + 1 << ". " << types[n - 1 - i] << "\n"; // top card first

            std::ostringstream out;
            d.printDeck(out);
            INFO(n << " cards");
            CHECK(out.str() == expected.str());              // printed = numbered cards, top first
        }

        // choosen values
        std::streambuf *oldCerr = std::cerr.rdbuf(nullptr); // silence cerr
        Deck chosen;
        chosen.addCard(TestHelper::makeCard(-1, 0));              // one below   (rank -1)
        chosen.addCard(TestHelper::makeCard(14, 3));              // one above   (rank 14)
        chosen.addCard(Card(Rank::Three, Suit::Diamonds));        // one random value
        chosen.addCard(Card(Rank::Nine, Suit::Hearts));           // one random value
        std::ostringstream out;
        chosen.printDeck(out);
        CHECK(out.str() == "1. 9 of Hearts\n2. 3 of Diamonds\n3. unknown of Spades\n4. unknown of Clubs\n"); // printed = numbered cards, top first
        std::cerr.rdbuf(oldCerr); // undo the silence to cerr
    }
}
