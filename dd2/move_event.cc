export module watopoly:move_event;

import :random_event;

using namespace std;

export class MoveEvent : public RandomEvent {
    public:
        enum class Kind {
            Relative, // Move steps squares (negative => backwards).
            ToTimsLine,
            ToCollectOSAP
        };

    private:
        Kind kind;
        int steps; // Only used when kind == Kind::Relative.

    public:
        // Basic Constructor
        MoveEvent(int weight, Kind kind, int steps = 0);

        void apply(Player& player, Game& game) override;

        // Getters
        Kind getKind() const;
        int getSteps() const;
};
