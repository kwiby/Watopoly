module watopoly;
import :property;
import :player;
import :game;

import <string>;

using namespace std;

Property::Property(string name, int index, int price) : 
    Square{name, index}, owner{nullptr}, price{price}, mortgaged{false} {}

// Template Method
void Property::landOn(Player &p, Game &g)
{
    if (owner == nullptr)
    {

        // TODO: Game::offerPurchase(Player&, Property&) -> bool
        // Asks p, checks p can afford it, takes the money, calls setOwner(&p),
        // and adds the property to p's list. Returns true if p bought it.
        bool bought = g.offerPurchase(p, *this);

        if (!bought)
        {
            // TODO: Game::auctionProperty(Property&)
            g.auctionProperty(*this);
        }
    }
    else if (owner != &p && !mortgaged)
    {

        // Needs Player to implement Payee so *owner converts to Payee&
        g.charge(p, *owner, getTuition(g));
    }

    // Otherwise: p owns it, or it's mortgaged, so nothing is owed.
}


// Ownership and state of property 
Player* Property::getOwner() const{
    return owner; 
}

void Property::setOwner(Player *p){
    owner = p; 
}

int Property::getPrice() const {
    return price; 
}

bool Property::isMortgaged() const {
    return mortgaged; 
}

int Property::getImprovements() const {
    return 0;
}

bool Property::mortgage(){
    if(owner == nullptr || mortgaged) return false; 

    mortgaged = true; 
    owner->receive(price / 2); 
    return true; 
}

bool Property::unmortgage(){
    if(owner == nullptr || !mortgaged) return false; 

    int cost = price * 6 / 10; // 50% principal + 10% fee = 60%
    if(owner->getMoney() < cost) return false; // can't afford it

    owner->pay(cost); 
    mortgaged = false; 
    return true; 
}

/*
// pay 10% of price, charged when someone receives a mortgage property
        // through trade or bankruptcy 
        void payMortgageFee();
*/

void Property::payMortgageFee(Game &g) {
    if (owner == nullptr || !mortgaged) return;

    int fee = price / 10;
    g.chargeBank(*owner, fee);   // placeholder name, need to implement in BANK
}

bool Property::isTradable() const {
    return true;
}
