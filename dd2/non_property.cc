export module watopoly:non_property;

import <string>;
import <memory>;
import :square;


using namespace std;

// Abstract base class of all squares that cannot be owned.
export class NonProperty : public Square {
    public:
        // Basic Constructor
        NonProperty(const string& name, int index);
};

// Counterpart of createProperty(). nullptr => the index is an ownable building.
export unique_ptr<Square> createNonProperty(int index);
