export module watopoly:cup_event;

import :random_event;

using namespace std;

// The cup must already be activated in the TimsCupPool (by rollForTimsCup()) before apply() is called.
export class CupEvent : public RandomEvent {
    public:
        // Basic Constructor
        CupEvent();

        void apply(Player& player, Game& game) override;
};
