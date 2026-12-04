module watopoly;

import :property;

import <memory>;
import <sstream>;
import <fstream>;
import <stdexcept>;

using namespace std;

void GameSerializer::save(const Game& game, const string& file) {
    ofstream ofs{file};
    if (!ofs) throw runtime_error{"Could not open save file!"};

    // Save players
    int numPlayers = game.players.size();
    int curIdx = 0;
    ofs << numPlayers << endl;

    // Find current player's index
    for (int i = 0; i < numPlayers; i++) {
        if (game.players[i].get() == game.curPlayer) {
            curIdx = i;
            break;
        }
    }
    
    // Save players in turn order, starting with the current player
    for (int i = 0; i < numPlayers; i++) {
        const Player* player = game.players[(curIdx + i) % numPlayers].get();

        ofs << player->getName() << " "
            << player->getPiece() << " "
            << player->getNumTimsCups() << " "
            << player->getMoney() << " "
            << player->getPos();

        if (player->getPos() == 10) { // Checks if the player is on the DC Tims Line square.
            ofs << " " << (player->getIsInTims() ? 1 : 0);

            if (player->getIsInTims()) {
                ofs << " " << player->getNumTurnsInTims();
            }
        }

        ofs << endl;
    }

    // Save properties
    for (const Property* property : game.board->getProperties()) { // TODO Make sure that properties are ordered properly
        ofs << property->getName() << " ";

        if (property->getOwner() == nullptr) { // nullptr => Owned by bank (no player has purchased).
            ofs << "BANK";
        } else {
            ofs << property->getOwner()->getName();
        }

        ofs << " " << (property->isMortgaged() ? -1 : property->getImprovements()) << endl;
    }

    if (!ofs) throw runtime_error{"Failed to write save file!"};
}

void GameSerializer::load(Game& game, const string& file) {
    ifstream ifs{file};
    if (!ifs) throw runtime_error{"Could not open save file!"};

    // TODO
}
