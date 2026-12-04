module watopoly;

import <iostream>;
import <string>;
import <vector>;
import <sstream>;
import :game;
import :player;
import :property;
import :academic_building;
import :auction;
import :trade;

using namespace std;

// True if the whole string is a (reasonably short) non-negative number.
static bool isNumber(const string &s)
{
    if (s.empty() || s.size() > 9) return false;

    for (char c : s)
    {
        if (c < '0' || c > '9') return false;
    }

    return true;
}

// Charges the player and pays the bank. Property classes use this so they never
// need direct access to the bank.
void Game::chargeBank(Player &player, int amount)
{
    charge(player, *bank, amount);
}

// Offers an unowned property to a player. Returns true if the player bought it,
// and false if they declined or could not afford it (the caller then auctions it).
bool Game::offerPurchase(Player &player, Property &property)
{
    if (player.getMoney() < property.getPrice())
    {
        cout << player.getName() << " cannot afford " << property.getName()
             << " ($" << property.getPrice() << ")." << endl;
        return false;
    }

    while (true)
    {
        cout << property.getName() << " is unowned. Buy it for $"
             << property.getPrice() << "? (yes/no): ";

        string line;
        if (!getline(cin, line)) return false; // End of input: decline.

        if (line == "yes")
        {
            player.pay(property.getPrice());
            property.setOwner(&player);
            player.addProperty(&property);
            cout << player.getName() << " bought " << property.getName() << "." << endl;
            return true;
        }

        if (line == "no") return false;

        cout << "Please answer yes or no." << endl;
    }
}

// Runs an auction among every player still in the game.
void Game::auctionProperty(Property &property)
{
    vector<Player *> participants;

    for (const auto &p : players)
    {
        participants.push_back(p.get());
    }

    Auction auction;
    auction.run(property, participants);
}

Player *Game::findPlayer(const string &name) const
{
    for (const auto &p : players)
    {
        if (p->getName() == name) return p.get();
    }

    return nullptr;
}

Property *Game::findProperty(const string &name) const
{
    return dynamic_cast<Property *>(board->getSquare(name));
}

// A player who receives a mortgaged property (trade or bankruptcy) pays 10% to the
// bank right away. They may then unmortgage it by paying just the principal (50%).
// If they leave it mortgaged, unmortgaging later costs 60% (see Property::unmortgage).
void Game::receiveMortgaged(Player &newOwner, Property &property)
{
    if (isGameOver() || newOwner.getIsBankrupt() || property.getOwner() != &newOwner || !property.isMortgaged()) return;
    if (!charge(newOwner, *bank, property.getPrice() / 10)) return;
    if (!cin || newOwner.getIsBankrupt() || property.getOwner() != &newOwner || !property.isMortgaged()) return;

    int cost = property.getPrice() / 2;

    while (true)
    {
        cout << newOwner.getName() << ", " << property.getName()
             << " is mortgaged. Unmortgage it now for $" << cost << "? (yes/no): ";

        string line, answer, extra;
        if (!getline(cin, line)) return; // End of input: leave it mortgaged.

        istringstream input{line};
        if (!(input >> answer) || (input >> extra)) { 
            cout << "Please answer yes or no." << endl;
            continue;
        }
        if (answer == "no") return;
        if (answer != "yes") { 
            cout << "Please answer yes or no." << endl;
            continue;
        }
        if (newOwner.getMoney() < cost) {
            cout << "You cannot afford that, so it stays mortgaged." << endl;
            return;
        }

        newOwner.pay(cost);
        property.setMortgaged(false);

        cout << property.getName() << " is no longer mortgaged." << endl;
        return;
    }
}

// Property commands (called when a player types the command)
bool Game::mortgageProperty(Player &player, const string &name)
{
    Property *prop = findProperty(name);

    if (prop == nullptr)
    {
        cout << name << " is not a property." << endl;
        return false;
    }

    if (prop->getOwner() != &player)
    {
        cout << "You do not own " << prop->getName() << "." << endl;
        return false;
    }

    if (!prop->mortgage())
    {
        cout << "Cannot mortgage " << prop->getName()
             << " (it is already mortgaged, or its improvements must be sold first)." << endl;
        return false;
    }

    cout << player.getName() << " mortgaged " << prop->getName()
         << " and received $" << prop->getPrice() / 2 << "." << endl;
    return true;
}

