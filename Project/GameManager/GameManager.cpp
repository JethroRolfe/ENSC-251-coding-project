//
// Created by Dimitris on 11/28/2026.
//
#include "GameManager.hpp"
#include "../Player/Bot.hpp"

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cstdlib>

using namespace std;

//Constructor
//powerCardsOn = false for the minimum game
GameManager::GameManager(bool powerCardsOn)
    : players(nullptr), numPlayers(0), deckManager(powerCardsOn), rules(powerCardsOn),
      currentPlayer(0), firstPlayer(0), iAmTheOneWhoKnocks(-1), round(0), turnsThisRound(0),
      scoreLimit(DEFAULT_SCORE_LIMIT), roundLimit(DEFAULT_ROUND_LIMIT), easyMode(false),
      knockedOnFirstTurn(false) {
}

//Destructor: deletes every player, then the players array
GameManager::~GameManager() {
    for (int i = 0; i < numPlayers; i++) {
        delete players[i];
    }
    delete[] players;
}

//-----------------------------------------------------------------------------
//Getter and setter

//Score limit can be changed (rules: play to 100, 200, or any other number)
void GameManager::setScoreLimit(int limit) {
    if (limit < 1) {
        cerr << "Invalid score limit: " << limit << "\n";
        return;
    }
    scoreLimit = limit;
}

int GameManager::getScoreLimit() const { return scoreLimit; }

//Number of rounds before the game ends (0 = no limit, play to the score limit)
void GameManager::setRoundLimit(int limit) {
    if (limit < 0) {
        cerr << "Invalid round limit: " << limit << "\n";
        return;
    }
    roundLimit = limit;
}

int GameManager::getRoundLimit() const { return roundLimit; }

//-----------------------------------------------------------------------------

//Sets up the game: number of players, names, if they are a bot or not,
//how the game ends, easy mode
void GameManager::setup() {
    //deletes old players if setup() is called again
    for (int i = 0; i < numPlayers; i++) delete players[i];
    delete[] players;

    cout << "\nHow many players? (" << MIN_PLAYERS << "-" << MAX_PLAYERS << ")\n";
    numPlayers = Player::readInt(MIN_PLAYERS, MAX_PLAYERS);
    players = new Player *[numPlayers];

    for (int i = 0; i < numPlayers; i++) {
        cout << "\nIs player " << i + 1 << " a person (1) or a bot (2)?\n";
        bool isBot = (Player::readInt(1, 2) == 2);

        if (isBot) {
            players[i] = new Bot("Bot " + to_string(i + 1));
            continue;
        }

        cout << "Enter a name for player " << i + 1 << ": ";
        string name;
        if (!getline(cin, name)) {
            cout << "\nInput closed. Exiting the game.\n";
            exit(0);
        }
        if (name.find_first_not_of(" \t") == string::npos) {
            name = "Player " + to_string(i + 1); //empty name gets a default name
        }
        players[i] = new Player(name);
    }

    cout << "\nHow should the game end?\n"
         << "1) After " << DEFAULT_ROUND_LIMIT << " rounds, lowest total score wins (minimum game)\n"
         << "2) Players reaching " << DEFAULT_SCORE_LIMIT << " points are out, last player in wins\n";
    if (Player::readInt(1, 2) == 1) {
        setRoundLimit(DEFAULT_ROUND_LIMIT);
    } else {
        setRoundLimit(0);
    }

    cout << "\nTurn on Easy Mode? (cards you have seen stay shown in your hand)\n"
         << "1) No (minimum game)\n2) Yes\n";
    easyMode = (Player::readInt(1, 2) == 2);

    firstPlayer = 0; //Player 1 goes first in round 1
    round = 0;
}

//Main loop: runs rounds until the game ends, then displays the winner
void GameManager::play() {
    if (numPlayers < MIN_PLAYERS) {
        cerr << "Call setup() before play().\n";
        return;
    }

    cout << "\n";
    rules.explainRules(cout);
    cout << "\nCards: Joker = 0, Ace = 1, 2-10 = face value, plus the suit "
         << "(Clubs 0, Diamonds 1, Hearts 2, Spades 3).\n"
         << "Your cards are positions 1 to 4. The lowest total score wins.\n";

    while (!isGameOver()) {
        playRound();
    }
    displayWinner();
}

//-----------------------------------------------------------------------------

//Plays one full round: startRound(), turns until the knock comes back around, endRound()
void GameManager::playRound() {
    startRound();

    while (true) {
        playTurn();
        turnsThisRound++;
        nextPlayer();

        //round ends when it comes back to the player who knocked
        if (iAmTheOneWhoKnocks != -1 && currentPlayer == iAmTheOneWhoKnocks) break;
    }
    endRound();
}

