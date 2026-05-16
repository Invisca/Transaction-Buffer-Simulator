#ifndef INSTRUCTION_H
#define INSTRUCTION_H

#include <string>

enum class InstructionType {
    Move,
    Store,
    Load,
    Commit
};

class Instruction {
public:
    static Instruction move(const std::string& reg, int value);
    static Instruction store(const std::string& reg, int address);
    static Instruction load(const std::string& reg, int address);
    static Instruction commit();

    InstructionType getType() const;
    int getAddress() const;
    int getValue() const;
    const std::string& getRegisterName() const;
    std::string toString() const;

private:
    Instruction(InstructionType type, int address, int value, const std::string& reg);

    InstructionType type;
    int address;
    int value;
    std::string registerName;
};

#endif
