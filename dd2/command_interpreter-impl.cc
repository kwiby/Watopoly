module command_interpreter;

import <iostream>;
import <sstream>;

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

void CommandInterpreter::execute(const Command& cmd) {
    switch (cmd.cmdType) {
        case CommandType::Roll:
            // TODO
            break;
        case CommandType::Next:
            // TODO
            break;
        case CommandType::Trade:
            // TODO
            break;
        case CommandType::Improve:
            // TODO
            break;
        case CommandType::Mortgage:
            // TODO
            break;
        case CommandType::Unmortgage:
            // TODO
            break;
        case CommandType::Bankrupt:
            // TODO
            break;
        case CommandType::Assets:
            // TODO
            break;
        case CommandType::All:
            // TODO
            break;
        case CommandType::Save:
            // TODO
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