//Calls startNewRound() and deal(), offers the shuffle request, then publicly
//shows everyone's peek at their outer cards (positions 1 and 4)
void GameManager::startRound() {
    round++;
    iAmTheOneWhoKnocks = -1;
    turnsThisRound = 0;
    knockedOnFirstTurn = false;

    collectCards();
    deckManager.startNewRound(); //new shuffled draw pile + first discard

    //first player has to still be in the game
    while (players[firstPlayer]->getIsOut()) {
        firstPlayer = (firstPlayer + 1) % numPlayers;
    }
    currentPlayer = firstPlayer;

    cout << "\n################ ROUND " << round;
    if (roundLimit > 0) cout << " of " << roundLimit;
    cout << " ################\n"
         << players[firstPlayer]->getName() << " goes first this round.\n";

    offerShuffle();

    //deal 4 cards to every player still in the game
    for (int i = 0; i < numPlayers; i++) {
        if (!players[i]->getIsOut()) deckManager.deal(players[i]->getHand());
    }

    peekOuterCards();
}

//Rules: the first player can request one shuffle per round before any card is drawn
void GameManager::offerShuffle() {
    Player &first = *players[firstPlayer];
    if (first.askYesNo(first.getName() + ", do you want the deck reshuffled before the cards are dealt?")) {
        deckManager.startNewRound(); //rebuilds and reshuffles the deck
        cout << "The deck has been reshuffled.\n";
    }
}

//Each player peeks at their outer cards (shown to everyone) and may reorder once
void GameManager::peekOuterCards() {
    cout << "\nEveryone now peeks at their two outer cards (positions 1 and 4).\n"
         << "Peeks are shown to all players, so try to remember everyone's cards!\n";

    for (int count = 0; count < numPlayers; count++) {
        int i = (firstPlayer + count) % numPlayers; //in turn order
        Player &p = *players[i];
        if (p.getIsOut()) continue;

        PlayHand &hand = p.getHand();
        if (!p.isBot()) waitForEnter("\n" + p.getName() + ", press Enter to peek at your outer cards.");
        cout << p.getName() << "'s card 1: " << *hand.peekCard(1)
             << "    card 4: " << *hand.peekCard(PlayHand::HAND_SIZE) << "\n";
        hand.setKnown(1, true);
        hand.setKnown(PlayHand::HAND_SIZE, true);

        //Rules: swapping the order of your cards is only allowed once, during the initial peek
        if (p.askYesNo("Do you want to swap the positions of two of your cards? (only allowed now)")) {
            int a = p.choosePosition("First position to swap (1-4):");
            int b = p.choosePosition("Second position to swap (1-4):");
            hand.swapPositions(a, b);
            cout << "Positions " << a << " and " << b << " were swapped.\n";
        }
        cout << p.getName() << "'s hand: ";
        hand.printHidden(cout, easyMode);
    }
}

//Runs one turn for currentPlayer (discard pile or draw pile through GameRules),
//then asks if they knock
void GameManager::playTurn() {
    Player &p = *players[currentPlayer];

    cout << "\n========== " << p.getName() << "'s turn (round " << round << ") ==========\n";
    if (iAmTheOneWhoKnocks != -1) {
        cout << players[iAmTheOneWhoKnocks]->getName()
             << " has knocked. This is your last turn this round.\n";
    }
    cout << "Your hand:  ";
    p.getHand().printHidden(cout, easyMode);

    //draw from the discard pile (must be swapped in) or the draw pile
    DeckChoice from = DeckChoice::DrawPile;
    if (deckManager.discardIsEmpty()) {
        cout << "The discard pile is empty, so you draw from the draw pile.\n";
    } else {
        from = p.whichDeck(deckManager.peekAtDiscard());
    }

    if (from == DeckChoice::DiscardPile) {
        rules.drawFromDiscard(p, deckManager);
    } else {
        rules.drawFromDraw(players, numPlayers, currentPlayer, deckManager);
    }

    cout << "Your hand:  ";
    p.getHand().printHidden(cout, easyMode);
    cout << "Top of the discard pile: " << deckManager.peekAtDiscard() << "\n";

    //Rules: only one player can knock, and only at the end of their turn
    if (iAmTheOneWhoKnocks == -1) {
        if (p.knock()) {
            iAmTheOneWhoKnocks = currentPlayer;
            //still their first turn if fewer turns than players have been played
            knockedOnFirstTurn = (turnsThisRound < activePlayers());
            cout << "\n*** " << p.getName() << " knocks: \"Rat-a-Tat Cat!\" ***\n"
                 << "Every other player gets one more turn.\n";
        }
    } else {
        if (!p.isBot()) waitForEnter("Press Enter to end your turn.");
    }
}

//Moves currentPlayer to the next player who is not out
void GameManager::nextPlayer() {
    for (int count = 0; count < numPlayers; count++) {
        currentPlayer = (currentPlayer + 1) % numPlayers;
        if (!players[currentPlayer]->getIsOut()) return;
    }
}

