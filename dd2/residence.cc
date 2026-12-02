export module watopoly:residence: 

import <string>; 
import :property; 
import :game; 

using namespace std; 

export class Residence: public Property {

    // Rent by number of residences the owner has (1, 2, 3, 4)
    static constexpr int rent[4] = {25, 50, 100, 200}; 

    public: 

    // Constructor 
    Residence(string name, int index, int price); 

    // Rent depends on how many residences the owner owns. 
    int getTuition(Game &g) override; 

}; 