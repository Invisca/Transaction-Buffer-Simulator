#include "TransactionBuffer.h"

#include <sstream>
#include <stdexcept>

TransactionBuffer::TransactionBuffer(int capacity) : capacity(capacity) {
    if (capacity <= 0) {
        throw std::invalid_argument("Transaction buffer capacity must be positive");
    }
}

bool TransactionBuffer::isFull() const {
    return static_cast<int>(entries.size()) >= capacity;
}

bool TransactionBuffer::isEmpty() const {
    return entries.empty();
}

int TransactionBuffer::getCapacity() const {
    return capacity;
}

int TransactionBuffer::size() const {
    return static_cast<int>(entries.size());
}

void TransactionBuffer::addStore(int address, int value) {
    if (isFull()) {
        throw std::logic_error("Cannot add store to a full transaction buffer");
    }

    entries.push_back({address, value});
}

std::optional<int> TransactionBuffer::findNewestValueForAddress(int address) const {
    // Tried this first, but reverse iterators are cleaner for newest to oldest.
    // for (int i = static_cast<int>(entries.size()) - 1; i >= 0; --i) {
    //     if (entries[i].address == address) {
    //         return entries[i].value;
    //     }
    // }

    for (auto it = entries.rbegin(); it != entries.rend(); ++it) {
        if (it->address == address) {
            return it->value;
        }
    }

    return std::nullopt;
}

std::optional<PendingStore> TransactionBuffer::commitOldest(Memory& memory) {
    if (entries.empty()) {
        return std::nullopt;
    }

    PendingStore oldest = entries.front();
    entries.pop_front();
    memory.write(oldest.address, oldest.value);
    return oldest;
}

std::string TransactionBuffer::toString() const {
    std::ostringstream out;

    out << "[";
    for (std::size_t i = 0; i < entries.size(); ++i) {
        if (i > 0) {
            out << ", ";
        }

        out << "(" << entries[i].address << " <- " << entries[i].value << ")";
    }
    out << "]";

    return out.str();
}
