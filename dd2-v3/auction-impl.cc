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
    if (prop.getOwner() != nullptr) return;

    vector<Player *> bidders;
    for (Player* p : participants) {
        if (p != nullptr && !p->getIsBankrupt()) {
            bidders.push_back(p);
        }
    }

    int currentBid = 0;
    Player* leader = nullptr;
    size_t i = 0;

    while (!bidders.empty())
    {
        if (bidders.size() == 1 && leader == bidders.front()) break;
	if (i >= bidders.size()) i = 0;

        Player *player = bidders[i];

	// Skip the current highest bidder.
        if (player == leader) {
            i = (i + 1) % bidders.size();
            continue;
        }

        cout << player->getName() << ", bidding on " << prop.getName()
             << ", current bid is $" << currentBid << ". Enter a bid or 'withdraw': ";

        // Read a whole line, like the command interpreter does, so no leftover
        // newline is left in the input for the next command.
        string line, word, extra;
        if (!getline(cin, line)) return; // End of input: stop the auction.

        istringstream iss{line};
        if (!(iss >> word) || (iss >> extra)) {
            cout << "Invalid input" << endl;
            continue;
        }

        if (word == "withdraw")
        {
            bidders.erase(bidders.begin() + i);
            continue;
        }

        // The whole word must be a number (this rejects input like "50abc").
        istringstream num{word};
        int amount;
        if (!(num >> amount) || (num >> extra) || amount <= currentBid || amount > player->getMoney()) {
            cout << "Invalid bid." << endl;
            continue;
        }

        currentBid = amount;
        leader = player;
        i = (i + 1) % bidders.size();
    }

    if (!leader) {
        cout << "No bids; " << prop.getName() << " remains unowned." << endl;
        return;
    }
    leader->pay(currentBid);
    prop.setOwner(leader);
    leader->addProperty(&prop);
    cout << leader->getName() << " wins " << prop.getName() << " for $" << currentBid << "." << endl;
}
