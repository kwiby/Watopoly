module watopoly;

import :command_interpreter;
import :game;
import :player;
import :game_serializer;

import <iostream>;
import <sstream>;
import <string>;
import <stdexcept>;

using namespace std;

// Basic Constructor
CommandInterpreter::CommandInterpreter(InputMode inMode): inMode{inMode} {}

// Command Methods
CommandInterpreter::Command CommandInterpreter::parse() {
    Command cmd;

    string line;
    getline(cin, line);

    istringstream iss{line};

    string cmdName;
    iss >> cmdName;

    // Convert the command name to all lowercase
    for (char& c : cmdName) {
        if (c >= 'A' && c <= 'Z') {
            c += 'a' - 'A';
        }
    }

    // Convert command name to CommandType enum value
    if (cmdName == "roll") {
        cmd.cmdType = CommandType::Roll;
    } else if (cmdName == "next") {
        cmd.cmdType = CommandType::Next;
    } else if (cmdName == "trade") {
        cmd.cmdType = CommandType::Trade;
    } else if (cmdName == "improve") {
        cmd.cmdType = CommandType::Improve;
    } else if (cmdName == "mortgage") {
        cmd.cmdType = CommandType::Mortgage;
    } else if (cmdName == "unmortgage") {
        cmd.cmdType = CommandType::Unmortgage;
    } else if (cmdName == "bankrupt") {
        cmd.cmdType = CommandType::Bankrupt;
    } else if (cmdName == "assets") {
        cmd.cmdType = CommandType::Assets;
    } else if (cmdName == "all") {
        cmd.cmdType = CommandType::All;
    } else if (cmdName == "save") {
        cmd.cmdType = CommandType::Save;
    } // If the user misspelled or typed an unrecognized command, then cmd.cmdType == CommandType::Invalid.

    // Extract arguments
    string arg;
    while (iss >> arg) {
        cmd.args.push_back(arg);
    }

    return cmd;
}

void CommandInterpreter::execute(Game& game, Player& player, const Command& cmd) {
    // Restrict available cmds based on input mode
    if (inMode == InputMode::InDebt) {
        switch (cmd.cmdType) {
            case CommandType::Mortgage:
            case CommandType::Improve:
            case CommandType::Trade:
            case CommandType::Assets:
            case CommandType::All:
                break;
            default:
                cout << "Invalid command while in debt!" << endl;
                return;
        }
    }

    switch (cmd.cmdType) {
        case CommandType::Roll:
            game.handleRoll(cmd.args);
            break;
        case CommandType::Next:
            if (!cmd.args.empty()) {
                cout << "Usage: next" << endl;
            } else if (game.getCanRoll()) {
                cout << "You can still roll!" << endl;
            } else {
                game.nextTurn();
            }

            break;
        case CommandType::Trade:
            if (cmd.args.size() != 3) {
                cout << "Usage: trade <name> <give> <receive>" << endl;
            } else {
                game.tradeProperty(player, cmd.args);
            }

            break;
        case CommandType::Improve:
            if (cmd.args.size() != 2) {
                cout << "Usage: improve <property> buy/sell" << endl;
            } else if (cmd.args[1] != "buy" && cmd.args[1] != "sell") {
                cout << "You must buy or sell!" << endl;
            } else if (inMode == InputMode::InDebt && cmd.args[1] != "sell") {
                cout << "You can't buy improvements while in debt!" << endl;
            } else {
                game.improveProperty(player, cmd.args[0], cmd.args[1]);
            }

            break;
        case CommandType::Mortgage:
            if (cmd.args.size() != 1) {
                cout << "Usage: mortgage <property>" << endl;
            } else {
                game.mortgageProperty(player, cmd.args[0]);
            }

            break;
        case CommandType::Unmortgage:
            if (cmd.args.size() != 1) {
                cout << "Usage: unmortgage <property>" << endl;
            } else {
                game.unmortgageProperty(player, cmd.args[0]);
            }

            break;
        case CommandType::Bankrupt:
            cout << "You're not currently in debt!" << endl;
            break;
        case CommandType::Assets:
            if (!cmd.args.empty()) {
                cout << "Usage: assets" << endl;
            } else {
                game.printAssets(player);
            }

            break;
        case CommandType::All:
            if (!cmd.args.empty()) {
                cout << "Usage: all" << endl;
            } else {
                game.printAllAssets();
            }

            break;
        case CommandType::Save:
            if (cmd.args.size() != 1) {
                cout << "Usage: save <file>" << endl;
            } else {
                try {
                    GameSerializer::save(game, cmd.args[0]);
                    cout << "Game saved!" << endl;
                } catch (const runtime_error& e) {
                    cout << e.what() << endl;
                }
            }

            break;
        case CommandType::Invalid:
            cout << "{!}  Invalid command! Please try again.  {!}" << endl;
            break;
    }
}

// Getters & Setters
CommandInterpreter::InputMode CommandInterpreter::getMode() const {
    return inMode;
}

void CommandInterpreter::setMode(InputMode inMode) {
    this->inMode = inMode;
}
