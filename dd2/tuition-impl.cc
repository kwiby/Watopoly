module watopoly;

import <iostream>;
import <string>;

using namespace std;

// Basic Constructor
Tuition::Tuition(int index, int flatFee, double percent):
    NonProperty{"TUITION", index},
    flatFee{flatFee},
    percent{percent}
{}

bool Tuition::askChoosesFlatFee(Player& player) const {
    int percentDisplay = static_cast<int>(percent * 100);

    while (true) {
        cout << player.getName() << ", choose how to pay tuition:" << endl
             << "  1) $" << flatFee << endl
             << "  2) " << percentDisplay << "% of your total worth" << endl
             << "Enter 1 or 2: ";

        string choice;
        if (!(cin >> choice)) { // No more input => flat fee (avoids an infinite loop).
            cout << endl;
            return true;
        }

        string rest;
        getline(cin, rest); // Discard the rest of the line.

        if (choice == "1") return true;
        if (choice == "2") return false;

        cout << "Invalid choice! Please try again." << endl;
    }
}

void Tuition::landOn(Player& player, Game& game) {
    int amount = askChoosesFlatFee(player) ? getFlatFee() : getPercentFee(player);

    cout << player.getName() << " pays $" << amount << " in tuition." << endl;
    game.charge(player, game.getBank(), amount);
}

// Getters
int Tuition::getFlatFee() const {
    return flatFee;
}

int Tuition::getPercentFee(const Player& player) const {
    return static_cast<int>(player.getNetWorth() * percent);
}
