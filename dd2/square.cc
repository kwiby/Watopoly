export module watopoly:square;

import <string>;

using namespace std;

// Defined in :player and :game.
export class Player;
export class Game;

export class Square {
    protected:
        string name;
        int index; // Position on the board (0 - 39).

    public:
        // Basic Constructor & Destructor
        Square(const string& name, int index);
        virtual ~Square() = default;

        virtual void landOn(Player& player, Game& game) = 0;

        // Getters
        const string& getName() const;
        int getIndex() const;

        // Display Hooks (overridden by AcademicBuilding so TextDisplay can draw improvements)
        virtual bool isImprovable() const;
        virtual int getImprovements() const;
};
