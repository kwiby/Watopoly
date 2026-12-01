export module watopoly:text_display;

import observer;
import :board;

import <iostream>;
import <string>;
import <array>;
import <vector>;

using namespace std;

export class TextDisplay : public Observer {
    static const int CELL_WIDTH = 7; // Not including the '|' borders.
    static const int CELL_HEIGHT = 5;
    static const int SIDE_LENGTH = 11; // Including the corners.
    static const int MIDDLE_WIDTH = (SIDE_LENGTH - 2) * (CELL_WIDTH + 1) - 1;
    static const int BOARD_WIDTH = SIDE_LENGTH * (CELL_WIDTH + 1) + 1;

    Board* board; // Non-owning.
    ostream& out;

    // Helper Functions
    array<string, CELL_HEIGHT> drawCell(int index) const;
    string drawMiddle(int line) const; // line: 0 - 44
    string playersAt(int index) const;

    public:
        // Basic Constructor
        explicit TextDisplay(Board* board, ostream& out = cout);

        // Observer Methods
        void update() override;

        // Display Methods
        void print(ostream& os) const;
};

export ostream& operator<<(ostream& os, const TextDisplay& display);
