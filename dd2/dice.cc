export module dice;

import <utility>;
import <random>;

using namespace std;

export class Dice {
    default_random_engine& rng;
    bool isInTestMode;

    int die1;
    int die2;

    public:
        Dice(default_random_engine& rng, bool isInTestMode = false);

        pair<int, int> roll(); // Random rolls.
        pair<int, int> roll(int die1, int die2); // For testing rolls.

        bool isDoubles() const; // Checks if both die values are the same.
};
