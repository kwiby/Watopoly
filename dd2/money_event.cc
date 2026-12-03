export module watopoly:money_event;

import :random_event;

using namespace std;

export class MoneyEvent : public RandomEvent {
    int amount; // Positive => the player receives money, negative => the player pays the Bank.

    public:
        // Basic Constructor
        MoneyEvent(int weight, int amount);

        void apply(Player& player, Game& game) override;

        // Getters
        int getAmount() const;
};
