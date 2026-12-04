module watopoly;

import observer;

import <algorithm>;

using namespace std;

namespace {
    string toUpper(string s) {
        for (char& c : s) {
            if (c >= 'a' && c <= 'z') c -= 'a' - 'A';
        }

        return s;
    }
}

// Basic Constructor
Board::Board() {
    vector<unique_ptr<Property>> properties = createProperties(); // In board order.
    size_t next = 0;

    for (int i = 0; i < NUM_SQUARES; i++) {
        if (next < properties.size() && properties[next]->getIndex() == i) {
            squares.push_back(std::move(properties[next++]));
        } else {
            squares.push_back(createNonProperty(i));
        }
    }
}

// Observer Methods
void Board::attach(Observer* observer) {
    observers.push_back(observer);
}

void Board::notifyObservers() {
    for (Observer* observer : observers) {
        observer->update();
    }
}

// Player Methods
void Board::addPlayer(Player* player) {
    players.push_back(player);
}

void Board::removePlayer(Player* player) {
    erase(players, player);
}

const vector<Player*>& Board::getPlayers() const {
    return players;
}

int Board::movePlayer(Player& player, int numSquares) {
    int oldPos = player.getPos();
    int newPos = ((oldPos + numSquares) % NUM_SQUARES + NUM_SQUARES) % NUM_SQUARES;

    // Once per lap (a testing-mode roll can go around the board several times).
    if (numSquares > 0) {
        int numPasses = (oldPos + numSquares) / NUM_SQUARES;
        CollectOSAP* osap = dynamic_cast<CollectOSAP*>(squares[OSAP_INDEX].get());

        for (int i = 0; i < numPasses && osap; i++) {
            osap->collect(player);
        }
    }

    player.setPos(newPos);
    return newPos;
}

// Square Methods
Square* Board::squareAt(int index) const {
    index = (index % NUM_SQUARES + NUM_SQUARES) % NUM_SQUARES;
    return squares[index].get();
}

Square* Board::getSquare(const string& name) const {
    string target = toUpper(name);

    for (const auto& square : squares) {
        if (toUpper(square->getName()) == target) return square.get();
    }

    return nullptr;
}

vector<Property*> Board::getProperties() const {
    vector<Property*> properties;

    for (const auto& square : squares) {
        if (Property* property = dynamic_cast<Property*>(square.get())) {
            properties.push_back(property);
        }
    }

    return properties;
}
