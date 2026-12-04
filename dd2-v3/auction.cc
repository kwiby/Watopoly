export module watopoly:auction;

import <vector>;
import :property;
import :player;

using namespace std;

// Runs an auction for one property among the given players.
export class Auction
{

public:
    // participants: the players who can bid (non-owning pointers).
    // Property is passed by reference so setOwner() changes the real object.
    void run(Property &prop, vector<Player *> &participants);
};
