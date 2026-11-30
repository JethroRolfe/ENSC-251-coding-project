//
// TestHelper: helpers shared by the test files.
//
//   allValidCards()          every real card (Joker + Ace..King x 4 suits)
//   allCardValuesPlusSome()  every valid card plus one step past each edge
//                            (rank -1 and 14, suit -1 and 4) for isValid tests
//   representativeCards()    one card of each kind the game treats differently
//   forEachGameState(...)    5 nested loops: 4 hand cards + 1 drawn card
//
#ifndef PROJECT_TESTHELPER_HPP
#define PROJECT_TESTHELPER_HPP

#include <functional>
#include <iostream>
#include <vector>
#include "../Deck/Card/card.hpp"
#include "../Player/PlayHand.hpp"

//One game state: the 4 cards in a hand (positions 1-4) + the card just drawn
struct GameState {
    Card hand[PlayHand::HAND_SIZE];
    Card drawn;
};

//Prints a game state
//  hand: [Ace of Clubs, Joker, 10 of Spades, King of Clubs]  drawn: 5 of Hearts
std::ostream &operator<<(std::ostream &outs, const GameState &state);

class TestHelper {
public:
    //Ranges (from the Rank and Suit enums in card.hpp)
    static const int MIN_RANK = static_cast<int>(Rank::Joker);  // 0
    static const int MAX_RANK = static_cast<int>(Rank::King);   // 13
    static const int MIN_SUIT = static_cast<int>(Suit::Clubs);  // 0
    static const int MAX_SUIT = static_cast<int>(Suit::Spades); // 3

    //Builds a card from ints (no checks, so it can make invalid cards on purpose)
    static Card makeCard(int rank, int suit);

    //True if rank and suit are inside the enum ranges
    static bool isInRange(int rank, int suit);

    //One card of each type of card in the game (7 cards: 1 of each suit(4),one for each power card(3) ).
    static std::vector<Card> allCardTypes(); //used for all game states

    //Puts the game state's 4 cards into positions 1-4 of a PlayHand
    static void loadHand(PlayHand &hand, const GameState &state);

    //Number of states forEachGameState will visit
    static long long countGameStates(const std::vector<Card> &cards);

    //5 nested loops over cards: hand positions 1-4, then the drawn card. (all possible game states)
    static void allGameStates(const std::vector<Card> &cards,
                                 const std::function<void(const GameState &)> &test);
};

#endif //PROJECT_TESTHELPER_HPP
