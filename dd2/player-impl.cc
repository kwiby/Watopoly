module watopoly;

using namespace std;

// Basic Constructors
Player::Player(const string& name, char piece):
    name{name},
    piece{piece},
    money{1500}, // Every player begins with $1500.
    pos{0}, // Every player starts on the "Collect OSAP" square, which is index 0.
    isInTims{false},
    numTurnsInTims{0},
    numTimsCups{0},
    isBankrupt{false}
{}

Player::Player(const string& name, char piece, int money, int pos, bool isInTims, int numTurnsInTims, int numTimsCups):
    name{name},
    piece{piece},
    money{money},
    pos{pos},
    isInTims{isInTims},
    numTurnsInTims{numTurnsInTims},
    numTimsCups{numTimsCups},
    isBankrupt{false}
{}

// Financial Methods
void Player::receive(int amount) {
    money += amount;
}

void Player::pay(int amount) {
    money -= amount;
}

// Money + printed prices of all buildings owned + cost of each improvement (used by Tuition's 10% option).
int Player::getNetWorth() const {
    int netWorth = money;

    for (const Property* property : properties) {
        netWorth += property->getPrice();

        if (const AcademicBuilding* building = dynamic_cast<const AcademicBuilding*>(property)) {
            netWorth += building->getImprovements() * building->getImprovementsCost();
        }
    }

    return netWorth;
}

// Tims Cup Methods
void Player::addTimsCup() {
    numTimsCups++;
}

bool Player::removeTimsCup() {
    if (numTimsCups <= 0) return false;
    numTimsCups--;

    return true;
}

bool Player::useTimsCup() {
    if (numTimsCups <= 0 || !isInTims) return false;

    numTimsCups--;
    isInTims = false;
    numTurnsInTims = 0;

    return true;
}

// Property Methods
void Player::addProperty(Property* property) {
    properties.push_back(property);
}

void Player::removeProperty(Property* property) {
    erase(properties, property);
}

// Getters
const vector<Property*>& Player::getProperties() const { return properties; }
const string& Player::getName() const { return name; }
char Player::getPiece() const { return piece; }
int Player::getMoney() const { return money; }
int Player::getPos() const { return pos; }
bool Player::getIsInTims() const { return isInTims; }
int Player::getNumTurnsInTims() const { return numTurnsInTims; }
int Player::getNumTimsCups() const { return numTimsCups; }
bool Player::getIsBankrupt() const { return isBankrupt; }

// Setters
void Player::setPos(int pos) { this->pos = pos; }
void Player::setIsInTims(bool isInTims) { this->isInTims = isInTims; }
void Player::setNumTurnsInTims(int numTurnsInTims) { this->numTurnsInTims = numTurnsInTims; }
void Player::setIsBankrupt(bool isBankrupt) { this->isBankrupt = isBankrupt; }
void Player::setMoney(int money) { this->money = money; }
