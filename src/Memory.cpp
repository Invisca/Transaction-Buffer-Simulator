#include "Memory.h"

#include <sstream>
#include <stdexcept>

Memory::Memory() {
    data.fill(0);

    // A few non-zero values make memory loads easy to see in the trace.
    data[10] = 100;
    data[20] = 200;
    data[30] = 300;
}

int Memory::read(int address) const {
    if (!isValidAddress(address)) {
        throw std::out_of_range("Invalid memory address");
    }

    return data[address];
}

void Memory::write(int address, int value) {
    if (!isValidAddress(address)) {
        throw std::out_of_range("Invalid memory address");
    }

    data[address] = value;
}

bool Memory::isValidAddress(int address) const {
    return address >= 0 && address < Size;
}

std::string Memory::nonZeroState() const {
    std::ostringstream out;
    bool first = true;

    out << "{";
    for (int address = 0; address < Size; ++address) {
        if (data[address] != 0) {
            if (!first) {
                out << ", ";
            }

            out << address << ":" << data[address];
            first = false;
        }
    }
    out << "}";

    return out.str();
}
