module watopoly;

import <iostream>;

using namespace std;

// Basic Constructor
MoneyEvent::MoneyEvent(int weight, int amount): RandomEvent{weight}, amount{amount} {}

void MoneyEvent::apply(Player& player, Game& game) {
    if (amount >= 0) {
        cout << player.getName() << " receives $" << amount << "." << endl;
        player.receive(amount);
    } else {
        cout << player.getName() << " must pay $" << -amount << "." << endl;
        game.charge(player, game.getBank(), -amount);
    }
}

// Getters
int MoneyEvent::getAmount() const {
    return amount;
}
