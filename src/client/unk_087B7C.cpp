// A set of up to 35 IDs, rebuilt from a list without duplicates
// (placeholder names).
#include "types.h"

struct IdSet35 {
    void Assign(const u16* ids, int count);
    int Find(u16 id) const {
        for (int i = 0; i < mCount; i++) {
            if (id == mIds[i]) {
                return i;
            }
        }
        return -1;
    }

    /* 0x00 */ u16 mIds[35];
    /* 0x48 */ int mCount;
};

void IdSet35::Assign(const u16* ids, int count) {
    mCount = 0;
    for (int i = 0; i < count; i++) {
        u16 id = ids[i];
        if (Find(id) < 0 && mCount < 35) {
            mIds[mCount++] = id;
        }
    }
}
