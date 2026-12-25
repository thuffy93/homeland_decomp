// Walks the items of two 4-slot ring buffers, the first then the second
// (alone RingPairIter0BDFB8, server RingPairIter0BDFB8). Names are placeholders.
#include "types.h"

struct Ring4 {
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

class RingPairIter {
public:
    RingPairIter(Ring4* first, Ring4* second);
    void* Get();
    void Next();

    /* 0x0 */ u8 mInFirst;
    /* 0x4 */ int mIndex;
    /* 0x8 */ Ring4* mFirst;
    /* 0xC */ Ring4* mSecond;
};

RingPairIter::RingPairIter(Ring4* first, Ring4* second) {
    mFirst = first;
    mSecond = second;
    mInFirst = 1;
    mIndex = -1;
    Next();
}

void* RingPairIter::Get() {
    if (mInFirst) {
        return mFirst->At(mIndex);
    }
    return mSecond->At(mIndex);
}

void RingPairIter::Next() {
    if (mInFirst) {
        mIndex++;
        if (mIndex < mFirst->mCount) {
            return;
        }
        mInFirst = 0;
        mIndex = -1;
    }
    mIndex++;
    if (mIndex < mSecond->mCount) {
        return;
    }
    mIndex = 8;
}
