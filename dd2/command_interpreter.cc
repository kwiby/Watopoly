export module command_interpreter;

import <string>;
import <vector>;

using namespace std;

export class CommandInterpreter {
    public:
        struct Command {
            string name;
            vector<string> args;
        };

        enum class InputMode {
            NormalTurn,
            ChoosingTuition,
            InDebt,
            InAuction
        };

    private:
        InputMode mode;

    public:
        // Basic Constructor
        CommandInterpreter();

        // Command Methods
        Command parse();
        void execute(const Command& cmd);

        // Input Mode Methods
        InputMode getMode() const;
        void setMode(InputMode mode);
};
