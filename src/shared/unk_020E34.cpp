// The players' network ID set (alone: up to 18 IDs, server: 36; CZone.cpp's
// PlayerNetIDArray): rebuilt from a list without duplicates, and pruned of
// the IDs whose creature is gone. Placeholder names.
#include "types.h"
#include "game/common.h"

#ifdef MODULE_SERVER
#define ID_SET_SIZE 36
#define fn_2_20E34 IdSetAssign36 // stripped by the server link
#define fn_2_20EC0 fn_4_E6DEC
#else
#define ID_SET_SIZE 18
#endif

class CCreature;

struct IdSet18 {
    int Find(u16 id) const {
        for (int i = 0; i < mCount; i++) {
            if (id == mIds[i]) {
                return i;
            }
        }
        return -1;
    }

    /* 0x00 */ u16 mIds[ID_SET_SIZE];
    /* 0x24 (server 0x48) */ int mCount;
    /* 0x28 (server 0x4C) */ // vtable

    virtual CCreature* FindCreature(u16 id) = 0;
};

// Rebuilds the set from ids (CZone.cpp's IdSetAssign).
extern "C" void fn_2_20E34(IdSet18* set, const u16* ids, int count) {
    set->mCount = 0;
    for (int i = 0; i < count; i++) {
        u16 id = ids[i];
        if (set->Find(id) < 0 && set->mCount < ID_SET_SIZE) {
            set->mIds[set->mCount++] = id;
        }
    }
}

// Drops the IDs whose creature is not found.
extern "C" void fn_2_20EC0(IdSet18* set) {
    for (int i = 0; i < set->mCount;) {
        if (!set->FindCreature(set->mIds[i])) {
            set->mCount--;
            for (int j = i; j < set->mCount; j++) {
                set->mIds[j] = set->mIds[j + 1];
            }
        } else {
            i++;
        }
    }
}
