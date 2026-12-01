export module watopoly:board;

import subject;
import observer;
import :square;

import <vector>;
import <memory>;
import <string>;

using namespace std;

// Defined in :player and :property.
export class Player;
export class Property;

// Owns the 40 squares. Subject of the Observer Pattern.
export class Board : public Subject {
    vector<unique_ptr<Square>> squares; // squares[i] is the square at position i.
    vector<Observer*> observers; // Non-owning.
    vector<Player*> players; // Non-owning (Game owns the players).

    public:
        static const int NUM_SQUARES = 40;
        static const int OSAP_INDEX = 0;
        static const int TIMS_LINE_INDEX = 10;
        static const int GO_TO_TIMS_INDEX = 30;

        // Basic Constructor
        Board();

        // Observer Methods
        void attach(Observer* observer) override;
        void notifyObservers() override;

        // Player Methods
        void addPlayer(Player* player);
        void removePlayer(Player* player);
        const vector<Player*>& getPlayers() const;

        // Collects OSAP when passing it forwards. Does NOT call landOn(). Returns the new position.
        int movePlayer(Player& player, int numSquares);

        // Square Methods
        Square* squareAt(int index) const; // Wraps around.
        Square* getSquare(const string& name) const; // Case-insensitive. nullptr if not found.
        vector<Property*> getProperties() const; // In board order (the save file order).
};
