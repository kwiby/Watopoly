module watopoly;

import <iostream>;

using namespace std;

// Basic Constructor
MoveEvent::MoveEvent(int weight, Kind kind, int steps): RandomEvent{weight}, kind{kind}, steps{steps} {}

void MoveEvent::apply(Player& player, Game& game) {
    Board& board = game.getBoard();

    switch (kind) {
        case Kind::Relative: {
            const Square* target = board.squareAt(player.getPos() + steps);

            cout << player.getName() << " moves " << (steps >= 0 ? "forward " : "back ")
                 << (steps >= 0 ? steps : -steps) << " to " << target->getName() << "." << endl;

            game.moveAndResolve(player, steps);
            break;
        }
        case Kind::ToTimsLine:
            cout << player.getName() << " is sent to the DC Tims Line!" << endl;
            game.sendToTims(player);
            break;
        case Kind::ToCollectOSAP: {
            int stepsToOSAP = (Board::NUM_SQUARES - player.getPos()) % Board::NUM_SQUARES;
            if (stepsToOSAP == 0) stepsToOSAP = Board::NUM_SQUARES;

            cout << player.getName() << " advances " << stepsToOSAP << " to Collect OSAP." << endl;
            game.moveAndResolve(player, stepsToOSAP); // Moving forward onto Collect OSAP collects the salary.
            break;
        }
    }
}

// Getters
MoveEvent::Kind MoveEvent::getKind() const {
    return kind;
}

int MoveEvent::getSteps() const {
    return steps;
}
