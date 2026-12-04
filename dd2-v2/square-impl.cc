module watopoly;

using namespace std;

// Basic Constructor
Square::Square(const string& name, int index): name{name}, index{index} {}

// Getters
const string& Square::getName() const {
    return name;
}

int Square::getIndex() const {
    return index;
}

// Display Hooks
bool Square::isImprovable() const {
    return false;
}

int Square::getImprovements() const {
    return 0;
}
