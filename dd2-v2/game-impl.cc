module watopoly;

import <iostream>;
import <sstream>;
import <string>;
import <vector>;
import config;
import dice;
import tims_cup_pool;
import payee;
import :game;
import :player;
import :property;
import :academic_building;
import :command_interpreter;

using namespace std;

// Basic Constructor
Game::Game(const Config &config):
    config{config},
    rng{config.getSeed()},
    board{make_unique<Board>()},
    dice{make_unique<Dice>(rng, config.getIsTesting())},
    bank{make_unique<Bank>()},
    timsCupPool{make_unique<TimsCupPool>()},
    display{make_unique<TextDisplay>(board.get())},
    curPlayer{nullptr},
    doublesCount{0},
    lastRoll{-1}, // No last dice roll available yet.
    canRoll{true}
{
    board->attach(display.get());
}

// Game State Methods
int Game::getLastRoll() const
{
    return lastRoll;
}

bool Game::isGameOver() const
{
    return players.size() <= 1;
}

// Getters
Board &Game::getBoard()
{
    return *board;
}

Bank &Game::getBank()
{
    return *bank;
}

TimsCupPool &Game::getTimsCupPool()
{
    return *timsCupPool;
}

default_random_engine &Game::getRng()
{
    return rng;
}

// Game Flow Methods
void Game::setup() {
    if (!config.getLoadFile().empty()) { // A save file is available to load (overwrites the values by constructor).
        GameSerializer::load(*this, config.getLoadFile());
    } else { // No save file to load, completely fresh game state.
        int numPlayers;

        // Get # players
        while (true) {
            cout << "Enter the # of players (2-6): ";

            if (cin >> numPlayers && numPlayers >= 2 && numPlayers <= 6) {
                break;
            } else if (cin.eof()) {
                return;
            } else {
                cin.clear();
                string discardStr;
                getline(cin, discardStr); // Discard the whole line if not a valid int input.
            }
        }

        cout << endl;

        // Get players' info
        const string validPieces = "GBDPS$LT";
        string usedPieces;
        for (int i = 0; i < numPlayers; i++) {
            string name;
            char piece;

            // Get player name
            cout << "Enter the name of Player " << i + 1 << ": ";
            if (!(cin >> name)) return;

            // Get player piece
            while (true) {
                cout << "Enter the piece for Player " << i + 1 << " (" << validPieces << "): ";

                string tempLine;
                if (!(cin >> tempLine)) return;

                if (tempLine.length() != 1) {
                    cout << "Enter exactly 1 character!" << endl;
                } else if (validPieces.find(tempLine[0]) == string::npos) { // string::npos indicates players NOT found.
                    cout << "Invalid piece!" << endl;
                } else if (usedPieces.find(tempLine[0]) != string::npos) {
                    cout << "Piece already taken!" << endl;
                } else {
                    piece = tempLine[0];
                    usedPieces += piece;

                    break;
                }
            }

            players.emplace_back(make_unique<Player>(name, piece));
            board->addPlayer(players.back().get());
        }

        curPlayer = players.front().get();

        cout << endl;
    }
}

void Game::run() {
    setup();

    if (!cin || curPlayer == nullptr) return;

    // Discard remaining newlines from setup()
    if (config.getLoadFile().empty()) {
        string discardStr;
        getline(cin, discardStr);
    }

    CommandInterpreter cmdInterp;

    board->notifyObservers();

    while (!isGameOver()) {
        cout << "+--===-{ " << curPlayer->getName() << "'s Turn }-===--+" << endl;
        cout << "> ";

        CommandInterpreter::Command cmd = cmdInterp.parse();
        if (!cin) return;
        cmdInterp.execute(*this, *curPlayer, cmd);
        if (!cin) return;

        removeBankruptPlayers();

        board->notifyObservers();
    }

    if (players.size() == 1) {
        cout << players.front()->getName() << " wins Watopoly!!!" << endl;
    }
}

