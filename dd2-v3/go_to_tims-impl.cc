module watopoly;

import <iostream>;

using namespace std;

// Basic Constructor
GoToTims::GoToTims(int index): NonProperty{"GO TO TIMS", index} {}

void GoToTims::landOn(Player& player, Game& game) {
    cout << player.getName() << " is sent to the DC Tims Line!" << endl;
    game.sendToTims(player);
}
