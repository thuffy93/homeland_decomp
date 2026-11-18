// Three pointer slots (CMyPlayer, CEquipment). Placeholder names.
#include "types.h"

struct SlotArray3 {
    void Clear();
    void Set(int i, void* p);
    void* Get(int i);

    void* mSlots[3];
};

void SlotArray3::Clear() {
    for (int i = 0; i < 3; i++) {
        mSlots[i] = 0;
    }
}

void SlotArray3::Set(int i, void* p) {
    mSlots[i] = p;
}

void* SlotArray3::Get(int i) {
    return mSlots[i];
}
