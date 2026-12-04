export module watopoly:collect_osap;

import :non_property;

using namespace std;

export class CollectOSAP : public NonProperty {
    int salary;

    public:
        // Basic Constructor
        explicit CollectOSAP(int index, int salary = 200);

        // Does nothing: the salary is paid by collect(), which Board::movePlayer() calls.
        void landOn(Player& player, Game& game) override;

        void collect(Player& player);

        // Getters
        int getSalary() const;
};
