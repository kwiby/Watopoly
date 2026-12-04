module watopoly;

import <iostream>;

using namespace std;

// Basic Constructor
CollectOSAP::CollectOSAP(int index, int salary): NonProperty{"COLLECT OSAP", index}, salary{salary} {}

void CollectOSAP::landOn(Player& player, Game& game) {}

void CollectOSAP::collect(Player& player) {
    player.receive(salary);
    cout << player.getName() << " collected $" << salary << " from OSAP." << endl;
}

// Getters
int CollectOSAP::getSalary() const {
    return salary;
}
