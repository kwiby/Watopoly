module watopoly;

import <iostream>;
import <sstream>;
import <string>;
import <vector>;
import :property;
import :player;
import :auction;

using namespace std;

void Auction::run(Property &prop, vector<Player *> &participants)
{
    vector<Player *> bidders;
    int currentBid = 0;
    int i = 0;

    for (Player *p : participants)
    {
        if (!p->getIsBankrupt())
        {
            bidders.push_back(p);
        }
    }

    while (bidders.size() > 1)
    {
        Player *player = bidders[i];

        cout << player->getName() << ", current bid is $" << currentBid
             << ". Enter a bid or 'withdraw': ";

        // Read a whole line, like the command interpreter does, so no leftover
        // newline is left in the input for the next command.
        string line;
        if (!getline(cin, line)) return; // End of input: stop the auction.

        istringstream iss{line};
        string word;
        iss >> word;

        if (word == "withdraw")
        {
            bidders.erase(bidders.begin() + i);
            if (i >= static_cast<int>(bidders.size())) i = 0;
            continue;
        }

        // The whole word must be a number (this rejects input like "50abc").
        istringstream num{word};
        int amount;
        char extra;
        if (!(num >> amount) || (num >> extra))
        {
            cout << "Invalid input." << endl;
        }
        else if (amount <= currentBid || amount > player->getMoney())
        {
            cout << "Invalid bid." << endl;
        }
        else
        {
            currentBid = amount;
            i = (i + 1) % static_cast<int>(bidders.size());
        }
    }

    if (currentBid == 0) return; // Nobody bid: the property stays unowned.

    // The last bidder left is always the highest bidder: a player's turn only
    // comes round again after everyone else has raised or withdrawn.
    Player *winner = bidders[0];
    winner->pay(currentBid);
    prop.setOwner(winner);
    winner->addProperty(&prop);
    cout << winner->getName() << " wins " << prop.getName()
         << " for $" << currentBid << "." << endl;
}