void Game::nextTurn() {
    if (players.empty()) return;

    // Get next non-bankrupt player.
    for (int i = 0; i < players.size(); i++) {
        if (players[i].get() == curPlayer) {
            for (int j = 1; j < players.size(); j++) {
                Player* candidate = players[(i + j) % players.size()].get();

                if (!candidate->getIsBankrupt()) {
                    curPlayer = candidate;

                    doublesCount = 0;
                    lastRoll = -1;
                    canRoll = true;

                    return;
                }
            }

            return;
        }
    }
}

void Game::handleRoll(const vector<string>& args) {
    if (!canRoll) {
        cout << "You can't roll!" << endl;
        return;
    }

    pair<int, int> roll;

    if (args.empty()) {
        roll = dice->roll();
    } else if (config.getIsTesting() && args.size() == 2) {
        int die1, die2;
        char extra;

        istringstream iss1{args[0]};
        istringstream iss2{args[1]};

        if (!(iss1 >> die1) || (iss1 >> extra) ||
            !(iss2 >> die2) || (iss2 >> extra) ||
            die1 < 0 || die2 < 0)
        {
            cout << "Invalid dice values!" << endl;
            return;
        }

        roll = dice->roll(die1, die2);
    } else {
        cout << "Invalid roll command!" << endl;
        return;
    }

    cout << "Rolled " << roll.first << " and " << roll.second << endl;
    resolveRoll(roll);
}

void Game::removeBankruptPlayers() {
    // Find the next non-bankrupt player before removing anyone
    if (curPlayer != nullptr && curPlayer->getIsBankrupt()) {
        nextTurn();

        if (curPlayer->getIsBankrupt()) {
            curPlayer = nullptr;
        }
    }

    // Remove all bankrupt players.
    for (auto it = players.begin(); it != players.end();) {
        if ((*it)->getIsBankrupt()) {
            it = players.erase(it);
        } else {
            it++;
        }
    } // TODO Validate/check this function
}

void Game::resolveTimsRoll(const pair<int, int>& roll) {
    canRoll = false;

    // Player successfully rolls doubles to escape Tims
    if (roll.first == roll.second) {
        cout << curPlayer->getName() << " escaped Tims by rolling doubles!" << endl;

        curPlayer->setIsInTims(false);
        curPlayer->setNumTurnsInTims(0);

        moveAndResolve(*curPlayer, lastRoll);
        return;
    }

    // Player failed to roll doubles
    int numTurns = curPlayer->getNumTurnsInTims() + 1;
    curPlayer->setNumTurnsInTims(numTurns);

    if (numTurns < 3) {
        cout << curPlayer->getName() << " remains in Tims!" << endl;
        return;
    }

    // Player failed to roll doubles 3 times.
    cout << curPlayer->getName() << " must pay $50 to leave Tims!" << endl;

    if (!charge(*curPlayer, *bank, 50)) return;

    curPlayer->setIsInTims(false);
    curPlayer->setNumTurnsInTims(0);

    moveAndResolve(*curPlayer, lastRoll);
}

void Game::resolveRoll(const pair<int, int> &roll) {
    lastRoll = roll.first + roll.second;

    if (curPlayer->getIsInTims()) {
        resolveTimsRoll(roll);
        return;
    }

    if (dice->isDoubles()) {
        doublesCount++;
    } else {
        doublesCount = 0;
    }

    if (doublesCount == 3) {
        sendToTims(*curPlayer);
        return;
    }

    canRoll = dice->isDoubles();

    moveAndResolve(*curPlayer, lastRoll);

    if (curPlayer->getIsInTims() || curPlayer->getIsBankrupt()) {
        canRoll = false;
    }
}

// Movement Methods
void Game::sendToTims(Player &player)
{
    player.setPos(10);
    player.setIsInTims(true);
    player.setNumTurnsInTims(0);

    if (&player == curPlayer) {
        doublesCount = 0;
        canRoll = false;
    }
}

