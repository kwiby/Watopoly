export module watopoly:game;

import <memory>;
import <vector>;
import <random>;
import <utility>;
import <string>;
import config;
import :command_interpreter;
import :board;
import :text_display;
import dice;
import :bank;
import tims_cup_pool;
import :player;
import payee;


using namespace std;

export class Game
{
    friend class GameSerializer;
    friend class CommandInterpreter;

    Config config;
    default_random_engine rng;

    unique_ptr<Board> board;
    unique_ptr<Dice> dice;
    unique_ptr<Bank> bank;
    unique_ptr<TimsCupPool> timsCupPool;
    unique_ptr<TextDisplay> display; // Observer of the board (redraws it on board->notifyObservers()).

    vector<unique_ptr<Player>> players; // Owns all players (MUST be 2 - 6 players).
    Player *curPlayer;                  // Does NOT own the current player.

    int doublesCount; // Keeps track of the # of consecutive doubles rolled for the current player.
    int lastRoll;     // The value of the last roll by a player (-1 => Not set yet).
    bool canRoll;

    // Helper Functions
    void resolveRoll(const pair<int, int> &roll);
    void setup(); // Only used in run() for initial game setup.
    void handleRoll(const vector<string> &args);
    void removeBankruptPlayers();
    bool leaveTims(Player& player, bool useCup);
    bool chooseTimsOption(); // Asks a player in the DC Tims Line: roll, pay, or cup. false => stop the roll.
    void resolveTimsRoll(const pair<int, int> &roll);

    int liquidationValue(const Player &player) const; // Money the player could raise by selling / mortgaging everything.

public:
    // Basic Constructor
    explicit Game(const Config &config);

    // Game State Methods
    int getLastRoll() const;
    bool isGameOver() const;

    // Getters (used by the squares)
    Board &getBoard();
    Bank &getBank(); // Passed as the Payee to charge().
    TimsCupPool &getTimsCupPool();
    default_random_engine &getRng(); // SLC / Needles Hall randomness (same engine as Dice).

    // Game Flow Methods
    void run();
    void nextTurn();

    // Movement Methods
    void sendToTims(Player &player);
    void moveAndResolve(Player &player, int numSquares);

    // Financial Methods
    void handleBankruptcy(Player &player, Payee &payee);
    void transferAssets(Player &player, Payee &payee);

    bool charge(Player &player, Payee &payee, int amount);
    void chargeBank(Player &player, int amount);

    // Property Methods (used by the Property classes and the property commands)
    bool offerPurchase(Player &player, Property &property); // Returns true if the player bought it.
    void auctionProperty(Property &property);               // Auctions it among all players still in the game.
    Player *findPlayer(const string &name) const;           // nullptr => no player with that name.
    Property *findProperty(const string &name) const;       // nullptr => not an ownable building.

    // Receiving a mortgaged property: pay 10% to the bank, then offer to unmortgage for 50%.
    void receiveMortgaged(Player &newOwner, Property &property);

    // Property commands (each prints a message and returns true if it worked).
    bool mortgageProperty(Player &player, const string &name);
    bool unmortgageProperty(Player &player, const string &name);
    bool improveProperty(Player &player, const string &name, const string &action); // "buy" or "sell"
    void tradeProperty(Player &player, const vector<string> &args);                 // <name> <give> <receive>

    // assets / all commands
    void printAssets(const Player &player) const;
    void printAllAssets() const;

    // Getters
    bool getCanRoll() const;

};

export class GameSerializer
{
public:
    static void save(const Game &game, const string &file);
    static void load(Game &game, const string &file);
};
