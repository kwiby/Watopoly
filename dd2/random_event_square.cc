export module watopoly:random_event_square;

import <string>;

import :non_property;
import :random_event;
import :cup_event;

using namespace std;

export class Player;
export class Game;

// Shared behaviour for SLC and Needles Hall (Template Method).
export class RandomEventSquare : public NonProperty {
    CupEvent cupEvent;

    virtual RandomEvent& drawEvent(Game& game) = 0;

    public:
        RandomEventSquare(const string& name, int index);

        void landOn(Player& player, Game& game) override;
};
