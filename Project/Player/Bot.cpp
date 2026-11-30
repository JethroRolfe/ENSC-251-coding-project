//
// created by finn on 11/29/2026
//
// bot: a computer player (planned extension)
// every choice only uses the cards the bot has seen (PlayHand::isKnown)
// a card is "low" if its value (rank + suit) is lowCard or less
// a card the bot hasnt seen is guessed to be worth guessUnknown (around an average card)
//

#include "Bot.hpp"
#include <cstdlib>
using namespace std; // use shortcuts no std::

// numbers that control how the bot plays
static const int lowCard = 5;      // a card worth 5 or less is worth keeping
static const int guessUnknown = 6; // what we guess a card we haven't seen is worth
static const int knockLimit = 15;  // knock when the guessed hand total is this or less

// constructor with the bots name
Bot::Bot(const std::string &name) : Player(name) {
}

bool Bot::isBot() const {
    return true;
}

// takes from the discard pile only if the top card is low and not a power card
// since a power card from the discard pile has no power and is bad for score
DeckChoice Bot::whichDeck(const Card &topDiscard) {
    if (!topDiscard.isFaceCard() && topDiscard.rankValue() <= lowCard) {
        cout << getName() << " takes " << topDiscard << " from the discard pile.\n";
        return DeckChoice::DiscardPile;
    }
    cout << getName() << " draws from the draw pile.\n";
    return DeckChoice::DrawPile;
}

// returns the position (1-4) to put the drawn card in, or 0 to discard it
// if mustReplace is true (card came from the discard pile) 0 isnt allowed
int Bot::swapCardPos(const Card &drawn, bool mustReplace) {
    int pos = worstKnownPos();
    bool swapIt;

    if (getHand().isKnown(pos)) {
        // only swap if the drawn card is lower than the worst card we know
        swapIt = drawn.rankValue() < getHand().peekCard(pos)->rankValue();
    } else {
        // card we havent seen so only swap if the drawn card is low
        swapIt = !drawn.isFaceCard() && drawn.rankValue() <= lowCard;
    }

    if (swapIt || mustReplace) {
        cout << getName() << " swaps a card into position " << pos << ".\n";
        return pos;
    }
    cout << getName() << " discards " << drawn << ".\n";
    return 0;
}

// draw 2: puts the lower of the two held cards down first
int Bot::swapCardWith() {
    const Card *temp1 = getHand().peekTemp(1);
    const Card *temp2 = getHand().peekTemp(2);
    if (temp1 == nullptr) return 2;
    if (temp2 == nullptr) return 1;
    return (temp2->rankValue() < temp1->rankValue()) ? 2 : 1;
}

// picks a position (1-4) depending on what gamerules is asking
int Bot::choosePosition(const std::string &prompt) {
    // peek: look at a card we havent seen yet
    if (prompt.find("peek") != string::npos) {
        for (int pos = 1; pos <= PlayHand::HAND_SIZE; pos++) {
            if (!getHand().isKnown(pos)) return pos;
        }
        return 1;
    }
    // swap with our own card: give away our worst card
    if (prompt.find("your cards") != string::npos) {
        return worstKnownPos();
    }
    // swap with the other players card: we cant see their cards so just pick a random one
    return rand() % PlayHand::HAND_SIZE + 1;
}

// swap: picks the first other player thats not out and returns their index
int Bot::chooseOpponent(Player **players, int numPlayers, int self) {
    for (int i = 0; i < numPlayers; i++) {
        if (i != self && !players[i]->getIsOut()) return i;
    }
    return (self + 1) % numPlayers;
}

// yes/no questions: only says yes to using the swap if it has a high card it knows about to get rid of
// says no to the shuffle request and to reordering
bool Bot::askYesNo(const std::string &question) {
    if (question.find("Swap") != string::npos) {
        int pos = worstKnownPos();
        return getHand().isKnown(pos) && getHand().peekCard(pos)->rankValue() > lowCard;
    }
    return false;
}

// knocks when the guessed hand total is low
// guess = cards we know + guessUnknown for each card we havent seen
bool Bot::knock() {
    int unknownCount = 0;
    for (int pos = 1; pos <= PlayHand::HAND_SIZE; pos++) {
        if (!getHand().isKnown(pos)) unknownCount++;
    }
    int guess = knownScore() + unknownCount * guessUnknown;
    if (guess <= knockLimit) {
        cout << getName() << " knocks!\n";
        return true;
    }
    return false;
}

// returns the known card with the highest value, or a card we havent seen if there is one (1-4)
// a known card worth more than guessUnknown gets replaced before an unknown one
int Bot::worstKnownPos() const {
    int worstPos = 0;
    int unknownPos = 0;
    for (int pos = 1; pos <= PlayHand::HAND_SIZE; pos++) {
        if (getHand().isKnown(pos)) {
            if (worstPos == 0 ||
                getHand().peekCard(pos)->rankValue() > getHand().peekCard(worstPos)->rankValue()) {
                worstPos = pos;
            }
        } else if (unknownPos == 0) {
            unknownPos = pos;
        }
    }
    if (worstPos == 0) return unknownPos; // havent seen any cards yet
    if (unknownPos == 0) return worstPos; // seen all of them
    // both: replace the known card if its worse than what we guess an unknown card is
    return (getHand().peekCard(worstPos)->rankValue() > guessUnknown) ? worstPos : unknownPos;
}

// adds up the cards we know, used to decide when to knock
int Bot::knownScore() const {
    int total = 0;
    for (int pos = 1; pos <= PlayHand::HAND_SIZE; pos++) {
        if (getHand().isKnown(pos)) total += getHand().peekCard(pos)->rankValue();
    }
    return total;
}
