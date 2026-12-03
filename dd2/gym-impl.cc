module watopoly;

import <string>;
import :gym;
import :player;
import :game;

using namespace std;

// Constructor
Gym::Gym(string name, int index) : Property{name, index, GYM_PRICE} {}

int Gym::getTuition(Game &g)
{

    if (owner == nullptr)
        return 0;
        
    int gyms = 0;

    for (Property *prop : owner->getProperties())
    {
        if (dynamic_cast<Gym *>(prop))
            ++gyms;
    }

    int mult = (gyms >= 2) ? TWO_GYM_MULT : ONE_GYM_MULT;
    return mult * g.getLastRoll();
}
