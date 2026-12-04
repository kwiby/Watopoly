export module watopoly:slc;

import <vector>;
import <memory>;
import :random_event_square;
import :random_event;


using namespace std;

export class SLC : public RandomEventSquare {
    vector<unique_ptr<RandomEvent>> events; // MoveEvents.

    protected:
        RandomEvent& drawEvent(Game& game) override;

    public:
        // Basic Constructor
        explicit SLC(int index);
};
