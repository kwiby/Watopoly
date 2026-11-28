module dice;

import <stdexcept>;

using namespace std;

// Basic Constructor
Dice::Dice(default_random_engine& rng, bool isInTestMode):
    rng{rng},
    isInTestMode{isInTestMode},
    die1{-1}, die2{-1} // -1 => No dice value yet.
{}

// Dice Rolling Methods
pair<int, int> Dice::roll() {
    die1 = (rng() % 6) + 1;
    die2 = (rng() % 6) + 1;

    return {die1, die2};
}

pair<int, int> Dice::roll(int die1, int die2) {
    if (!isInTestMode) throw logic_error{"Testing mode is disabled!"};
    if (die1 < 0 || die2 < 0) throw invalid_argument{"Dice values cannot be negative!"};

    this->die1 = die1;
    this->die2 = die2;

    return {die1, die2};
}

bool Dice::isDoubles() const {
    return die1 >= 0 && die1 == die2;
}
