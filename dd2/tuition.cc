export module watopoly:tuition;

import :non_property;

using namespace std;

export class Tuition : public NonProperty {
    int flatFee;
    double percent;

    bool askChoosesFlatFee(Player& player) const; // true => flat fee, false => percentage.

    public:
        // Basic Constructor
        explicit Tuition(int index, int flatFee = 300, double percent = 0.1);

        void landOn(Player& player, Game& game) override;

        // Getters
        int getFlatFee() const;
        int getPercentFee(const Player& player) const;
};
