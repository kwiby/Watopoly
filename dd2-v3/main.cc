import <iostream>;
import <string>;
import <chrono>;
import <stdexcept>;

import config;
import watopoly;

using namespace std;

int main(int argc, char* argv[]) {
    bool isInTestMode = false;
    string loadFile;
    unsigned seed = chrono::system_clock::now().time_since_epoch().count(); // Default value.

    // Process arguments
    for (int i = 1; i < argc; i++) {
        string arg = argv[i]; // Convert to C++ style string.

        if (arg == "-testing") {
            isInTestMode = true;
        } else if (arg == "-load") {
            if (i + 1 >= argc) {
                cerr << "Error: Missing save file!" << endl;
                return 1;
            }

            loadFile = argv[++i];
        } else if (arg == "-seed") {
            if (i + 1 >= argc) {
                cerr << "Error: Missing seed!" << endl;
                return 1;
            }

            seed = stoul(argv[++i]); // stoul() converts the string to an unsigned long.
        } else {
            cerr << "Error: Unknown argument!" << endl;
            return 1;
        }
    }

    // Run the game
    Config config{loadFile, isInTestMode, seed};
    Game game{config};

    try {
        game.run();
    } catch (const runtime_error& e) { // e.g. the save file given to -load is missing or invalid.
        cerr << "Error: " << e.what() << endl;
        return 1;
    }
}
