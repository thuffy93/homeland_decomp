// A pulsing marker, Spot by its pool's RTTI (client and alone; AppearanceCCreature's mMarker): from
// a cell pool, with a random phase; it grows to its height, then pulses,
// and when stopped shrinks away. Placeholder names.
#include "types.h"
#ifdef MODULE_ALONE
#include "alone/unk_09ECDC.h"
#endif
#include "game/ZonePools.h"
#include "game/common.h"

extern "C" {
f32 RandomRangeF32(void* rng, f32 min, f32 max); // a random value
extern u8 lbl_801ACAA4[];                     // the random generator
double sin(double x);
}

struct Spot {
    /* 0x00 */ f32 m0;
    /* 0x04 */ f32 m4;
    /* 0x08 */ f32 m8;
    /* 0x0C */ f32 mHeight;
    /* 0x10 */ f32 mPhase;
    /* 0x14 */ int mState; // 0 growing, 1 pulsing, 2 shrinking
    /* 0x18 */ u8 mDone;
};


// The markers' pool is SpotSystem's global (unk_09E530), set up and
// destroyed there.
extern "C" {
extern u32 lbl_3_bss_5F728[6]; // (SpotSystem's TCellArray<Spot>, unk_09E530)
#define sPool (*(TCellArray<Spot>*)lbl_3_bss_5F728)

// The pool's destructor (the template's, weak in the original).
TCellArray<Spot>* fn_3_9ECDC(TCellArray<Spot>* pool) {
    pool->~TCellArray<Spot>();
    return pool;
}

void* SpotAlloc(u32 size) {
    return sPool.Alloc(size);
}

void SpotFree(void* p) {
    sPool.Free(sPool.IndexOf(p));
}

f32 SpotPulseHeight(Spot* m);

Spot* InitSpot(Spot* m) {
    m->mDone = 0;
    m->mHeight = m->m0 = m->m4 = m->m8 = 0.0f;
    m->mState = 0;
    m->mPhase = RandomRangeF32(lbl_801ACAA4, -3.1415927f, 3.1415927f);
    return m;
}

// Stops it (it shrinks away).
void StopSpot(Spot* m) {
    m->mState = 2;
}

void UpdateSpot(Spot* m) {
    switch (m->mState) {
    case 0: {
        f32 top = SpotPulseHeight(m);
        m->mHeight += 1.0f;
        if (m->mHeight >= top) {
            m->mHeight = top;
            m->mState = 1;
            m->mPhase += 0.69813174f;
        }
        break;
    }
    case 1:
        m->mHeight = SpotPulseHeight(m);
        m->mPhase += 0.69813174f;
        break;
    case 2:
        m->mHeight += -1.0f;
        if (m->mHeight < 0.0f) {
            m->mHeight = 0.0f;
            m->mDone = 1;
        }
        break;
    }
}

// Ends it at once if it is shrinking.
void FinishSpotIfShrinking(Spot* m) {
    if (m->mState == 2) {
        m->mHeight = 0.0f;
        m->mDone = 1;
    }
}

// The pulse's height (the sine is computed but not used).
f32 SpotPulseHeight(Spot* m) {
    sin(m->mPhase);
    return 8.0f;
}
}
