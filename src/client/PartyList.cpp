// The party list (client): the players in the object table that are in a
// party, sorted by object ID, and walked one at a time. Names are
// placeholders.
#include "game/Camera.h"

extern "C" void qsort(void* base, unsigned long count, unsigned long size,
                      int (*compare)(const void*, const void*));

struct PartyObject {
    /* 0x000 */ u8 unk0[2];
    /* 0x002 */ u16 mId;
    /* 0x004 */ u16 mType; // 0x4013: a player
    /* 0x006 */ u8 unk6[0x413 - 6];
    /* 0x413 */ s8 mInParty;
};

// A walk over a range of the object table, skipping empty slots
// (ObjectIters00B71C).
struct ObjectRange {
    ObjectRange(void* table, int from, int count);
    void Next();

    /* 0x0 */ PartyObject** mBegin;
    /* 0x4 */ PartyObject** mEnd;
    /* 0x8 */ PartyObject** mCur;
};

class PartyList {
public:
    PartyList();
    PartyObject* Get();
    u8 IsDone();
    void Next();

    /* 0x00 */ s8 mCount;
    /* 0x04 */ PartyObject* mObjects[4];
    /* 0x14 */ s8 mIndex;
};

int CompareId(const void* a, const void* b);

PartyList::PartyList() {
    mCount = 0;
#ifdef MODULE_ALONE
    ObjectRange range = ObjectRange(&gCamera, 0, 0x12); // alone has 18 player slots
#else
    ObjectRange range = ObjectRange(&gCamera, 0, 0x23);
#endif
    for (; range.mCur < range.mEnd; range.Next()) {
        PartyObject* obj = *range.mCur;
        if (obj->mType == 0x4013 && obj->mInParty) {
            mObjects[mCount++] = obj;
        }
    }
    qsort(mObjects, mCount, 4, CompareId);
    mIndex = 0;
}

int CompareId(const void* a, const void* b) {
    int x = (*(const PartyObject* const*)a)->mId;
    int y = (*(const PartyObject* const*)b)->mId;
    if (x < y) {
        return -1;
    }
    return x > y;
}

PartyObject* PartyList::Get() {
    if (IsDone()) {
        while (true) {
        }
    }
    return mObjects[mIndex];
}

u8 PartyList::IsDone() {
    return mIndex >= mCount;
}

void PartyList::Next() {
    mIndex++;
}
