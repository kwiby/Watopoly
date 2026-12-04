export module watopoly:slc;

import :random_event_square;
import :random_event;

import <vector>;
import <memory>;

using namespace std;

export class SLC : public RandomEventSquare {
    vector<unique_ptr<RandomEvent>> events; // MoveEvents.

    protected:
        RandomEvent& drawEvent(Game& game) override;

    public:
        // Basic Constructor
        explicit SLC(int index);
};
