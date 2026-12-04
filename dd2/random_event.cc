export module watopoly:random_event;

import <vector>;
import <memory>;
import <random>;

using namespace std;

// Defined in :player and :game.
export class Player;
export class Game;

// One possible outcome of landing on SLC or Needles Hall. weight = relative likelihood of being chosen.
export class RandomEvent {
    int weight;

    public:
        // Basic Constructor & Destructor
        explicit RandomEvent(int weight);
        virtual ~RandomEvent() = default;

        virtual void apply(Player& player, Game& game) = 0;

        // Getters
        int getWeight() const;
};

// Helper Functions shared by SLC and NeedlesHall

// Each event's chance is proportional to its weight.
export RandomEvent& pickRandomEvent(const vector<unique_ptr<RandomEvent>>& events, default_random_engine& rng);

// 1% chance of winning a cup (0% if MAX_CUPS cups are active). true => a cup was won.
export bool rollForTimsCup(Game& game);
