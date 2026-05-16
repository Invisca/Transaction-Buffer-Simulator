#include "Simulator.h"

#include <iomanip>
#include <iostream>
#include <sstream>

Simulator::Simulator(int bufferCapacity) : buffer(bufferCapacity) {
}

void Simulator::run(const std::vector<Instruction>& program) {
    buildMemoryWatchList(program);

    std::cout << "Cycle-by-Cycle Visualization\n";
    std::cout << std::string(70, '=') << '\n';

    // Older compact row mode. Keeping this here in case I want to switch
    // back to table output later.
    // std::cout << std::left
    //           << std::setw(8) << "Cycle"
    //           << std::setw(20) << "Instruction"
    //           << std::setw(36) << "Registers"
    //           << std::setw(70) << "Buffer State"
    //           << std::setw(24) << "Memory Changes"
    //           << "Action" << '\n';
    // std::cout << std::string(175, '-') << '\n';

    for (const Instruction& instruction : program) {
        ++stats.totalCycles;
        std::string action;
        std::string memoryChanges = "None";

        if (instruction.getType() == InstructionType::Move) {
            executeMove(instruction, action);
        } else if (instruction.getType() == InstructionType::Store) {
            executeStore(instruction, memoryChanges, action);
        } else if (instruction.getType() == InstructionType::Load) {
            executeLoad(instruction, action);
        } else {
            executeCommit(memoryChanges, action);
        }

        printCycleBlock(stats.totalCycles, instruction, memoryChanges, action);
        // printCycleRow(stats.totalCycles, instruction, memoryChanges, action);
    }
}

void Simulator::buildMemoryWatchList(const std::vector<Instruction>& program) {
    memoryWatchList.clear();

    for (const Instruction& instruction : program) {
        if (instruction.getType() == InstructionType::Load ||
            instruction.getType() == InstructionType::Store) {
            int address = instruction.getAddress();
            bool alreadyWatching = false;

            for (int watchedAddress : memoryWatchList) {
                if (watchedAddress == address) {
                    alreadyWatching = true;
                }
            }

            if (!alreadyWatching) {
                memoryWatchList.push_back(address);
            }
        }
    }
}

std::string Simulator::formatMemoryWatchList() const {
    if (memoryWatchList.empty()) {
        return "{}";
    }

    std::ostringstream out;
    out << "{";

    for (std::size_t i = 0; i < memoryWatchList.size(); ++i) {
        int address = memoryWatchList[i];

        if (i > 0) {
            out << ", ";
        }

        if (memory.isValidAddress(address)) {
            out << "memory[" << address << "]=" << memory.read(address);
        } else {
            out << "memory[" << address << "]=invalid";
        }
    }

    out << "}";
    return out.str();
}

std::string Simulator::formatFinalWatchedMemoryState() const {
    if (memoryWatchList.empty()) {
        return "{}";
    }

    std::ostringstream out;
    out << "{";

    for (std::size_t i = 0; i < memoryWatchList.size(); ++i) {
        int address = memoryWatchList[i];

        if (i > 0) {
            out << ", ";
        }

        if (memory.isValidAddress(address)) {
            out << address << ":" << memory.read(address);
        } else {
            out << address << ":invalid";
        }
    }

    out << "}";
    return out.str();
}

void Simulator::executeMove(const Instruction& instruction, std::string& action) {
    if (!registers.exists(instruction.getRegisterName())) {
        action = "Error: invalid register " + instruction.getRegisterName();
        return;
    }

    registers.write(instruction.getRegisterName(), instruction.getValue());

    std::ostringstream out;
    out << "Moved immediate " << instruction.getValue()
        << " into " << instruction.getRegisterName();
    action = out.str();
}

void Simulator::executeStore(const Instruction& instruction, std::string& memoryChanges, std::string& action) {
    ++stats.stores;

    if (!registers.exists(instruction.getRegisterName())) {
        action = "Error: invalid register " + instruction.getRegisterName();
        return;
    }

    if (!validateAddress(instruction.getAddress(), action)) {
        return;
    }

    std::ostringstream out;

    if (buffer.isFull()) {
        // Earlier version just rejected the store when the buffer was full.
        // action = "Buffer full; store could not be added";
        // return;

        ++stats.bufferFullEvents;
        auto committed = buffer.commitOldest(memory);
        ++stats.commits;
        memoryChanges = "memory[" + std::to_string(committed->address) + "]="
                      + std::to_string(committed->value);

        out << "Buffer full, so oldest store "
            << committed->address << " <- " << committed->value
            << " was written to memory first. ";
    }

    int registerValue = registers.read(instruction.getRegisterName());
    buffer.addStore(instruction.getAddress(), registerValue);
    out << "Memory was not changed by the new STORE yet; added pending store "
        << instruction.getAddress() << " <- " << registerValue
        << " from " << instruction.getRegisterName();
    action = out.str();
}

