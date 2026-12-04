module watopoly;

import observer;

using namespace std;

namespace {
    const vector<string> LOGO{
        "#   #  ##  #####  ###  ###   ###  #     #   #",
        "#   # #  #   #   #   # #  # #   # #      # # ",
        "# # # ####   #   #   # ###  #   # #       #  ",
        "# # # #  #   #   #   # #    #   # #       #  ",
        "##### #  #   #    ###  #     ###  #####   #  "
    };

    const int LOGO_TOP = 18; // Line of the middle area where the logo box starts.

    // Pads (or truncates) s so that it is exactly width characters long.
    string fit(const string& s, int width) {
        if (static_cast<int>(s.size()) >= width) return s.substr(0, width);
        return s + string(width - s.size(), ' ');
    }

    // Splits name into at most 2 lines at spaces, e.g. "GO TO TIMS" => {"GO TO", "TIMS"}.
    array<string, 2> wrapName(const string& name, int width) {
        array<string, 2> lines;
        int line = 0;
        string word;

        auto addWord = [&](const string& w) {
            if (w.empty()) return;

            string candidate = lines[line].empty() ? w : lines[line] + " " + w;
            if (lines[line].empty() || static_cast<int>(candidate.size()) <= width || line == 1) {
                lines[line] = candidate;
            } else {
                lines[++line] = w;
            }
        };

        for (char c : name) {
            if (c == ' ') {
                addWord(word);
                word.clear();
            } else {
                word += c;
            }
        }
        addWord(word);

        return lines;
    }
}

TextDisplay::TextDisplay(Board* board, ostream& out): board{board}, out{out} {}

void TextDisplay::update() {
    print(out);
}

string TextDisplay::playersAt(int index) const {
    string pieces;

    for (const Player* player : board->getPlayers()) {
        if (!player->getIsBankrupt() && player->getPos() == index) {
            pieces += player->getPiece();
        }
    }

    return pieces;
}

array<string, TextDisplay::CELL_HEIGHT> TextDisplay::drawCell(int index) const {
    const Square* square = board->squareAt(index);
    array<string, CELL_HEIGHT> lines;

    if (square->isImprovable()) {
        // Improvements, separator, name.
        lines[0] = string(square->getImprovements(), 'I');
        lines[1] = string(CELL_WIDTH, '-');
        lines[2] = square->getName();
    } else {
        // Name on (at most) the first 2 rows.
        array<string, 2> name = wrapName(square->getName(), CELL_WIDTH);
        lines[0] = name[0];
        lines[1] = name[1];
    }

    lines[3] = playersAt(index);
    lines[4] = string(CELL_WIDTH, '_');

    for (string& line : lines) {
        line = fit(line, CELL_WIDTH);
    }

    return lines;
}

string TextDisplay::drawMiddle(int line) const {
    const int innerWidth = LOGO[0].size() + 2; // + 1 space on each side of the logo.
    const int leftPad = (MIDDLE_WIDTH - innerWidth - 2) / 2;
    const int rightPad = MIDDLE_WIDTH - innerWidth - 2 - leftPad;
    const int logoLine = line - LOGO_TOP;
    const int numLogoLines = LOGO.size();

    if (logoLine == 0) { // Top edge of the box.
        return string(leftPad + 1, ' ') + string(innerWidth, '_') + string(rightPad + 1, ' ');
    }

    if (logoLine == 1) { // Empty line at the top of the box.
        return string(leftPad, ' ') + "|" + string(innerWidth, ' ') + "|" + string(rightPad, ' ');
    }

    if (logoLine >= 2 && logoLine < 2 + numLogoLines) { // The logo itself.
        return string(leftPad, ' ') + "| " + LOGO[logoLine - 2] + " |" + string(rightPad, ' ');
    }

    if (logoLine == 2 + numLogoLines) { // Bottom edge of the box.
        return string(leftPad, ' ') + "|" + string(innerWidth, '_') + "|" + string(rightPad, ' ');
    }

    return string(MIDDLE_WIDTH, ' ');
}

// Display Methods
void TextDisplay::print(ostream& os) const {
    // Top row: 20 -> 30. Left column: 19 -> 11. Right column: 31 -> 39. Bottom row: 10 -> 0.
    os << string(BOARD_WIDTH, '_') << endl;

    // Top row
    vector<array<string, CELL_HEIGHT>> row;
    for (int i = 20; i <= 30; i++) row.push_back(drawCell(i));

    for (int line = 0; line < CELL_HEIGHT; line++) {
        os << '|';
        for (const auto& cell : row) os << cell[line] << '|';
        os << endl;
    }

    // Left and right columns
    const int numSideRows = SIDE_LENGTH - 2;

    for (int r = 0; r < numSideRows; r++) {
        array<string, CELL_HEIGHT> left = drawCell(19 - r);
        array<string, CELL_HEIGHT> right = drawCell(31 + r);

        for (int line = 0; line < CELL_HEIGHT; line++) {
            bool isLastLine = (r == numSideRows - 1 && line == CELL_HEIGHT - 1);
            string middle = isLastLine ? string(MIDDLE_WIDTH, '_') : drawMiddle(r * CELL_HEIGHT + line);

            os << '|' << left[line] << '|' << middle << '|' << right[line] << '|' << endl;
        }
    }

    // Bottom row
    row.clear();
    for (int i = 10; i >= 0; i--) row.push_back(drawCell(i));

    for (int line = 0; line < CELL_HEIGHT; line++) {
        os << '|';
        for (const auto& cell : row) os << cell[line] << '|';
        os << endl;
    }
}

ostream& operator<<(ostream& os, const TextDisplay& display) {
    display.print(os);
    return os;
}