bool Game::unmortgageProperty(Player &player, const string &name)
{
    Property *prop = findProperty(name);

    if (prop == nullptr)
    {
        cout << name << " is not a property." << endl;
        return false;
    }

    if (prop->getOwner() != &player)
    {
        cout << "You do not own " << prop->getName() << "." << endl;
        return false;
    }

    if (!prop->unmortgage())
    {
        cout << "Cannot unmortgage " << prop->getName()
             << " (it is not mortgaged, or you cannot afford $"
             << prop->getPrice() * 6 / 10 << ")." << endl;
        return false;
    }

    cout << player.getName() << " unmortgaged " << prop->getName() << "." << endl;
    return true;
}

bool Game::improveProperty(Player &player, const string &name, const string &action)
{
    AcademicBuilding *building = dynamic_cast<AcademicBuilding *>(findProperty(name));

    if (building == nullptr)
    {
        cout << name << " is not an academic building." << endl;
        return false;
    }

    if (building->getOwner() != &player)
    {
        cout << "You do not own " << building->getName() << "." << endl;
        return false;
    }

    if (action == "buy")
    {
        if (!building->buyImprovement())
        {
            cout << "Cannot buy an improvement on " << building->getName()
                 << " (you need the whole monopoly unmortgaged, fewer than 5 improvements, and enough money)."
                 << endl;
            return false;
        }

        cout << "Bought an improvement on " << building->getName() << "." << endl;
        return true;
    }

    if (action == "sell")
    {
        if (!building->sellImprovement())
        {
            cout << building->getName() << " has no improvements to sell." << endl;
            return false;
        }

        cout << "Sold an improvement on " << building->getName() << "." << endl;
        return true;
    }

    cout << "Use: improve <property> buy/sell" << endl;
    return false;
}

// trade <name> <give> <receive>: give and receive are an amount of money or a property.
void Game::tradeProperty(Player &player, const vector<string> &args)
{
    if (args.size() != 3)
    {
        cout << "Use: trade <name> <give> <receive>" << endl;
        return;
    }

    Player *other = findPlayer(args[0]);

    if (other == nullptr || other == &player)
    {
        cout << "There is no other player named " << args[0] << "." << endl;
        return;
    }

    bool givesMoney = isNumber(args[1]);
    bool wantsMoney = isNumber(args[2]);

    if (givesMoney && wantsMoney)
    {
        cout << "It does not make sense to trade money for money." << endl;
        return;
    }

    int giveAmount = givesMoney ? stoi(args[1]) : 0;
    int receiveAmount = wantsMoney ? stoi(args[2]) : 0;
    Property *giveProp = givesMoney ? nullptr : findProperty(args[1]);
    Property *receiveProp = wantsMoney ? nullptr : findProperty(args[2]);

    if (!givesMoney && giveProp == nullptr)
    {
        cout << args[1] << " is not a property." << endl;
        return;
    }

    if (!wantsMoney && receiveProp == nullptr)
    {
        cout << args[2] << " is not a property." << endl;
        return;
    }

    Trade trade{&player, other, giveAmount, giveProp, receiveAmount, receiveProp};

    if (!trade.isValid())
    {
        cout << "That trade is not allowed (check who owns what, the money involved, and any improvements)."
             << endl;
        return;
    }

    while (true)
    {
        cout << other->getName() << ", do you accept the trade? (accept/reject): ";

        string line;
        if (!getline(cin, line)) return; // End of input.

        if (line == "accept")
        {
            trade.execute(*this);
            cout << "Trade completed." << endl;
            return;
        }

        if (line == "reject")
        {
            cout << "Trade rejected." << endl;
            return;
        }

        cout << "Please answer accept or reject." << endl;
    }
}

// assets / all: display what each player owns.
void Game::printAssets(const Player &player) const
{
    cout << player.getName() << " (" << player.getPiece() << "): $" << player.getMoney()
         << ", " << player.getNumTimsCups() << " Roll Up the Rim cup(s)" << endl;

    for (Property *prop : player.getProperties())
    {
        cout << "  " << prop->getName();

        if (prop->isMortgaged())
        {
            cout << " (mortgaged)";
        }
        else if (prop->getImprovements() > 0)
        {
            cout << " (" << prop->getImprovements() << " improvements)";
        }

        cout << endl;
    }
}

void Game::printAllAssets() const
{
    for (const auto &p : players)
    {
        if (!p->getIsBankrupt()) printAssets(*p);
    }
}
