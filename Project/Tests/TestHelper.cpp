//
// TestHelper: helpers shared by the test files.
//
#include "TestHelper.hpp"

std::ostream &operator<<(std::ostream &outs, const GameState &state) {
    outs << "hand: [";
    for (int i = 0; i < PlayHand::HAND_SIZE; i++) { //loops from 0 to hand_size and does:
        if (i > 0) outs << ", ";
        outs << state.hand[i];                                                          // prints hand[i]
    }
    return outs << "]  drawn: " << state.drawn;                                         //prints what was drawn
}

Card TestHelper::makeCard(int rank, int suit) { //makes cards without a check
    return Card(static_cast<Rank>(rank), static_cast<Suit>(suit)); //(void)isValid, builds cards and prints errors
}

bool TestHelper::isInRange(int rank, int suit) {
    return rank >= MIN_RANK && rank <= MAX_RANK && suit >= MIN_SUIT && suit <= MAX_SUIT;
}

std::vector<Card> TestHelper::allCardTypes() { //used for all games states so its possible to test "allGameStates"
    return {                                //              smaller than allCards by more than 7x (before n^5)
        Card(Rank::Joker, Suit::Clubs), // 0 points
        Card(Rank::Ace, Suit::Clubs),   // lowest normal card (1)
        Card(Rank::Five, Suit::Hearts), // middle (7)
        Card(Rank::Ten, Suit::Spades),  // highest normal card (13)
        Card(Rank::Jack, Suit::Clubs),  // Peek
        Card(Rank::Queen, Suit::Clubs), // Swap
        Card(Rank::King, Suit::Clubs),  // Draw 2
    };
}

void TestHelper::loadHand(PlayHand &hand, const GameState &state) {
    for (int pos = 1; pos <= PlayHand::HAND_SIZE; pos++)
        hand.setCard(pos, state.hand[pos - 1]);
}

long long TestHelper::countGameStates(const std::vector<Card> &cards) {  //needs to handle a really big number (long, long)
                                                              //                             n   | states (n^5)
    const long long n = static_cast<long long>(cards.size()); //no overflows: allCardTypes : 7   | 16,807
                                                              //             allValidCards : 53  | 418,195,493
                                                              //     allCardValuesPlusSome : 96  | 8,153,726,976
    return n * n * n * n * n;
}

void TestHelper::allGameStates(const std::vector<Card> &cards,
                                  const std::function<void(const GameState &)> &test) { //| std::func easier than using func pointer      |
    GameState state; // object of the 5 things changing                                   | very close to as void test(const GameState &) |
    for (const Card &c1: cards) { //range loop through all of the card vector             | with definition passed in                     |
        state.hand[0] = c1;
        for (const Card &c2: cards) { //same range
            state.hand[1] = c2;
            for (const Card &c3: cards) { //same range
                state.hand[2] = c3;
                for (const Card &c4: cards) { //same range
                    state.hand[3] = c4;
                    for (const Card &drawn: cards) { //same range
                        state.drawn = drawn;
                            test(state);       //test func passed into from caller
                    }
                }
            }
        }
    }
}
