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
    Player *higestBidder = nullptr;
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

        string input;
        cin >> input;

        if (input == "withdraw")
        {
            // Note write a citation about static
            bidders.erase(bidders.begin() + i);
            if (i >= static_cast<int>(bidders.size()))
                i = 0;
            continue;
        }

        istringstream iss{input};
        int amount;
        if (!(iss >> amount))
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
            i = (i + 1) % bidders.size(); 
        }
    }

    if(currentBid == 0) return; // Nobody bid: the property stays unowned.

    Player *winner = bidders[0];
    winner->pay(currentBid);
    prop.setOwner(winner);
    winner->addProperty(&prop);
    cout << winner->getName() << " wins " << prop.getName()
         << " for $" << currentBid << "." << endl;
}
