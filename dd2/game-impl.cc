module game;

import property;

using namespace std;

// Basic Constructor
Game::Game(const Config& config):
    config{config},
    rng{config.seed},
    board{make_unique<Board>()},
    dice{make_unique<Dice>(rng, config.isInTestMode)},
    bank{make_unique<Bank>()},
    timsCupPool{make_unique<TimsCupPool>()},
    curPlayer{nullptr},
    doublesCount{0},
    lastRoll{-1} // No last dice roll available yet.
{}

// Game State Methods
int Game::getLastRoll() const {
    return lastRoll;
}

bool Game::isGameOver() const {
    return players.size() <= 1;
}

// Game Flow Methods
void Game::run() {
    while (!isGameOver()) {
        // TODO
    }
}

void Game::nextTurn() {
    if (players.empty()) return;

    for (int i = 0; i < players.size(); i++) {
        if (players[i].get() == curPlayer) {
            curPlayer = players[(i + 1) % players.size()].get();
            doublesCount = 0;
            lastRoll = -1;

            return;
        }
    }
}

void Game::resolveRoll(const pair<int, int>& roll) {
    lastRoll = roll.first + roll.second;

    if (dice->isDoubles()) {
        doublesCount++;
    } else {
        doublesCount = 0;
    }

    if (doublesCount == 3) {
        sendToTims(*curPlayer);
        return;
    }

    moveAndResolve(*curPlayer, lastRoll);
}

// Movement Methods
void Game::sendToTims(Player& player) {
    player.setPos(10);
    player.setInTims(true);
    player.setNumTurnsInTims(0);

    doublesCount = 0;
}

void Game::moveAndResolve(Player& player, int numSquares) {
    int oldPos = player.getPos();
    int newPos = (oldPos + numSquares) % 40;
    if (newPos < 0) newPos += 40;

    // TODO
}

// Financial Methods
void Game::handleBankruptcy(Player& player, Payee& payee) {
    // TODO
}

void Game::transferAssets(Player& player, Payee& payee) {
    // TODO
}

void Game::charge(Player& player, Payee& payee, int amount) {
    // TODO
}
