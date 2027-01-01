// Target filters (alone and client): the factory, the shared list helpers
// and the shared acceptance test.
#include "game/TargetFilter.h"

u8 SameSide(const CCreature* a, const CCreature* b);           // fn_3_854D8, Creature_2.cpp (placeholder)
f32 CreatureDistance(CCreature* from, CCreature* to); // fn_3_86054 (placeholder)

// Walks the non-empty slots of a 65-slot creature list.
struct CreatureListIt {
    CreatureListIt(CCreature** list) {
        mList = list;
        mCur = list;
        if (!*mCur) {
            Next();
        }
    }
    void Next() {
        do {
            if (*++mCur) {
                break;
            }
        } while (mCur < mList + TargetFilter::kMax);
    }
    bool More() const { return mCur < mList + TargetFilter::kMax; }
    CCreature* Get() const { return *mCur; }

    CCreature** mList;
    CCreature** mCur;
};

TargetFilter* TargetFilter::Create(int kind, CCreature* owner, int heap) {
    switch (kind) {
    case 0:
        return new (heap) TargetFilterNear(owner, 1, 0);
    case 2:
        return new (heap) TargetFilterNear(owner, 3, 0);
    case 3:
        return new (heap) TargetFilterNear(owner, 4, 0);
    case 1:
        return new (heap) TargetFilterNear(owner, 7, 0);
    case 4:
        return new (heap) TargetFilterNear(owner, 2, 0);
    case 5:
        return new (heap) TargetFilterNear(owner, 6, 0);
    case 6:
        return new (heap) TargetFilterNear(owner, 0x10, 0);
    case 8:
        return new (heap) TargetFilterView(owner, 3, 0);
    case 9:
        return new (heap) TargetFilterView(owner, 4, 0);
    case 7:
        return new (heap) TargetFilterView(owner, 7, 0);
    case 10:
        return new (heap) TargetFilterView(owner, 2, 0);
    case 11:
        return new (heap) TargetFilterView(owner, 6, 0);
    case 12:
        return new (heap) TargetFilterView(owner, 0x10, 0);
    case 13:
        return new (heap) TargetFilterView(owner, 0xE, 0);
    case 14:
        return new (heap) TargetFilterViewIW(owner, 0xF, 2);
    case 15:
        return new (heap) TargetFilterView(owner, 2, 2);
    case 18:
        return new (heap) TargetFilterZone(owner, 4, 0);
    case 19:
        return new (heap) TargetFilterBind(owner);
    case 25:
        return new (heap) TargetFilterNear(owner, 3, 1);
    case 24:
        return new (heap) TargetFilterNear(owner, 7, 1);
    case 27:
        return new (heap) TargetFilterView(owner, 3, 1);
    case 26:
        return new (heap) TargetFilterView(owner, 7, 1);
    case 20:
        return new (heap) TargetFilterConnectable(owner, 1);
    case 21:
        return new (heap) TargetFilterConnectAll(owner, 3);
    case 22:
        return new (heap) TargetFilterProvideExp(owner, 1);
    case 23:
        return new (heap) TargetFilterGarlic(owner);
    default:
        while (true) {
        }
    }
}

#ifdef TARGETFILTER_HOST
extern "C" u8 gRandom[];                         // random generator (main.dol)
extern "C" u32 RandomRangeU32(void* rng, int lo, int hi); // random in [lo, hi] (main.dol)

struct CreatureList {
    CCreature* mItems[TargetFilter::kMax];

    CCreature* operator[](u16 i) const {
        if (i >= TargetFilter::kMax) {
            while (true) {
            }
        }
        return mItems[i];
    }
    u16 Count() const {
        u16 n = 0;
        for (int i = 0; i < TargetFilter::kMax; i++) {
            if (mItems[i]) {
                n++;
            }
        }
        return n;
    }
};

// One bit per list slot.
struct SlotBits {
    SlotBits() {
        for (int i = (TargetFilter::kMax + 7) / 8 - 1; i >= 0; i--) {
            mBits[i] = 0;
        }
    }
    u8 Test(u32 i) const {
        if (i >= TargetFilter::kMax) {
            while (true) {
            }
        }
        return ((1 << (i & 7)) & mBits[i >> 3]) != 0;
    }
    void Set(u32 i) {
        if (i >= TargetFilter::kMax) {
            while (true) {
            }
        }
        mBits[i >> 3] |= 1 << (i & 7);
    }

    s8 mBits[(TargetFilter::kMax + 7) / 8];
};

// Picks count different creatures of a list at random (all of them when
// there are no more than count).
void TargetFilter::PickRandom(CCreature** out, CCreature** list, u32 count) {
    if (out == list) {
        while (true) {
        }
    }
    if (count > kMax) {
        while (true) {
        }
    }
    CreatureList& from = *(CreatureList*)list;
    if (count >= from.Count()) {
        *(CreatureList*)out = from;
        return;
    }
    Clear(out);
    SlotBits picked;
    for (u32 i = 0; i < count; i++) {
        u32 slot;
        u8 used;
        do {
            slot = RandomRangeU32(gRandom, 0, from.Count() - 1);
            used = picked.Test(slot);
        } while (used);
        picked.Set(slot);
        Add(out, from[slot]);
    }
}
#endif

#ifndef MODULE_SERVER // not in the server
void TargetFilter::FromList(CCreature** out, CCreature** list) {
    Clear(out);
    for (CreatureListIt it(list); it.More(); it.Next()) {
        CCreature* c = it.Get();
        if (((CreatureStatus*)c->GetStatus())->mState != 0x10 &&
            !((mOwner->mType & 0x10) && (mFlags & 4) && ((CreatureStatus*)c->GetStatus())->mState == 0x12)) {
            Add(out, c);
        }
    }
}
#endif

void TargetFilter::FromListInRange(CCreature** out, CCreature** list, f32 range) {
    Clear(out);
    for (CreatureListIt it(list); it.More(); it.Next()) {
        CCreature* c = it.Get();
        if (!(CreatureDistance(mOwner, c) > range)) {
            Add(out, c);
        }
    }
}

u8 TargetFilter::Accept(CCreature* c) {
    if ((mFlags & 1) && mOwner == c) {
        return 1;
    }
    if ((mFlags & 2) && mOwner != c && mOwner->IsFriendOf(c)) {
        return 1;
    }
    if ((mFlags & 4) && SameSide(mOwner, c)) {
        return 1;
    }
    if ((mFlags & 8) && ((c->mType & 0x40) || (c->mType & 0x80))) {
        return 1;
    }
    if ((mFlags & 0x10) && ((int)c->mModelId == 0x257 || (int)c->mModelId == 0x258 || (int)c->mModelId == 0x259)) {
        return 1;
    }
    return 0;
}
