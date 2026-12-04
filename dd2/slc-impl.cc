module watopoly;

using namespace std;

// Basic Constructor
SLC::SLC(int index): NonProperty{"SLC", index} {
    using Kind = MoveEvent::Kind;

    // Weights are out of 24 (Table 2 of the spec).
    events.push_back(make_unique<MoveEvent>(3, Kind::Relative, -3));
    events.push_back(make_unique<MoveEvent>(4, Kind::Relative, -2));
    events.push_back(make_unique<MoveEvent>(4, Kind::Relative, -1));
    events.push_back(make_unique<MoveEvent>(3, Kind::Relative, 1));
    events.push_back(make_unique<MoveEvent>(4, Kind::Relative, 2));
    events.push_back(make_unique<MoveEvent>(4, Kind::Relative, 3));
    events.push_back(make_unique<MoveEvent>(1, Kind::ToTimsLine));
    events.push_back(make_unique<MoveEvent>(1, Kind::ToCollectOSAP));
}

void SLC::landOn(Player& player, Game& game) {
    if (rollForTimsCup(game)) {
        cupEvent.apply(player, game);
        return;
    }

    pickRandomEvent(events, game.getRng()).apply(player, game);
}
