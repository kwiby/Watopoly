module watopoly;

import <iostream>;
import <sstream>;
import <string>;
import <vector>;
import :game;
import :player;
import :property;
import :academic_building;

using namespace std;

// Basic Constructor
Game::Game(const Config &config) : config{config},
                                   rng{config.getSeed()},
                                   board{make_unique<Board>()},
                                   dice{make_unique<Dice>(rng, config.getIsTesting())},
                                   bank{make_unique<Bank>()},
                                   timsCupPool{make_unique<TimsCupPool>()},
                                   curPlayer{nullptr},
                                   doublesCount{0},
                                   lastRoll{-1} // No last dice roll available yet.
{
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
        }

        curPlayer = players.front().get();

        cout << endl;
    }
}

void Game::run() {
    setup();

    while (!isGameOver()) {
        cout << "+--===-{ " << curPlayer->name << "'s Turn' }-===--+" << endl;
    }
}

void Game::nextTurn()
{
    if (players.empty())
        return;

    for (int i = 0; i < players.size(); i++)
    {
        if (players[i].get() == curPlayer)
        {
            curPlayer = players[(i + 1) % players.size()].get();
            doublesCount = 0;
            lastRoll = -1;

            return;
        }
    }
}

void Game::resolveRoll(const pair<int, int> &roll)
{
    lastRoll = roll.first + roll.second;

    if (dice->isDoubles())
    {
        doublesCount++;
    }
    else
    {
        doublesCount = 0;
    }

    if (doublesCount == 3)
    {
        sendToTims(*curPlayer);
        return;
    }

    moveAndResolve(*curPlayer, lastRoll);
}

// Movement Methods
void Game::sendToTims(Player &player)
{
    player.setPos(10);
    player.setInTims(true);
    player.setNumTurnsInTims(0);

    doublesCount = 0;
}

void Game::moveAndResolve(Player &player, int numSquares)
{
    int oldPos = player.getPos();
    int newPos = (oldPos + numSquares) % 40;
    if (newPos < 0)
        newPos += 40;

    // TODO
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

        while (player.getNumTimsCups() > 0)
        {
            player.useTimsCup();
            creditor->addTimsCup();
        }

        for (Property *prop : properties)
        {
            player.removeProperty(prop);
            prop->setOwner(creditor);
            creditor->addProperty(prop);

            if (prop->isMortgaged())
            {
                receiveMortgaged(*creditor, *prop);
            }
        }

        return;
    }

    // Owed to the bank: the properties go back on the market as unmortgaged,
    // and the Roll Up the Rim cups are destroyed.

    player.setMoney(0);
    timsCupPool->destroy(player.getNumTimsCups());

    while (player.getNumTimsCups() > 0)
    {
        player.useTimsCup();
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
    }
}

void Game::charge(Player &player, Payee &payee, int amount)
{
    if (player.getMoney() >= amount)
    {
        player.pay(amount);
        payee.receive(amount);
        return;
    }

    cout << player.getName() << " owes $" << amount << " but only has $"
         << player.getMoney() << "." << endl;
    cout << "Raise the money (mortgage, improve <property> sell, trade) or type bankrupt." << endl;

    while (player.getMoney() < amount)
    {
        cout << "> ";

        string line;
        if (!getline(cin, line))
            return; // End of input: stop.

        istringstream iss{line};
        string cmd;
        iss >> cmd;

        vector<string> args;
        string arg;
        while (iss >> arg)
            args.push_back(arg);

        if (cmd == "bankrupt")
        {

            if (liquidationValue(player) >= amount)
            {
                cout << "You can still raise enough money, so you cannot declare bankruptcy." << endl;
            }
            else
            {
                handleBankruptcy(player, payee);
                return;
            }
        }
        else if (cmd == "mortgage" && args.size() == 1)
        {
            mortgageProperty(player, args[0]);
        }
        else if (cmd == "improve" && args.size() == 2)
        {
            improveProperty(player, args[0], args[1]);
        }
        else if (cmd == "trade")
        {
            tradeProperty(player, args);
        }
        else if (cmd == "assets")
        {
            printAssets(player);
        }
        else if (cmd == "all")
        {
            printAllAssets();
        }
        else
        {
            cout << "Invalid command! You still need $" << amount - player.getMoney() << " or you must declare bankruptcy." << endl;
        }
    }

    player.pay(amount);
    payee.receive(amount);
}
