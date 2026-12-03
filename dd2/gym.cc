export module watopoly:gym;

import <string>; 
import :property; 

using namespace std; 

export class Game;

export class Gym: public Property {

    static const int GYM_PRICE = 150;  // Cost of PAC and CIF 
    static const int ONE_GYM_MULT = 4; // Price multipler if one gym is owned by a player 
    static const int TWO_GYM_MULT = 10;  // Price multipler if two gyms are owned by a player 

    public: 

    // Constructor, price is fixed at 150 for every gym, 
    // so no price parameter is needed. 
    Gym(string name, int index); 

    // Fee a player owes when they land here: a multiple of the dice sum,
    // where the multiple depends on how many gyms the owner has. 
    int getTuition(Game &g) override; 

}; 
