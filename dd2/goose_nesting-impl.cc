module watopoly;

import <iostream>;

using namespace std;

// Basic Constructor
GooseNesting::GooseNesting(int index): NonProperty{"Goose Nesting", index} {}

void GooseNesting::landOn(Player& player, Game& game) {
    cout << player.getName() << " is attacked by a flock of nesting geese! (Nothing else happens.)" << endl;
}