//Called when the turn comes back to iAmTheOneWhoKnocks: reveals all hands,
//replaces power cards, adds scores and first-turn knock penalties, updates
//who is out, and moves firstPlayer on by one
void GameManager::endRound() {
    cout << "\n################ END OF ROUND " << round << " ################\n";

    int bestScore = -1;
    for (int i = 0; i < numPlayers; i++) {
        Player &p = *players[i];
        if (p.getIsOut()) continue;

        cout << "\n" << p.getName() << "'s cards: ";
        p.getHand().printRevealed(cout);

        //power cards are replaced before scoring (GameRules::scoreHand)
        int roundScore = rules.scoreHand(p, deckManager);
        if (rules.powerCardsOn()) {
            cout << "After replacing power cards: ";
            p.getHand().printRevealed(cout);
        }

        //Knock tracking (rules): called once per round for every player
        int penalty = p.recordFirstTurnKnock(i == iAmTheOneWhoKnocks && knockedOnFirstTurn);
        p.addScore(roundScore + penalty);

        cout << "Round score: " << roundScore;
        if (penalty > 0) cout << " + " << penalty << " first-turn knock penalty";
        cout << "    Total: " << p.getTotalScore() << "\n";

        if (bestScore == -1 || roundScore < bestScore) bestScore = roundScore;
    }

    //lowest hand this round
    cout << "\nLowest hand this round:";
    for (int i = 0; i < numPlayers; i++) {
        if (!players[i]->getIsOut() && players[i]->getHand().handScore() == bestScore) {
            cout << " " << players[i]->getName();
        }
    }
    cout << " (" << bestScore << ")\n";

    //players that reach the score limit are out
    for (int i = 0; i < numPlayers; i++) {
        if (players[i]->getIsOut()) continue;
        players[i]->updateIsOut(scoreLimit);
        if (players[i]->getIsOut()) {
            cout << players[i]->getName() << " reached " << scoreLimit << " points and is out!\n";
        }
    }

    printScores();

    //first player moves on by one next round
    firstPlayer = (firstPlayer + 1) % numPlayers;

    if (!isGameOver()) waitForEnter("\nPress Enter to start the next round.");
}

//Collects every card from the hands (the piles are rebuilt by startNewRound)
void GameManager::collectCards() {
    for (int i = 0; i < numPlayers; i++) {
        players[i]->getHand().clear();
    }
}

//-----------------------------------------------------------------------------

//True when only one player is not out (or none, if both went out together),
//or when the round limit has been reached
bool GameManager::isGameOver() const {
    if (activePlayers() <= 1) return true;
    if (roundLimit > 0 && round >= roundLimit) return true;
    return false;
}

//Prints who won and some stats: placements, scores, worst round
void GameManager::displayWinner() const {
    //players still in the game first, then lowest total score
    vector<int> order;
    for (int i = 0; i < numPlayers; i++) order.push_back(i);
    sort(order.begin(), order.end(), [this](int a, int b) {
        if (players[a]->getIsOut() != players[b]->getIsOut()) return !players[a]->getIsOut();
        return players[a]->getTotalScore() < players[b]->getTotalScore();
    });

    cout << "\n################ GAME OVER ################\n"
         << "Place  Name                 Total  Worst round\n";
    int place = 0;
    for (int k = 0; k < numPlayers; k++) {
        const Player &p = *players[order[k]];
        //same total = same place
        if (k == 0 || p.getTotalScore() != players[order[k - 1]]->getTotalScore()
            || p.getIsOut() != players[order[k - 1]]->getIsOut()) {
            place = k + 1;
        }
        string name = p.getName();
        if (name.size() < 20) name += string(20 - name.size(), ' ');
        cout << "  " << place << "    " << name << " " << p.getTotalScore()
             << "\t" << p.getWorstRound() << (p.getIsOut() ? "   (out)" : "") << "\n";
    }

    //everyone tied with first place wins
    const Player &best = *players[order[0]];
    vector<string> winners;
    for (int k = 0; k < numPlayers; k++) {
        const Player &p = *players[order[k]];
        if (p.getIsOut() == best.getIsOut() && p.getTotalScore() == best.getTotalScore()) {
            winners.push_back(p.getName());
        }
    }

    if (winners.size() == 1) {
        cout << "\n" << winners[0] << " has won the game!\n";
    } else {
        cout << "\nIt's a tie between";
        for (size_t w = 0; w < winners.size(); w++) {
            cout << (w == 0 ? " " : (w + 1 == winners.size() ? " and " : ", ")) << winners[w];
        }
        cout << "!\n";
    }
}

//-----------------------------------------------------------------------------

//Number of players who are not out
int GameManager::activePlayers() const {
    int count = 0;
    for (int i = 0; i < numPlayers; i++) {
        if (!players[i]->getIsOut()) count++;
    }
    return count;
}

//Prints every player's total score
void GameManager::printScores() const {
    cout << "\nScores after round " << round << ":\n";
    for (int i = 0; i < numPlayers; i++) {
        cout << "  " << players[i]->getName() << ": " << players[i]->getTotalScore()
             << (players[i]->getIsOut() ? " (out)" : "") << "\n";
    }
}

//Waits for the player to press Enter (gives control to the next player)
void GameManager::waitForEnter(const string &message) {
    cout << message << "\n";
    string line;
    if (!getline(cin, line)) {
        cout << "\nInput closed. Exiting the game.\n";
        exit(0);
    }
}
