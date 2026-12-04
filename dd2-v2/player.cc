export module watopoly:player;

import <string>;
import <vector>;

import payee;
import :property;

using namespace std;

export class Player : public Payee {
    vector<Property*> properties; // Non-owning pointers to properties that the player has.

    string name;
    char piece; // The character that represents the player.
    int money;
    int pos; // The current index position of the player on the board.

    bool isInTims;
    int numTurnsInTims;
    int numTimsCups;

    bool isBankrupt;

    public:
        // Basic Constructors
        Player(const string& name, char piece);
        Player(const string& name, char piece, int money, int pos, bool isInTims, int numTurnsInTims, int numTimsCups);

        // Financial Methods
        void receive(int amount) override; // Adds money to the player's balance.
        void pay(int amount); // Removes money from the player's balance.
        int getNetWorth() const; // Gets sum of money, value of properties, and value of improvements.

        // Tims Cup Methods
        void addTimsCup(); // Can only add 1 at a time.
        bool removeTimsCup(); // Only removes a tims cup, nothing else.
        bool useTimsCup(); // Returns true if the player has a tims cup to use (and uses it).

        // Property Methods
        void addProperty(Property* property);
        void removeProperty(Property* property);

        // Getters
        const vector<Property*>& getProperties() const;
        const string& getName() const;
        char getPiece() const;
        int getMoney() const; // Gets only the amount of money the player has.
        int getPos() const;
        bool getIsInTims() const;
        int getNumTurnsInTims() const;
        int getNumTimsCups() const;
        bool getIsBankrupt() const;

        // Setters
        void setPos(int pos);
        void setIsInTims(bool isInTims);
        void setNumTurnsInTims(int numTurnsInTims);
        void setIsBankrupt(bool isBankrupt);
        void setMoney(int money);
};
