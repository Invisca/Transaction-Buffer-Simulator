#ifndef SIMULATOR_H
#define SIMULATOR_H

#include <string>
#include <vector>

#include "Instruction.h"
#include "Memory.h"
#include "RegisterFile.h"
#include "TransactionBuffer.h"

struct Statistics {
    int totalCycles = 0;
    int loads = 0;
    int stores = 0;
    int commits = 0;
    int forwardedLoads = 0;
    int memoryLoads = 0;
    int bufferFullEvents = 0;
};

class Simulator {
public:
    explicit Simulator(int bufferCapacity);

    void run(const std::vector<Instruction>& program);
    void printFinalState() const;

private:
    void buildMemoryWatchList(const std::vector<Instruction>& program);
    std::string formatMemoryWatchList() const;
    std::string formatFinalWatchedMemoryState() const;
    void executeMove(const Instruction& instruction, std::string& action);
    void executeStore(const Instruction& instruction, std::string& memoryChanges, std::string& action);
    void executeLoad(const Instruction& instruction, std::string& action);
    void executeCommit(std::string& memoryChanges, std::string& action);
    void printCycleBlock(
        int cycle,
        const Instruction& instruction,
        const std::string& memoryChanges,
        const std::string& action
    ) const;
    void printCycleRow(
        int cycle,
        const Instruction& instruction,
        const std::string& memoryChanges,
        const std::string& action
    ) const;
    bool validateAddress(int address, std::string& action) const;

    Memory memory;
    RegisterFile registers;
    TransactionBuffer buffer;
    Statistics stats;
    std::vector<int> memoryWatchList;
};

#endif
