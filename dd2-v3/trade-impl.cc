module watopoly;

import <string>;
import :player;
import :property;
import :trade;

using namespace std;

Trade::Trade(Player *from, Player *to,
             int giveMoney, Property *giveProp,
             int receiveMoney, Property *receiveProp) : from{from}, to{to},
                                                        giveMoney{giveMoney}, giveProp{giveProp},
                                                        receiveMoney{receiveMoney}, receiveProp{receiveProp} {}

void Trade::transferProperty(Property *prop, Player &oldOwner, Player &newOwner)
{
    oldOwner.removeProperty(prop);
    prop->setOwner(&newOwner);
    newOwner.addProperty(prop);
}

bool Trade::isValid() const
{
    if (from == nullptr || to == nullptr || from == to || from->getIsBankrupt() || to->getIsBankrupt())
        return false;

    bool givesMoney = giveMoney > 0;
    bool givesProp = giveProp != nullptr;
    bool wantsMoney = receiveMoney > 0;
    bool wantsProp = receiveProp != nullptr;

    // Each side offers exactly one thing: money or a property.
    if (givesMoney == givesProp) return false;
    if (wantsMoney == wantsProp) return false;

    // Money for money is never allowed.
    if (givesMoney && wantsMoney) return false;

    // Whoever offers money must be able to pay it.
    if (givesMoney && from->getMoney() < giveMoney) return false;
    if (wantsMoney && to->getMoney() < receiveMoney) return false;

    // Whoever offers a property must own it, and it must be tradable
    // (no improvements on it or anywhere in its block).
    if (givesProp && (giveProp->getOwner() != from || !giveProp->isTradable())) return false;
    if (wantsProp && (receiveProp->getOwner() != to || !receiveProp->isTradable())) return false;

    return true;
}

void Trade::execute(Game &g)
{
    if (!isValid()) return;

    if (giveMoney > 0)
    {
        from->pay(giveMoney);
        to->receive(giveMoney);
    }
    if (receiveMoney > 0)
    {
        to->pay(receiveMoney);
        from->receive(receiveMoney);
    }

    if (giveProp != nullptr) transferProperty(giveProp, *from, *to);
    if (receiveProp != nullptr) transferProperty(receiveProp, *to, *from);

    // The new owners must pay 10% of the original price of received mortgaged properties and may immediately unmortgage them.
    if (giveProp != nullptr && giveProp->getOwner() == to && giveProp->isMortgaged() && !to->getIsBankrupt()) {
        g.receiveMortgaged(*to, *giveProp);
    }
    if (receiveProp != nullptr && receiveProp->getOwner() == from && receiveProp->isMortgaged() && !from->getIsBankrupt()) {
        g.receiveMortgaged(*from, *receiveProp);
    }
}
