export module watopoly:goose_nesting;

import :non_property;

using namespace std;

export class GooseNesting : public NonProperty {
    public:
        // Basic Constructor
        explicit GooseNesting(int index);

        void landOn(Player& player, Game& game) override;
};
