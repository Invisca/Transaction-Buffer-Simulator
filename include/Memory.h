#ifndef MEMORY_H
#define MEMORY_H

#include <array>
#include <string>

class Memory {
public:
    static const int Size = 256;

    Memory();

    int read(int address) const;
    void write(int address, int value);
    bool isValidAddress(int address) const;
    std::string nonZeroState() const;

private:
    std::array<int, Size> data;
};

#endif
