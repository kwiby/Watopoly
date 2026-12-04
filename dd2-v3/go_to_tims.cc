export module watopoly:go_to_tims;

import :non_property;

using namespace std;

export class GoToTims : public NonProperty {
    public:
        // Basic Constructor
        explicit GoToTims(int index);

        void landOn(Player& player, Game& game) override;
};
