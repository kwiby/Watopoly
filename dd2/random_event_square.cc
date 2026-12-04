export module watopoly:random_event_square;

import :non_property;
import :random_event;
import :cup_event;

import <string>;

using namespace std;

// Template Method Pattern: SLC and Needles Hall follow the same procedure when a player lands
// on them (1% chance of a Roll Up the Rim cup, otherwise draw a card and apply it).
// landOn() fixes that procedure, and the subclasses only decide how a card is drawn.
export class RandomEventSquare : public NonProperty {
    CupEvent cupEvent;

    protected:
        // The step that the subclasses implement.
        virtual RandomEvent& drawEvent(Game& game) = 0;

    public:
        // Basic Constructor
        RandomEventSquare(const string& name, int index);

        // The template method (final: subclasses cannot change the procedure).
        void landOn(Player& player, Game& game) override final;
};
