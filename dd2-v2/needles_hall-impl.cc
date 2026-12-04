module watopoly;

using namespace std;

// Basic Constructor
NeedlesHall::NeedlesHall(int index): RandomEventSquare{"NEEDLES HALL", index} {
    // Weights are out of 18 (Table 3 of the spec).
    events.push_back(make_unique<MoneyEvent>(1, -200));
    events.push_back(make_unique<MoneyEvent>(2, -100));
    events.push_back(make_unique<MoneyEvent>(3, -50));
    events.push_back(make_unique<MoneyEvent>(6, 25));
    events.push_back(make_unique<MoneyEvent>(3, 50));
    events.push_back(make_unique<MoneyEvent>(2, 100));
    events.push_back(make_unique<MoneyEvent>(1, 200));
}

RandomEvent& NeedlesHall::drawEvent(Game& game) {
    return pickRandomEvent(events, game.getRng());
}
