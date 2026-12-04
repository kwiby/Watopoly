module watopoly;

using namespace std;

// Basic Constructor
NeedlesHall::NeedlesHall(int index): NonProperty{"NEEDLES HALL", index} {
    // Weights are out of 18 (Table 3 of the spec).
    events.push_back(make_unique<MoneyEvent>(1, -200));
    events.push_back(make_unique<MoneyEvent>(2, -100));
    events.push_back(make_unique<MoneyEvent>(3, -50));
    events.push_back(make_unique<MoneyEvent>(6, 25));
    events.push_back(make_unique<MoneyEvent>(3, 50));
    events.push_back(make_unique<MoneyEvent>(2, 100));
    events.push_back(make_unique<MoneyEvent>(1, 200));
}

void NeedlesHall::landOn(Player& player, Game& game) {
    if (rollForTimsCup(game)) {
        cupEvent.apply(player, game);
        return;
    }

    pickRandomEvent(events, game.getRng()).apply(player, game);
}
