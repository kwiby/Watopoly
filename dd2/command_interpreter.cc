export module watopoly:command_interpreter;

import <string>;
import <vector>;


using namespace std;

export class Game;
export class Player;

export class CommandInterpreter {
    public:
        enum class InputMode {
            NormalTurn,
            ChoosingTuition,
            InDebt,
            InAuction
        };

        enum class CommandType {
            Roll,
            Next,
            Trade,
            Improve,
            Mortgage,
            Unmortgage,
            Bankrupt,
            Assets,
            All,
            Save,
            Invalid
        };

        struct Command {
            CommandType cmdType = CommandType::Invalid; // Defaults to an invalid cmd.
            vector<string> args;
        };

    private:
        InputMode inMode;

    public:
        // Basic Constructor
        CommandInterpreter(InputMode inMode = InputMode::NormalTurn);

        // Command Methods
        Command parse();
        void execute(Game& game, Player& player, const Command& cmd);

        // Getters & Setters
        InputMode getMode() const;
        void setMode(InputMode inMode);
};
