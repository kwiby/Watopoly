module watopoly;

import <iostream>;

using namespace std;

// Basic Constructor
CoopFee::CoopFee(int index, int fee): NonProperty{"COOP FEE", index}, fee{fee} {}

void CoopFee::landOn(Player& player, Game& game) {
    cout << player.getName() << " landed on Co-op Fee and must pay $" << fee << " to the School." << endl;
    game.charge(player, game.getBank(), fee);
}

// Getters
int CoopFee::getFee() const {
    return fee;
}
