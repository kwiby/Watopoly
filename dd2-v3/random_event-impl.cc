module watopoly;

import <random>;
import tims_cup_pool;


using namespace std;

// Basic Constructor
RandomEvent::RandomEvent(int weight): weight{weight} {}

// Getters
int RandomEvent::getWeight() const {
    return weight;
}

// Helper Functions
RandomEvent& pickRandomEvent(const vector<unique_ptr<RandomEvent>>& events, default_random_engine& rng) {
    int totalWeight = 0;
    for (const auto& event : events) totalWeight += event->getWeight();

    uniform_int_distribution<int> dist{1, totalWeight};
    int pick = dist(rng);

    for (const auto& event : events) {
        pick -= event->getWeight();
        if (pick <= 0) return *event;
    }

    return *events.back(); // Should never be reached.
}

bool rollForTimsCup(Game& game) {
    TimsCupPool& pool = game.getTimsCupPool();
    if (!pool.isAvailable()) return false;

    uniform_int_distribution<int> dist{1, 100};
    if (dist(game.getRng()) != 1) return false;

    return pool.tryAward();
}
