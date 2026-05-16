#include <iostream>
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "InstructionParser.h"
#include "Simulator.h"

bool runTrace(
    const std::string& title,
    const std::string& purpose,
    const std::vector<std::string>& traceLines,
    int bufferCapacity
) {
    std::cout << "\n============================================================\n";
    std::cout << title << '\n';
    if (!purpose.empty()) {
        std::cout << "Purpose: " << purpose << '\n';
    }
    std::cout << "============================================================\n";
    std::cout << "Buffer capacity: " << bufferCapacity << "\n\n";

    std::vector<Instruction> program;

    try {
        program = InstructionParser::parseLines(traceLines);
    } catch (const std::exception& error) {
        std::cerr << "Trace parse error: " << error.what() << '\n';
        return false;
    }

    Simulator simulator(bufferCapacity);
    simulator.run(program);
    simulator.printFinalState();
    return true;
}

std::vector<std::string> readTraceFile(const std::string& filePath) {
    std::ifstream input(filePath);
    std::vector<std::string> lines;
    std::string line;

    if (!input) {
        throw std::runtime_error("Could not open trace file: " + filePath);
    }

    while (std::getline(input, line)) {
        lines.push_back(line);
    }

    return lines;
}

int main(int argc, char* argv[]) {
    const int bufferCapacity = 4;

    if (argc > 2) {
        std::cerr << "Usage: simulator [trace-file]\n";
        return 1;
    }

    if (argc == 2) {
        try {
            std::vector<std::string> traceLines = readTraceFile(argv[1]);
            std::cout << "Transaction Buffer Simulator\n";
            return runTrace("Trace File: " + std::string(argv[1]), "", traceLines, bufferCapacity) ? 0 : 1;
        } catch (const std::exception& error) {
            std::cerr << "Error: " << error.what() << '\n';
            return 1;
        }
    }

    std::vector<std::string> basicForwarding = {
        "MOV R1 111",
        "STORE R1 10",
        "LOAD R2 10"
    };

    std::vector<std::string> memoryLoad = {
        "LOAD R1 20",
        "LOAD R2 30"
    };

    std::vector<std::string> multipleStoresSameAddress = {
        "MOV R1 111",
        "STORE R1 10",
        "MOV R1 222",
        "STORE R1 10",
        "MOV R1 333",
        "STORE R1 10",
        "LOAD R2 10"
    };

    std::vector<std::string> bufferFullHazard = {
        "MOV R1 111",
        "STORE R1 10",
        "MOV R1 222",
        "STORE R1 20",
        "MOV R1 333",
        "STORE R1 30",
        "MOV R1 444",
        "STORE R1 40",
        "MOV R1 555",
        "STORE R1 50",
        "LOAD R2 10",
        "LOAD R3 50"
    };

    std::vector<std::string> commitBehavior = {
        "MOV R1 111",
        "STORE R1 10",
        "MOV R2 222",
        "STORE R2 20",
        "COMMIT",
        "LOAD R3 10",
        "LOAD R4 20",
        "COMMIT",
        "LOAD R1 20"
    };

    std::vector<std::string> fullDemoTrace = {
        "MOV R1 111",
        "STORE R1 10",
        "LOAD R2 10",
        "MOV R1 222",
        "STORE R1 10",
        "MOV R1 333",
        "STORE R1 10",
        "LOAD R3 10",
        "LOAD R4 20",
        "COMMIT",
        "LOAD R4 10",
        "MOV R1 444",
        "STORE R1 30",
        "MOV R1 555",
        "STORE R1 40",
        "MOV R1 666",
        "STORE R1 50",
        "LOAD R2 50"
    };

    // First version was one long trace, but separate traces were easier
    // to check while building each feature.
    // std::vector<std::string> oldCombinedTrace = {
    //     "STORE 10 111",
    //     "LOAD R1 10",
    //     "STORE 10 222",
    //     "LOAD R2 10",
    //     "COMMIT"
    // };

    // I also considered using a smaller buffer to force hazards faster.
    // const int testBufferCapacity = 2;
    // runTrace("Quick Buffer Test", "Forces hazards faster with a smaller buffer.", bufferFullHazard, testBufferCapacity);

    std::cout << "Transaction Buffer Simulator\n";

    runTrace(
        "Trace 1: Basic Store-to-Load Forwarding",
        "Demonstrates that STORE places a pending write in the buffer and LOAD can forward that value before memory is committed.",
        basicForwarding,
        bufferCapacity
    );
    runTrace(
        "Trace 2: Load From Memory",
        "Demonstrates that LOAD reads from committed memory when no matching pending store exists in the buffer.",
        memoryLoad,
        bufferCapacity
    );
    runTrace(
        "Trace 3: Multiple Stores to Same Address",
        "Demonstrates that LOAD searches the buffer newest-to-oldest and forwards the newest matching pending store.",
        multipleStoresSameAddress,
        bufferCapacity
    );
    runTrace(
        "Trace 4: Buffer-Full Hazard",
        "Demonstrates that when the buffer is full, the oldest store is automatically committed before adding the new store.",
        bufferFullHazard,
        bufferCapacity
    );
    runTrace(
        "Trace 5: Commit Behavior",
        "Demonstrates that COMMIT writes the oldest pending store to memory.",
        commitBehavior,
        bufferCapacity
    );
    runTrace(
        "Trace 6: Full Demo Trace",
        "Demonstrates forwarding, newest-store forwarding, memory loads, normal commits, and buffer-full auto-commit in one larger trace.",
        fullDemoTrace,
        bufferCapacity
    );

    return 0;
}
