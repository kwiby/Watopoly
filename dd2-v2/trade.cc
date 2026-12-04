export module watopoly:trade;

import <string>;
import :player;
import :property;

using namespace std;

export class Game;

// A proposed trade between two players. give/receive are either a
// dollar amount ("200") or a property name ("AL").
export class Trade
{
    Player *from;          // player who proposes the trade
    Player *to;            // player who is asked to accept
    int giveMoney;         // money that `from` gives (0 if none)
    Property *giveProp;    // property that `from` gives (nullptr if none)
    int receiveMoney;      // money that `from` receives (0 if none)
    Property *receiveProp; // property that `from` receives (nullptr if none)

    // Moves one property between players
    void transferProperty(Property *prop, Player &oldOwner, Player &newOwner, Game &g);

public:
    Trade(Player *from, Player *to,
          int giveMoney, Property *giveProp,
          int receiveMoney, Property *receiveProp);
          
    // True if both sides can legally complete the trade right now.
    bool isValid() const;

    // Carries out the trade (does nothing if the trade is not valid)
    void execute(Game &g);
};
