// Puts a pointer in the first free slot of a 65-slot table within a range
// (placeholder names).
#include "types.h"

struct SlotTable65 {
    int Add(void* p, int from, int to);

    void* mSlots[65];
};

int SlotTable65::Add(void* p, int from, int to) {
    if (from < 0 || (u32)to > 65) {
        while (true) {
        }
    }
    for (int i = from; i < to; i++) {
        if (!mSlots[i]) {
            mSlots[i] = p;
            return i;
        }
    }
    return -1;
}
