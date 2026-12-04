export module watopoly:dc_tims_line;

import :non_property;

using namespace std;

// The turn logic (rolling doubles, the 3rd-turn rule) belongs to Game, which uses the leaving methods below.
export class DCTimsLine : public NonProperty {
    int fee;

    public:
        // Basic Constructor
        explicit DCTimsLine(int index, int fee = 50);

        // Does nothing ("just visiting").
        void landOn(Player& player, Game& game) override;

        // Leaving Methods
        void payToLeave(Player& player, Game& game);
        bool useCupToLeave(Player& player, Game& game); // false => no cups, or not in the line.
        static void release(Player& player); // e.g. after rolling doubles.

        // Getters
        int getFee() const;
};
