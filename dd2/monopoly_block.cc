export module watopoly:monopoly_block;

import <string>;
import <vector>;
import :academic_building;
import :property;

using namespace std;

// A group of 2 or 3 academic buildings that form a monopoly.
// HAS-A (aggregation): it holds non-owning pointers; Board owns the buildings.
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
};
