module config;

using namespace std;

// Basic Constructor
Config::Config(const string& loadFile, bool isTesting, unsigned seed):
    loadFile{loadFile},
    isTesting{isTesting},
    seed{seed}
{}

// Getters
const string& Config::getLoadFile() const {
    return loadFile;
}

bool Config::getIsTesting() const {
    return isTesting;
}
unsigned Config::getSeed() const {
    return seed;
}
