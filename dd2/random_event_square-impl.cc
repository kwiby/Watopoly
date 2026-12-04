module watopoly;

using namespace std;

// Basic Constructor
RandomEventSquare::RandomEventSquare(const string& name, int index): NonProperty{name, index} {}

void RandomEventSquare::landOn(Player& player, Game& game) {
    if (rollForTimsCup(game)) {
        cupEvent.apply(player, game);
        return;
    }

    drawEvent(game).apply(player, game);
}
