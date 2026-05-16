#ifndef TRANSACTION_BUFFER_H
#define TRANSACTION_BUFFER_H

#include <deque>
#include <optional>
#include <string>

#include "Memory.h"

struct PendingStore {
    int address;
    int value;
};

class TransactionBuffer {
public:
    explicit TransactionBuffer(int capacity);

    bool isFull() const;
    bool isEmpty() const;
    int getCapacity() const;
    int size() const;

    void addStore(int address, int value);
    std::optional<int> findNewestValueForAddress(int address) const;
    std::optional<PendingStore> commitOldest(Memory& memory);
    std::string toString() const;

private:
    int capacity;
    std::deque<PendingStore> entries;
};

#endif
