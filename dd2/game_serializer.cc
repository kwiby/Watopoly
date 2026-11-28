export module game_serializer;

import game;

import <string>;

using namespace std;

export class GameSerializer {
    static bool isValidSave(const string& fileName);

    public:
        static void save(const Game& game, const string& fileName);
        static void load(Game& game, const string& fileName);
};
