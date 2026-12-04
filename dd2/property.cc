export module watopoly:property;

import <string>;
import <vector>;
import <memory>;
import :square;

using namespace std;

export class Player;
export class Game;

export class Property : public Square{

    protected:
        Player *owner; // nullptr means building is unowned (Bank)
        int price;     // purchase price 
        bool mortgaged; 

    public: 
        // Constructor 
        Property(string name, int index, int price); 
        // Destructor
        virtual ~Property() = default; 

        // Shared turn logic (Template Method): 
        // if property is unowned -> offer p to buy
        // else aution the property 
        // if property is owned by another player and not mortgaged 
        //                                              -> charge p.getTuition()
        void landOn(Player &p, Game &g) override; 

        // Each ownable type decides its own rent/tuition/fee
        virtual int getTuition(Game &g) = 0;

        // Ownership and state of property 
        Player *getOwner() const;
        void setOwner(Player *p);
        int getPrice() const;
        bool isMortgaged() const;
        void setMortgaged(bool m); // Used by trades, bankruptcy, and loading a game.
        int getImprovements() const override;

        // Mortgage rules: receive 50% of price, unmortgage costs 60% of price
        // Return false if the action is not allowed
        virtual bool mortgage();
        virtual bool unmortgage();

        // pay 10% of price, charged when someone recieves a mortgage property
        // through trade or bankrupcy 
        void payMortgageFee(Game &g);

        // Returns true if the property is transferable  
        virtual bool isTradable() const;


};

// Factory used by Board (the counterpart of createNonProperty()).
// Returns the 28 ownable buildings in board order, with the data from Table 1 of the spec.
// The academic buildings of each monopoly block share one MonopolyBlock.
export vector<unique_ptr<Property>> createProperties();
