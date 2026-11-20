#ifndef GAME_BITARRAY_H
#define GAME_BITARRAY_H

#include "types.h"

// A fixed set of N bits.
template <int N>
struct BitArray {
    void Clear() {
        for (int i = sizeof(mBits) - 1; i >= 0; i--) {
            mBits[i] = 0;
        }
    }
    void Set(u32 i, u8 on) {
        if (i >= N) {
            while (true) {
            }
        }
        if (on) {
            mBits[i >> 3] |= 1 << (i & 7);
        } else {
            mBits[i >> 3] &= ~(1 << (i & 7));
        }
    }
    bool Get(u32 i) const {
        if (i >= N) {
            while (true) {
            }
        }
        return (mBits[i >> 3] & (1 << (i & 7))) != 0;
    }

    s8 mBits[(N + 7) / 8];
};

#endif
