export module watopoly:slc;

import :non_property;
import :random_event;
import :cup_event;

import <vector>;
import <memory>;

using namespace std;

export class SLC : public NonProperty {
    vector<unique_ptr<RandomEvent>> events; // MoveEvents.
    CupEvent cupEvent;

    public:
        // Basic Constructor
        explicit SLC(int index);

        void landOn(Player& player, Game& game) override;
};
