// Two one-pointer holders with out-of-line accessors (alone SlotPairs,
// server SlotPairs). Names are placeholders.
#include "types.h"

struct SlotA {
    void Set(void* p);
    void* Get();

    void* mPtr;
};

struct SlotB {
    void Set(void* p);
    void* Get();

    void* mPtr;
};

void SlotA::Set(void* p) {
    mPtr = p;
}

void* SlotA::Get() {
    return mPtr;
}

void SlotB::Set(void* p) {
    mPtr = p;
}

void* SlotB::Get() {
    return mPtr;
}
