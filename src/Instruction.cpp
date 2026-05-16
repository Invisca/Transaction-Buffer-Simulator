#include "Instruction.h"

#include <sstream>

Instruction Instruction::move(const std::string& reg, int value) {
    return Instruction(InstructionType::Move, 0, value, reg);
}

Instruction Instruction::store(const std::string& reg, int address) {
    return Instruction(InstructionType::Store, address, 0, reg);
}

Instruction Instruction::load(const std::string& reg, int address) {
    return Instruction(InstructionType::Load, address, 0, reg);
}

Instruction Instruction::commit() {
    return Instruction(InstructionType::Commit, 0, 0, "");
}

Instruction::Instruction(InstructionType type, int address, int value, const std::string& reg)
    : type(type), address(address), value(value), registerName(reg) {
}

InstructionType Instruction::getType() const {
    return type;
}

int Instruction::getAddress() const {
    return address;
}

int Instruction::getValue() const {
    return value;
}

const std::string& Instruction::getRegisterName() const {
    return registerName;
}

std::string Instruction::toString() const {
    std::ostringstream out;

    if (type == InstructionType::Move) {
        out << "MOV " << registerName << " " << value;
    } else if (type == InstructionType::Store) {
        out << "STORE " << registerName << " " << address;
    } else if (type == InstructionType::Load) {
        out << "LOAD " << registerName << " " << address;
    } else {
        out << "COMMIT";
    }

    return out.str();
}
