export module watopoly:academic_building;

import <string>;
import <vector>;
import <memory>;
import :property;
import :game;

using namespace std; 

export class MonopolyBlock;

// AcademicBuilding IS-A Property: it inherits owner, price, and mortgage handling.
export class AcademicBuilding: public Property {

    shared_ptr<MonopolyBlock> block; // Shared by all the buildings of the block (the last one destroys it)
    int improvements;          // 0 to 5 (1-4 are bathrooms, 5 is the cafetria)
    int improvCost;            // Cost to buy one improvement (sell price is half)
    vector<int> tuitionTable;  // Tuition indexed by improvement level (always size 6)

    static const int MAX_IMPROVEMENTS = 5; 

    public: 
        // Constructor 
        AcademicBuilding(string name, int index, int price, int improvCost,
            const vector<int> &tuitionTable, shared_ptr<MonopolyBlock> block); 

        // Returns true if the owner owns every building in this block
        bool hasMonopoly() const; 

        // Improvement methods
        // returns false if the player doesn't have a monopoly or is already 
        // at 5. Otherwise returns false, and allows player to buy improvment
        bool buyImprovement(); 

        // returns false if there are no improvements to sell. Otherwise 
        // returns true and sells the improvment. 
        bool sellImprovement(); 

        // Tuition for the current improvement level. Doubled if the owner has a 
        // monopoly and this building has 0 improvements. 
        int getTuition(Game &g) override;

        // Returns true if property has no improvements otherwise false. 
        bool isTradable() const override; 

        // Returns true if property is mortgaged 
        bool mortgage() override; 


        // Display hook (Square): TextDisplay draws the improvements of academic buildings.
        bool isImprovable() const override;

        // Getters
        int getImprovements() const override;
        int getImprovementsCost() const;
        MonopolyBlock *getBlock() const;

        // Setter
        void setImprovements(int n);
}; 
