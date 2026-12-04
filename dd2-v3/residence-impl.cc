module watopoly;
import <string>;
import :residence;
import :player;
import :game;


using namespace std;

const int Residence::rent[4] = {25, 50, 100, 200};

Residence::Residence(string name, int index, int price) : Property{name, index, price} {}

int Residence::getTuition(Game &)
{
    if (owner == nullptr) return 0;

    int count = 0;

    for (Property *prop : owner->getProperties())
    {
        // dynamic_cast checks at runtime whether this Property* actually points to a
        // Residence; it returns nullptr if it does not.
        // Source: "dynamic_cast in C++", GeeksforGeeks,
        // https://www.geeksforgeeks.org/cpp/dynamic-_cast-in-cpp/ (accessed Dec 2, 2026)
        if (dynamic_cast<Residence *>(prop) != nullptr)
        {
            count++;
        }
    }

    if (count == 0) return 0; // Should not happen: this residence is in the owner's list.
    return rent[count - 1];
}