void Simulator::executeLoad(const Instruction& instruction, std::string& action) {
    ++stats.loads;

    if (!registers.exists(instruction.getRegisterName())) {
        action = "Error: invalid register " + instruction.getRegisterName();
        return;
    }

    if (!validateAddress(instruction.getAddress(), action)) {
        return;
    }

    auto forwardedValue = buffer.findNewestValueForAddress(instruction.getAddress());
    if (forwardedValue.has_value()) {
        registers.write(instruction.getRegisterName(), forwardedValue.value());
        ++stats.forwardedLoads;

        std::ostringstream out;
        out << "LOAD searched address " << instruction.getAddress()
            << ", found newest pending store " << instruction.getAddress()
            << " <- " << forwardedValue.value()
            << ", and forwarded " << forwardedValue.value()
            << " to " << instruction.getRegisterName();
        action = out.str();
    } else {
        int memoryValue = memory.read(instruction.getAddress());
        registers.write(instruction.getRegisterName(), memoryValue);
        ++stats.memoryLoads;

        std::ostringstream out;
        out << "LOAD searched address " << instruction.getAddress()
            << ", found no pending store in the buffer, so it read "
            << memoryValue << " from committed memory into "
            << instruction.getRegisterName();
        action = out.str();
    }
}

void Simulator::executeCommit(std::string& memoryChanges, std::string& action) {
    ++stats.commits;

    auto committed = buffer.commitOldest(memory);
    if (committed.has_value()) {
        memoryChanges = "memory[" + std::to_string(committed->address) + "]="
                      + std::to_string(committed->value);

        std::ostringstream out;
        out << "COMMIT wrote oldest buffered store "
            << committed->address << " <- " << committed->value
            << " to memory";
        action = out.str();
    } else {
        action = "Buffer empty; nothing to commit";
    }
}

void Simulator::printCycleBlock(
    int cycle,
    const Instruction& instruction,
    const std::string& memoryChanges,
    const std::string& action
) const {
    std::cout << "\nCycle " << cycle << '\n';
    std::cout << "Instruction:        " << instruction.toString() << '\n';
    std::cout << "Registers:          " << registers.toString() << '\n';
    std::cout << "Buffer oldest-to-newest: " << buffer.toString() << '\n';
    std::cout << "Memory Watch:       " << formatMemoryWatchList() << '\n';
    std::cout << "Memory changed:     " << memoryChanges << '\n';
    std::cout << "Action:             " << action << '\n';
    std::cout << std::string(70, '-') << '\n';
}

void Simulator::printCycleRow(
    int cycle,
    const Instruction& instruction,
    const std::string& memoryChanges,
    const std::string& action
) const {
    std::cout << std::left
              << std::setw(8) << cycle
              << std::setw(20) << instruction.toString()
              << std::setw(36) << registers.toString()
              << std::setw(70) << buffer.toString()
              << std::setw(24) << memoryChanges
              << action << '\n';
}

bool Simulator::validateAddress(int address, std::string& action) const {
    if (!memory.isValidAddress(address)) {
        std::ostringstream out;
        out << "Error: invalid memory address " << address;
        action = out.str();
        return false;
    }

    return true;
}

void Simulator::printFinalState() const {
    std::cout << "\nFinal Register State:         " << registers.toString() << '\n';
    std::cout << "Final Committed Memory State: " << memory.nonZeroState() << '\n';
    std::cout << "Final Watched Memory State:   " << formatFinalWatchedMemoryState() << '\n';
    std::cout << "Final Buffer State:           " << buffer.toString() << '\n';

    std::cout << "\nCompact Summary\n";
    std::cout << std::left << std::setw(24) << "Metric" << "Value" << '\n';
    std::cout << std::string(34, '-') << '\n';
    std::cout << std::left << std::setw(24) << "Total cycles" << stats.totalCycles << '\n';
    std::cout << std::left << std::setw(24) << "Loads" << stats.loads << '\n';
    std::cout << std::left << std::setw(24) << "Stores" << stats.stores << '\n';
    std::cout << std::left << std::setw(24) << "Commits" << stats.commits << '\n';
    std::cout << std::left << std::setw(24) << "Forwarded loads" << stats.forwardedLoads << '\n';
    std::cout << std::left << std::setw(24) << "Memory loads" << stats.memoryLoads << '\n';
    std::cout << std::left << std::setw(24) << "Buffer-full events" << stats.bufferFullEvents << '\n';

    if (stats.loads == 0) {
        std::cout << std::left << std::setw(24) << "Forwarding rate" << "N/A" << '\n';
    } else {
        double forwardingRate = (static_cast<double>(stats.forwardedLoads) / stats.loads) * 100.0;
        std::cout << std::left << std::setw(24) << "Forwarding rate"
                  << std::fixed << std::setprecision(1) << forwardingRate << "%" << '\n';
    }
}
