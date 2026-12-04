module watopoly;

import <iostream>;
import tims_cup_pool;


using namespace std;

// Basic Constructor
DCTimsLine::DCTimsLine(int index, int fee): NonProperty{"DC Tims Line", index}, fee{fee} {}

void DCTimsLine::landOn(Player& player, Game& game) {
    cout << "(Just visiting.)" << endl;
}

// Leaving Methods
void DCTimsLine::payToLeave(Player& player, Game& game) {
    if (game.charge(player, game.getBank(), fee)) {
        cout << player.getName() << " pays $" << fee << " to leave the DC Tims Line." << endl;
        release(player);
    }
}

bool DCTimsLine::useCupToLeave(Player& player, Game& game) {
    if (!player.useTimsCup()) return false; // Player::useTimsCup() also takes the player out of the line.

    game.getTimsCupPool().destroy(1);
    cout << player.getName() << " used a Roll Up the Rim cup to leave the DC Tims Line." << endl;

    return true;
}

void DCTimsLine::release(Player& player) {
    player.setIsInTims(false);
    player.setNumTurnsInTims(0);
}

// Getters
int DCTimsLine::getFee() const {
    return fee;
}
