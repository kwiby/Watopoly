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
    int numNotBankrupt = 0;
    for (const auto& player : players) {
        if (!player->getIsBankrupt()) {
            numNotBankrupt++;
        }
    }

    return numNotBankrupt <= 1;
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
            while (true) {
		cout << "Enter the name of Player " << i + 1 << ": ";
		if (!(cin >> name)) return;

		if (name == "BANK") {
		    cout << "Can't have the name BANK, it's a reserved term!" << endl;
		    continue;
		}

		bool nameTaken = false;

		for (const auto& player : players) {
		    if (player->getName() == name) {
			nameTaken = true;
			break;
		    }
		}

		if (nameTaken) {
		    cout << "The player name is already taken!" << endl;
		} else {
		    break;
		}
	    }

            // Get player piece
            while (true) {
                cout << "Enter the piece for Player " << i + 1 << " (" << validPieces << "): ";
                if (!(cin >> piece)) return;

                if (validPieces.find(piece) == string::npos) {
		    cout << "Invalid player piece!" << endl;
		} else if (usedPieces.find(piece) != string::npos) {
		    cout << "The player piece is already taken!" << endl;
		} else {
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
    for (size_t i = 0; i < players.size(); i++) {
        if (players[i].get() == curPlayer) {
            for (size_t j = 1; j < players.size(); j++) {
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
    }
}

bool Game::leaveTims(Player& player, bool useCup) {
    if (!player.getIsInTims() || player.getIsBankrupt()) {
        return false;
    }

    auto* line = dynamic_cast<DCTimsLine*>(board->squareAt(Board::TIMS_LINE_INDEX));

    if (useCup) {
        if (!line->useCupToLeave(player, *this)) {
            cout << "You have no Roll Up the Rim cup." << endl;
            return false;
        }

        return true;
    }

    line->payToLeave(player, *this);

    return cin && !player.getIsBankrupt() && !player.getIsInTims();
}

void Game::resolveTimsRoll(const pair<int, int>& roll) {
    canRoll = false;

    // Player successfully rolls doubles to escape Tims
    if (roll.first == roll.second) {
        cout << curPlayer->getName() << " escaped Tims by rolling doubles!" << endl;
        DCTimsLine::release(*curPlayer);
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
    bool useCup = false;

    if (curPlayer->getNumTimsCups() > 0) {
        while (true) {
            cout << "Leave Tims: enter pay ($50) or cup: ";
            string line, choice, extra;
            if (!getline(cin, line)) return;

            istringstream input{line};
            if ((input >> choice) && !(input >> extra) && (choice == "pay" || choice == "cup")) {
                useCup = choice == "cup";
                break;
            }

            cout << "Enter pay or cup.\n";
        }
    }

    if (!leaveTims(*curPlayer, useCup)) return;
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

	if (isGameOver()) return;

        // Handle fees for receiving mortgaged properties
        for (Property* prop : properties) {
            if (prop->isMortgaged() && prop->getOwner() == creditor) {
                receiveMortgaged(*creditor, *prop);

                if (!cin || creditor->getIsBankrupt() || isGameOver()) return;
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

    if (isGameOver()) return;

    for (Property *prop : properties)
    {
        auctionProperty(*prop);
        if (!cin || isGameOver()) return;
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
                } else {
                    handleBankruptcy(player, payee);
                    board->notifyObservers();

                    return false;
                }
            } else {
                cmdInterp.execute(*this, player, cmd);
                board->notifyObservers();
                if (!cin || player.getIsBankrupt() || isGameOver()) return false;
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
