#ifndef INSTRUCTION_PARSER_H
#define INSTRUCTION_PARSER_H

#include <string>
#include <vector>

#include "Instruction.h"

class InstructionParser {
public:
    static Instruction parseLine(const std::string& line);
    static std::vector<Instruction> parseLines(const std::vector<std::string>& lines);
};

#endif
