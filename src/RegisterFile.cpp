#include "RegisterFile.h"

#include <sstream>
#include <stdexcept>

RegisterFile::RegisterFile()
    : registerOrder({"R1", "R2", "R3", "R4"}),
      registerValues(registerOrder.size(), 0) {
}

void RegisterFile::write(const std::string& name, int value) {
    int index = findRegisterIndex(name);
    if (index == -1) {
        throw std::invalid_argument("Invalid register name");
    }

    registerValues[index] = value;
}

int RegisterFile::read(const std::string& name) const {
    int index = findRegisterIndex(name);
    if (index == -1) {
        throw std::invalid_argument("Invalid register name");
    }

    return registerValues[index];
}

bool RegisterFile::exists(const std::string& name) const {
    return findRegisterIndex(name) != -1;
}

int RegisterFile::findRegisterIndex(const std::string& name) const {
    for (std::size_t i = 0; i < registerOrder.size(); ++i) {
        if (registerOrder[i] == name) {
            return static_cast<int>(i);
        }
    }

    return -1;
}

std::string RegisterFile::toString() const {
    std::ostringstream out;

    out << "{";
    for (std::size_t i = 0; i < registerOrder.size(); ++i) {
        if (i > 0) {
            out << ", ";
        }

        out << registerOrder[i] << ":" << registerValues[i];
    }
    out << "}";

    return out.str();
}
