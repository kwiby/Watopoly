export module tims_cup_pool;

using namespace std;

// Counts the Roll Up the Rim cups owned by all players combined (at most MAX_CUPS).
export class TimsCupPool {
    int count;

    public:
        static const int MAX_CUPS = 4;

        // Basic Constructor
        TimsCupPool();

        // Cup Methods
        bool tryAward(); // false => no cup is available.
        void destroy(int numCups); // When a cup is used, or a bankrupt player's cups are destroyed.

        // Getters & Setters
        int getCount() const;
        bool isAvailable() const;
        void setCount(int count); // Used when loading a saved game.
};
