export module watopoly:needles_hall;

import :non_property;
import :random_event;
import :cup_event;

import <vector>;
import <memory>;

using namespace std;

export class NeedlesHall : public NonProperty {
    vector<unique_ptr<RandomEvent>> events; // MoneyEvents.
    CupEvent cupEvent;

    public:
        // Basic Constructor
        explicit NeedlesHall(int index);

        void landOn(Player& player, Game& game) override;
};
