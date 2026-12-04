export module watopoly:game;

import config;
import command_interpreter;
import :board;
import dice;
import :bank;
import tims_cup_pool;
import :player;
import payee;

import <memory>;
import <vector>;
import <random>;
import <utility>;
import <string>;

using namespace std;

export class Game {
    friend class GameSerializer;
    friend class CommandInterpreter;

    Config config;
    default_random_engine rng;

    unique_ptr<Board> board;
    unique_ptr<Dice> dice;
    unique_ptr<Bank> bank;
    unique_ptr<TimsCupPool> timsCupPool;

    vector<unique_ptr<Player>> players; // Owns all players (MUST be 2 - 6 players).
    Player* curPlayer; // Does NOT own the current player.

    int doublesCount; // Keeps track of the # of consecutive doubles rolled for the current player.
    int lastRoll; // The value of the last roll by a player (-1 => Not set yet).
    bool canRoll;

    // Helper Functions
    void resolveRoll(const pair<int, int>& roll);
    void setup(); // Only used in run() for initial game setup.
    void handleRoll();
    void removeBankruptPlayers();
    void resolveTimsRoll(const pair<int, int>& roll);

    public:
        // Basic Constructor
        explicit Game(const Config& config);

        // Game State Methods
        int getLastRoll() const;
        bool isGameOver() const;

        // Game Flow Methods
        void run();
        void nextTurn();

        // Movement Methods
        void sendToTims(Player& player);
        void moveAndResolve(Player& player, int numSquares);

        // Financial Methods
        void handleBankruptcy(Player& player, Payee& payee);
        void transferAssets(Player& player, Payee& payee);
        bool charge(Player& player, Payee& payee, int amount);

        // Getters
        bool getCanRoll() const;
};

export class GameSerializer {
    public:
        static void save(const Game& game, const string& file);
        static void load(Game& game, const string& file);
};
