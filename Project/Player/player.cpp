// created by ayden on 11/23/2026

#include "player.hpp"
#include <iostream>
#include <sstream>
#include <cstdlib>
using namespace std;

// public

// constructors

//Default constructor
Player::Player()
 : totalScore(0), isOut(false), firstTurnKnocks(0), worstRound(0) {

}

//Constructor with the player's name
Player::Player(const string& name)
 : name(name), totalScore(0), isOut(false), firstTurnKnocks(0), worstRound(0) {
    
}

//Getters / setters

string Player::getName() const { // name getter
    return name;
}

const PlayHand& Player::getHand() const {
    return hand;
}

PlayHand& Player::getHand() { // hand getter (returns address of hand)
    return hand;
}

void Player::setName(const string& newName) { // name setter
    name = newName;
}

int Player::getTotalScore() const { // totalScore getter
    return totalScore;
}

bool Player::getIsOut() const { // isOut getter
    return isOut;
}

bool Player::isBot() const {
    return false;
}

// input functions with cin

//Asks the player to draw from the draw pile or the discard pile
// 1 = discard pile, 2 = draw pile (same as the doc)
DeckChoice Player::whichDeck(const Card &topDiscard) {
    cout << "Top of the discard pile: " << topDiscard << "\n"
         << "Press 1 to draw from the discard pile, press 2 to draw from the draw pile.\n";
    int deckChoice = Player::readInt(1, 2);
    if (deckChoice == 1) {
        return DeckChoice::DiscardPile;
    }
    else {
        return DeckChoice::DrawPile;
    }
}

//Asks which position (1-4) to swap the drawn card into, or 0 to discard it.
//mustReplace = true (card from the discard pile): 0 is not allowed.
int Player::swapCardPos(const Card &drawn, bool mustReplace) {
    cout << "You are holding: " << drawn << "\n";
    if (!mustReplace) {
        cout << "Enter 1-4 to replace that card in your hand, or 0 to discard it.\n";
        return readInt(0, 4);
    }
    else {
        cout << "This card came from the discard pile, so it must replace one of your cards.\n"
             << "Enter 1-4 to replace that card in your hand.\n";
        return readInt(1, 4);
    }
}

//Draw 2: asks which held card to place next, temp 1 or temp 2
int Player::swapCardWith() {
    cout << "place first held card (1) or second held card (2)?\n";
    return Player::readInt(1, 2);
}

//Asks for one of the player's positions 1-4 (Peek, Swap, reordering)
int Player::choosePosition(const std::string &prompt) {
    cout << prompt << "\n";
    return Player::readInt(1, 4);
}

//Swap: asks which other player to swap with; returns their index
// ayden: assumes player array indexed from 0 to numPlayers
// menu shows 1 to numPlayers, so 1 is subtracted to get the index
int Player::chooseOpponent(Player **players, int numPlayers, int self) {
    cout << "Which opponent would you like to swap with?\n";
    for (int p = 0; p < numPlayers; p++) {
        if (p != self && !players[p]->getIsOut()) {
            cout << "(" << p + 1 << ") " << players[p]->getName() << endl;
        }
    }

    while (true) {
        int index = Player::readInt(1, numPlayers) - 1; // menu number to array index
        if (index == self) {
            cout << "error: you may not swap cards with yourself.\n";
        }
        else if (players[index]->getIsOut()) {
            cout << "error: that player is out of the game.\n";
        }
        else {
            return index;
        }
    }
}

//Yes/no questions: shuffle request, reorder at the peek, use Swap
bool Player::askYesNo(const std::string &question) {
    cout << question << " (1) for yes, (2) for no\n";
    int yorn = readInt(1, 2);
    if (yorn == 1) {
        return true;
    }
    else {
        return false;
    }
}

//Asks if the player knocks (ends the round) at the end of their turn
// 1 = end turn, 2 = knock (same as the doc)
bool Player::knock() {
    cout << "Press 1 to end your turn or press 2 to knock (calling for the end of the round).\n";
    return readInt(1, 2) == 2;
}

// scoring

//Adds the end of round score to the total score and keeps the worst round
void Player::addScore(int roundScore) {
    totalScore = totalScore + roundScore;
    if (roundScore > worstRound) {
        worstRound = roundScore;
    }
    return;
}

//Knock tracking (rules): call once per round. Returns the penalty to add.
int Player::recordFirstTurnKnock(bool knockedOnFirstTurn) {
    if (knockedOnFirstTurn) {
        firstTurnKnocks++;
        if (firstTurnKnocks > 1) {
            return firstTurnKnocks;
        }
        else {
            return 0;
        }
    }
    else {
        firstTurnKnocks = 0;
        return 0;
    }
}

//Sets isOut when totalScore reaches scoreLimit
void Player::updateIsOut(int scoreLimit) {
    if (totalScore >= scoreLimit) {
        isOut = true;
    }
    else {
        isOut = false;
    }
    return;
}

//End screen stats
int Player::getWorstRound() const {
    return worstRound;
}

// input helper

//Reads an int from cin between min and max, asking again on invalid input
// reads a whole line so letters, empty input and "2 abc" are rejected
int Player::readInt(int min, int max) {
    string line;
    while (true) { // repeat until return
        cout << "> ";
        if (!getline(cin, line)) {
            cout << "\nInput closed. Exiting the game.\n";
            exit(0);
        }

        stringstream ss(line);
        int input;
        char extra;
        if (!(ss >> input) || (ss >> extra)) {
            cout << "error: input must be a whole number between " << min << " and " << max
                 << ". please try again.\n";
        }
        else if (input < min || input > max) {
            cout << "error: input must be a whole number between " << min << " and " << max
                 << ". please try again.\n";
        }
        else {
            return input;
        }
    }
}
