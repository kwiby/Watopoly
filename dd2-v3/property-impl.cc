module watopoly;
import <string>;
import <vector>;
import <memory>;
import <map>;
import <iostream>;
import :property;
import :player;
import :game;


using namespace std;

Property::Property(string name, int index, int price) : 
    Square{name, index}, owner{nullptr}, price{price}, mortgaged{false} {}

// Template Method
void Property::landOn(Player &p, Game &g)
{
    if (owner == nullptr)
    {

        bool bought = g.offerPurchase(p, *this);

        if (!bought)
        {
            g.auctionProperty(*this);
        }
    }
    else if (owner == &p)
    {
        cout << p.getName() << " owns " << name << "." << endl;
    }
    else if (mortgaged)
    {
        cout << name << " is mortgaged, so " << p.getName() << " owes nothing." << endl;
    }
    else
    {
        int tuition = getTuition(g);
        cout << p.getName() << " owes " << owner->getName() << " $" << tuition << " for " << name << "." << endl;

        // Needs Player to implement Payee so *owner converts to Payee&
        if (g.charge(p, *owner, tuition))
        {
            cout << p.getName() << " paid " << owner->getName() << " $" << tuition << "." << endl;
        }
    }
}


// Ownership and state of property 
Player* Property::getOwner() const{
    return owner; 
}

void Property::setOwner(Player *p){
    owner = p; 
}

int Property::getPrice() const {
    return price; 
}

bool Property::isMortgaged() const {
    return mortgaged;
}

void Property::setMortgaged(bool m) {
    mortgaged = m;
}

int Property::getImprovements() const {
    return 0;
}

bool Property::mortgage(){
    if(owner == nullptr || mortgaged) return false; 

    mortgaged = true; 
    owner->receive(price / 2); 
    return true; 
}

bool Property::unmortgage(){
    if(owner == nullptr || !mortgaged) return false; 

    int cost = price * 6 / 10; // 50% principal + 10% fee = 60%
    if(owner->getMoney() < cost) return false; // can't afford it

    owner->pay(cost); 
    mortgaged = false; 
    return true; 
}


void Property::payMortgageFee(Game &g) {
    if (owner == nullptr || !mortgaged) return;

    int fee = price / 10;
    g.chargeBank(*owner, fee);   // placeholder name, need to implement in GAME
}

bool Property::isTradable() const {
    return true;
}

// Factory
namespace {
    enum class PropertyType { Academic, Residence, Gym };

    struct PropertyInfo {
        string name;
        int index; // Position on the board.
        PropertyType type;
        string block; // Monopoly block (only used by academic buildings).
        int price;
        int improvCost; // 0 for residences and gyms.
        vector<int> tuition; // Tuition with 0 - 5 improvements (empty for residences and gyms).
    };

    const vector<PropertyInfo> PROPERTY_TABLE{
        // name   index  type                    block        price improv tuition (0 - 5 improvements)
        {"AL",    1,  PropertyType::Academic,  "Arts1",     40,   50,  {2, 10, 30, 90, 160, 250}},
        {"ML",    3,  PropertyType::Academic,  "Arts1",     60,   50,  {4, 20, 60, 180, 320, 450}},
        {"MKV",   5,  PropertyType::Residence, "Residence", 200,  0,   {}},
        {"ECH",   6,  PropertyType::Academic,  "Arts2",     100,  50,  {6, 30, 90, 270, 400, 550}},
        {"PAS",   8,  PropertyType::Academic,  "Arts2",     100,  50,  {6, 30, 90, 270, 400, 550}},
        {"HH",    9,  PropertyType::Academic,  "Arts2",     120,  50,  {8, 40, 100, 300, 450, 600}},
        {"RCH",   11, PropertyType::Academic,  "Eng",       140,  100, {10, 50, 150, 450, 625, 750}},
        {"PAC",   12, PropertyType::Gym,       "Gym",       150,  0,   {}},
        {"DWE",   13, PropertyType::Academic,  "Eng",       140,  100, {10, 50, 150, 450, 625, 750}},
        {"CPH",   14, PropertyType::Academic,  "Eng",       160,  100, {12, 60, 180, 500, 700, 900}},
        {"UWP",   15, PropertyType::Residence, "Residence", 200,  0,   {}},
        {"LHI",   16, PropertyType::Academic,  "Health",    180,  100, {14, 70, 200, 550, 750, 950}},
        {"BMH",   18, PropertyType::Academic,  "Health",    180,  100, {14, 70, 200, 550, 750, 950}},
        {"OPT",   19, PropertyType::Academic,  "Health",    200,  100, {16, 80, 220, 600, 800, 1000}},
        {"EV1",   21, PropertyType::Academic,  "Env",       220,  150, {18, 90, 250, 700, 875, 1050}},
        {"EV2",   23, PropertyType::Academic,  "Env",       220,  150, {18, 90, 250, 700, 875, 1050}},
        {"EV3",   24, PropertyType::Academic,  "Env",       240,  150, {20, 100, 300, 750, 925, 1100}},
        {"V1",    25, PropertyType::Residence, "Residence", 200,  0,   {}},
        {"PHYS",  26, PropertyType::Academic,  "Sci1",      260,  150, {22, 110, 330, 800, 975, 1150}},
        {"B1",    27, PropertyType::Academic,  "Sci1",      260,  150, {22, 110, 330, 800, 975, 1150}},
        {"CIF",   28, PropertyType::Gym,       "Gym",       150,  0,   {}},
        {"B2",    29, PropertyType::Academic,  "Sci1",      280,  150, {24, 120, 360, 850, 1025, 1200}},
        {"EIT",   31, PropertyType::Academic,  "Sci2",      300,  200, {26, 130, 390, 900, 1100, 1275}},
        {"ESC",   32, PropertyType::Academic,  "Sci2",      300,  200, {26, 130, 390, 900, 1100, 1275}},
        {"C2",    34, PropertyType::Academic,  "Sci2",      320,  200, {28, 150, 450, 1000, 1200, 1400}},
        {"REV",   35, PropertyType::Residence, "Residence", 200,  0,   {}},
        {"MC",    37, PropertyType::Academic,  "Math",      350,  200, {35, 175, 500, 1100, 1300, 1500}},
        {"DC",    39, PropertyType::Academic,  "Math",      400,  200, {50, 200, 600, 1400, 1700, 2000}}
    };
}

vector<unique_ptr<Property>> createProperties() {
    vector<unique_ptr<Property>> properties;
    map<string, shared_ptr<MonopolyBlock>> blocks;

    for (const PropertyInfo& info : PROPERTY_TABLE) {
        switch (info.type) {
            case PropertyType::Academic: {
                shared_ptr<MonopolyBlock>& block = blocks[info.block];
                if (!block) block = make_shared<MonopolyBlock>(info.block);

                auto building = make_unique<AcademicBuilding>(info.name, info.index, info.price, info.improvCost, info.tuition, block);
                block->addBuilding(building.get());
                properties.push_back(std::move(building));
                break;
            }
            case PropertyType::Residence:
                properties.push_back(make_unique<Residence>(info.name, info.index, info.price));
                break;
            case PropertyType::Gym:
                properties.push_back(make_unique<Gym>(info.name, info.index));
                break;
        }
    }

    return properties;
}
