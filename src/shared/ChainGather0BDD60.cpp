// Gathers a creature's group into a 5-slot ring: the creature itself, or
// its leader, then the members linked to that one (alone unk_0BDD60, server
// unk_02F6FC). Probably the hand-holding chain. Names are placeholders.
// NONMATCHING: Gather (99.4%): in the member loop the original keeps the
// ring pointer in r6 and the slot index in r5 (ours r8 and r4).
#include "types.h"

struct Ring4View {
    /* 0x00 */ void* mItems[4];
    /* 0x10 */ u32 mHead;
    /* 0x14 */ int mCount;

    void* At(int i) {
        if (i >= mCount) {
            while (true) {
            }
        }
        u32 j = mHead + i;
        if (j >= 4) {
            j -= 4;
        }
        return mItems[j];
    }
};

struct ChainCreature {
    /* 0x000 */ u8 unk0[0x500];
    /* 0x500 */ ChainCreature* mLeader;
    /* 0x504 */ Ring4View mMembers;
};

struct ChainRing {
    void Gather(ChainCreature* c);

    void Push(void* p) {
        if (mCount < 5) {
            u32 j = mHead + mCount;
            if (j >= 5) {
                j -= 5;
            }
            mItems[j] = p;
            mCount++;
        }
    }

    /* 0x00 */ void** mIter;
    /* 0x04 */ int mIterIndex;
    /* 0x08 */ void* mItems[5];
    /* 0x1C */ u32 mHead;
    /* 0x20 */ u32 mCount;
};

static inline int ChainValue(ChainCreature* c) {
    return *(int*)((u8*)c + 0x518);
}

void ChainRing::Gather(ChainCreature* c) {
    int i;
    mHead = 0;
    mCount = 0;
    if (ChainValue(c) > 0) {
        Push(c);
    } else if (c->mLeader) {
        c = c->mLeader;
        Push(c);
    } else {
        Push(c);
        c = 0;
    }
    if (c) {
        Ring4View* members = &c->mMembers;
        for (i = 0; i < members->mCount; i++) {
            Push(members->At(i));
        }
    }
    mIter = mItems;
    mIterIndex = 0;
}
