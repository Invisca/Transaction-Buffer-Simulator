#include "InstructionParser.h"

#include <cctype>
#include <sstream>
#include <stdexcept>

namespace {
std::string removeComment(const std::string& line) {
    std::size_t commentStart = line.find('#');
    if (commentStart == std::string::npos) {
        return line;
    }

    return line.substr(0, commentStart);
}

bool hasText(const std::string& line) {
    for (char ch : line) {
        if (!std::isspace(static_cast<unsigned char>(ch))) {
            return true;
        }
    }

    return false;
}

bool hasExtraText(std::istringstream& input) {
    std::string extra;
    return static_cast<bool>(input >> extra);
}
}

Instruction InstructionParser::parseLine(const std::string& line) {
    std::istringstream input(removeComment(line));
    std::string operation;

    input >> operation;

    if (operation == "MOV") {
        std::string registerName;
        int value = 0;

        if (!(input >> registerName >> value)) {
            throw std::invalid_argument("Bad MOV instruction: " + line);
        }

        if (hasExtraText(input)) {
            throw std::invalid_argument("Too many values in MOV instruction: " + line);
        }

        return Instruction::move(registerName, value);
    }

    if (operation == "STORE") {
        std::string registerName;
        int address = 0;

        // Older first pass used STORE address value, but the trace language
        // should store the current value from a register instead.
        // int value = 0;
        // if (input >> address >> value) {
        //     return Instruction::store(address, value);
        // }

        if (!(input >> registerName >> address)) {
            throw std::invalid_argument("Bad STORE instruction: " + line);
        }

        if (hasExtraText(input)) {
            throw std::invalid_argument("Too many values in STORE instruction: " + line);
        }

        // RegisterFile validates the register name during execution.
        return Instruction::store(registerName, address);
    }

    if (operation == "LOAD") {
        std::string registerName;
        int address = 0;

        if (!(input >> registerName >> address)) {
            throw std::invalid_argument("Bad LOAD instruction: " + line);
        }

        if (hasExtraText(input)) {
            throw std::invalid_argument("Too many values in LOAD instruction: " + line);
        }

        // RegisterFile validates the register name during execution.
        return Instruction::load(registerName, address);
    }

    if (operation == "COMMIT") {
        if (hasExtraText(input)) {
            throw std::invalid_argument("COMMIT does not take operands: " + line);
        }

        return Instruction::commit();
    }

    throw std::invalid_argument("Unknown instruction: " + line);
}

std::vector<Instruction> InstructionParser::parseLines(const std::vector<std::string>& lines) {
    std::vector<Instruction> program;

    for (std::size_t i = 0; i < lines.size(); ++i) {
        const std::string& line = lines[i];

        if (hasText(removeComment(line))) {
            try {
                program.push_back(parseLine(line));
            } catch (const std::invalid_argument& error) {
                std::ostringstream message;
                message << "Line " << (i + 1) << ": " << error.what();
                throw std::invalid_argument(message.str());
            }
        }
    }

    return program;
}
