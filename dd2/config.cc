export module config;

import <string>;
import <chrono>;

using namespace std;

export class Config {
    string loadFile;
    bool isTesting;
    unsigned seed;

    public:
        // Basic Constructor
        Config(
            const string& loadFile,
            bool isTesting,
            unsigned seed = chrono::system_clock::now().time_since_epoch().count()
        );

        // Getters
        const string& getLoadFile() const;
        bool getIsTesting() const;
        unsigned getSeed() const;
};
