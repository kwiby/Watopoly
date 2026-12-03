export module watopoly:coop_fee;

import :non_property;

using namespace std;

export class CoopFee : public NonProperty {
    int fee;

    public:
        // Basic Constructor
        explicit CoopFee(int index, int fee = 150);

        void landOn(Player& player, Game& game) override;

        // Getters
        int getFee() const;
};
