module watopoly;

import <memory>;
import <fstream>;
import <stdexcept>;
import <string>;
import <vector>;
import :property;
import :academic_building;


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
    for (const Property* property : game.board->getProperties()) {
        ofs << property->getName() << " ";

        if (property->getOwner() == nullptr) { // nullptr => Owned by bank (no player has purchased).
            ofs << "BANK";
        } else {
            ofs << property->getOwner()->getName();
        }

        if (property->isMortgaged()) {
            ofs << " -1" << endl;
        } else {
            ofs << " " << property->getImprovements() << endl;
        }
    }

    if (!ofs) throw runtime_error{"Failed to write save file!"};
}

void GameSerializer::load(Game& game, const string& file) {
    ifstream ifs{file};
    if (!ifs) throw runtime_error{"Could not open save file!"};

    // Load player data
    int numPlayers;
    if (!(ifs >> numPlayers) || numPlayers < 2 || numPlayers > 6) {
        throw runtime_error{"Invalid number of players!"};
    }

    int totalTimsCups = 0;
    const string validPieces = "GBDPS$LT";
    string usedPieces;

    for (int i = 0; i < numPlayers; i++) {
        string name;
        char piece;
        int money;
        int pos;
        bool isInTims = false;
        int turnsInTims = 0;
        int numTimsCups;

        if (!(ifs >> name >> piece >> numTimsCups >> money >> pos)) {
            throw runtime_error{"Invalid player data!"};
        }

        // Validate player name.
        if (name == "BANK") {
            throw runtime_error{"Can't use BANK as a player name, it's a reserved term!"};
        }

        for (const auto& player : game.players) {
            if (player->getName() == name) {
                throw runtime_error{"Can't have duplicate player name!"};
            }
        }

        // Validate player piece.
        if (validPieces.find(piece) == string::npos) {
            throw runtime_error{"Invalid player piece!"};
        }

        if (usedPieces.find(piece) != string::npos) {
            throw runtime_error{"Can't have duplicate player pieces!"};
        }

        usedPieces += piece;

        // Validate player money.
        if (money < 0) {
            throw runtime_error{"Can't have negative player money!"};
        }

        if (numTimsCups < 0 || numTimsCups > 4) { // 4 => Max Tims Cups.
            throw runtime_error{"Invalid number of Tims Cups!"};
        }
        totalTimsCups += numTimsCups;
        if (totalTimsCups > 4) { // 4 => Max Tims Cups.
            throw runtime_error{"Too many Tims Cups!"};
        }

        if (pos < 0 || pos >= 40 || pos == 30) { // 30 => "Go to DC Tims Line" square.
            throw runtime_error{"Invalid player position!"};
        }

        if (pos == 10) { // 10 => Tims square index.
            if (!(ifs >> isInTims)) {
                throw runtime_error{"Invalid Tims status!"};
            }

            if (isInTims) {
                if (!(ifs >> turnsInTims) || turnsInTims < 0 || turnsInTims > 2) {
                    throw runtime_error{"Invalid Tims turns!"};
                }
            }
        }

        game.players.emplace_back(make_unique<Player>(name, piece, money, pos, isInTims, turnsInTims, numTimsCups));
        game.board->addPlayer(game.players.back().get()); // So the display draws the player.
    }

    game.timsCupPool->setCount(totalTimsCups); // 4 => Max Tims Cups allowed.
    game.curPlayer = game.players.front().get();

    // Load property data
    vector<Property*> properties = game.board->getProperties();
    
    for (Property* property : properties) {
        string name;
        string ownerName;
        int improvements;

        if (!(ifs >> name >> ownerName >> improvements)) {
            throw runtime_error{"Invalid property data!"};
        }

        // Validate property name and order
        if (name != property->getName()) {
            throw runtime_error{"Invalid property name!"};
        }

        // Set property owner
        if (ownerName != "BANK") {
            Player* owner = nullptr;

            for (const auto& player : game.players) {
                if (player->getName() == ownerName) {
                    owner = player.get();
                    break;
                }
            }

            if (owner == nullptr) {
                throw runtime_error{"Invalid property owner!"};
            }

            property->setOwner(owner);
            owner->addProperty(property);
        }

        // Set mortgage/improvements
        auto* academic = dynamic_cast<AcademicBuilding*>(property);

        if (improvements < -1 || improvements > 5) {
            throw runtime_error{"Invalid improvements!"};
        }

        if (ownerName == "BANK" && improvements != 0) {
            throw runtime_error{"Invalid unowned property state!"};
        }

        if (academic == nullptr && improvements != 0 && improvements != -1) {
            throw runtime_error{"Invalid non-academic property state!"};
        }

        if (improvements == -1) {
            property->setMortgaged(true);
        } else {
            property->setMortgaged(false);

            if (academic != nullptr) {
                academic->setImprovements(improvements);
            }
        }
    }

    for (Property* property : properties) {
        auto* academic = dynamic_cast<AcademicBuilding*>(property);

        if (academic && academic->getImprovements() > 0 && !academic->hasMonopoly()) {
            throw runtime_error{"Improved building is not in a monopoly!"};
        }
    }
}
