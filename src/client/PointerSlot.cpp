// A one-pointer holder used by CCreature, CPlayer and the appearance code.
// Placeholder names.
#include "types.h"

struct PointerSlot {
    void Set(void* p);
    void* Get();

    void* mPtr;
};

void PointerSlot::Set(void* p) {
    mPtr = p;
}

void* PointerSlot::Get() {
    return mPtr;
}
