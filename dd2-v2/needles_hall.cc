export module watopoly:needles_hall;

import <vector>;
import <memory>;
import :random_event_square;
import :random_event;


using namespace std;

export class NeedlesHall : public RandomEventSquare {
    vector<unique_ptr<RandomEvent>> events; // MoneyEvents.

    protected:
        RandomEvent& drawEvent(Game& game) override;

    public:
        // Basic Constructor
        explicit NeedlesHall(int index);
};
