export module watopoly:monopoly_block;

import <string>;
import <vector>;

using namespace std;

export class AcademicBuilding;
export class Player;

export class MonopolyBlock
{
    string name; 
    vector<AcademicBuilding *> buildings;

    public:
        // Constructor 
        MonopolyBlock(string name); 

        // Called by board setup
        void addBuilding(AcademicBuilding *b); 

        // Returns true if every building in the block is owned by p. Otherwise
        // false.
        bool ownedBy(Player *p) const; 

        // True if any building in the block has at least 1 improvement. 
        bool anyImproved() const; 

        // Returns True if a building is mortgaged 
        bool anyMortgaged() const; 
};