void Game::moveAndResolve(Player &player, int numSquares) {
    int newPos = board->movePlayer(player, numSquares);
    board->squareAt(newPos)->landOn(player, *this);
}

int Game::liquidationValue(const Player &player) const
{
    int total = player.getMoney();

    for (Property *prop : player.getProperties())
    {
        if (AcademicBuilding *ab = dynamic_cast<AcademicBuilding *>(prop))
        {
            total += ab->getImprovements() * ab->getImprovementsCost() / 2;
        }

        if (!prop->isMortgaged())
        {
            total += prop->getPrice() / 2;
        }
    }

    return total;
}

// Financial Methods
void Game::handleBankruptcy(Player &player, Payee &payee)
{
    cout << player.getName() << " has declared bankruptcy." << endl;
    player.setIsBankrupt(true);
    board->removePlayer(&player);

    transferAssets(player, payee);
}

void Game::transferAssets(Player &player, Payee &payee)
{
    vector<Property *> properties = player.getProperties(); // Copy: the player's list changes below.

    Player *creditor = dynamic_cast<Player *>(&payee);

    if (creditor != nullptr)
    {
        // Owed to another player: they receive all of the assets.
        creditor->receive(player.getMoney());
        player.setMoney(0);

        while (player.removeTimsCup()) {
            creditor->addTimsCup();
        }

        // Transfer all properties
        for (Property *prop : properties) {
            player.removeProperty(prop);
            prop->setOwner(creditor);
            creditor->addProperty(prop);
        }

        // Handle fees for receiving mortgaged properties
        for (Property* prop : properties) {
            if (prop->isMortgaged() && prop->getOwner() == creditor) {
                receiveMortgaged(*creditor, *prop);

                if (!cin || creditor->getIsBankrupt()) return;
            }
        }

        return;
    }

    // Owed to the bank: the properties go back on the market as unmortgaged,
    // and the Roll Up the Rim cups are destroyed.

    player.setMoney(0);
    timsCupPool->destroy(player.getNumTimsCups());

    while (player.getNumTimsCups() > 0) {
        player.removeTimsCup();
    }

    for (Property *prop : properties)
    {
        player.removeProperty(prop);
        prop->setOwner(nullptr);
        prop->setMortgaged(false);

        if (AcademicBuilding *ab = dynamic_cast<AcademicBuilding *>(prop))
        {
            ab->setImprovements(0);
        }
    }

    for (Property *prop : properties)
    {
        auctionProperty(*prop);
        if (!cin) return;
    }
}

bool Game::charge(Player &player, Payee &payee, int amount) {
    if (!cin || player.getIsBankrupt()) return false;

    if (player.getMoney() < amount) {
        cout << player.getName() << " owes $" << amount << " but only has $" << player.getMoney() << "." << endl;
        cout << "Raise the money (mortgage, improve <property> sell, trade) or type bankrupt." << endl;

        CommandInterpreter cmdInterp{CommandInterpreter::InputMode::InDebt};

        while (player.getMoney() < amount) {
            cout << "> ";

            CommandInterpreter::Command cmd = cmdInterp.parse();
            if (!cin) return false;

            if (cmd.cmdType == CommandInterpreter::CommandType::Bankrupt) {
                if (!cmd.args.empty()) {
                    cout << "Usage: bankrupt" << endl;
                } else if (liquidationValue(player) >= amount) {
                    cout << "You can still raise enough money!" << endl;
                } else {
                    handleBankruptcy(player, payee);
                    return false;
                }
            } else {
                cmdInterp.execute(*this, player, cmd);
                if (!cin || player.getIsBankrupt()) return false;
            }
        }
    }

    player.pay(amount);
    payee.receive(amount);

    return true;
}

// Getters
bool Game::getCanRoll() const {
    return canRoll;
}
