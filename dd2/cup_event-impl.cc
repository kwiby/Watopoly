module watopoly;

import <iostream>;

using namespace std;

// Basic Constructor (the weight is unused, see rollForTimsCup())
CupEvent::CupEvent(): RandomEvent{0} {}

void CupEvent::apply(Player& player, Game& game) {
    player.addTimsCup();
    cout << player.getName() << " won a Roll Up the Rim cup! (Can be used to leave the DC Tims Line for free.)" << endl;
}
