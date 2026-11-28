// A pulsing marker (client and alone; AppearanceCCreature's mMarker): from
// a cell pool, with a random phase; it grows to its height, then pulses,
// and when stopped shrinks away. Placeholder names.
// NONMATCHING: draft.
#include "types.h"
#ifdef MODULE_ALONE
#include "alone/unk_09ECDC.h"
#endif
#include "game/main/CellArray.h"
#include "game/common.h"

extern "C" {
f32 fn_8001AA98(void* rng, f32 min, f32 max); // a random value
extern u8 lbl_801ACAA4[];                     // the random generator
double sin(double x);
}

struct Marker {
    /* 0x00 */ f32 m0;
    /* 0x04 */ f32 m4;
    /* 0x08 */ f32 m8;
    /* 0x0C */ f32 mHeight;
    /* 0x10 */ f32 mPhase;
    /* 0x14 */ int mState; // 0 growing, 1 pulsing, 2 shrinking
    /* 0x18 */ u8 mDone;
};

// The markers' pool.
class MarkerPool : public CellArray {
public:
    ~MarkerPool() {}
};

// The markers' pool is SpotSystem's global (unk_09E530), set up and
// destroyed there.
extern "C" {
extern u32 lbl_3_bss_5F728[6]; // (SpotSystem's TCellArray<Spot>, unk_09E530)
#define sPool (*(MarkerPool*)lbl_3_bss_5F728)

// The pool's destructor (weak in the original).
void fn_3_9ECDC(MarkerPool* pool) {
    if (pool) {
        pool->~MarkerPool();
    }
}

void* fn_3_9ED20(u32 size) {
    return sPool.Alloc(size);
}

void fn_3_9ED4C(void* p) {
    sPool.Free(sPool.IndexOf(p));
}

f32 fn_3_9EF1C(Marker* m);

Marker* fn_3_9ED94(Marker* m) {
    m->mDone = 0;
    m->m8 = m->m4 = m->m0 = m->mHeight = 0.0f;
    m->mState = 0;
    m->mPhase = fn_8001AA98(lbl_801ACAA4, -3.1415927f, 3.1415927f);
    return m;
}

// Stops it (it shrinks away).
void fn_3_9EE00(Marker* m) {
    m->mState = 2;
}

void fn_3_9EE0C(Marker* m) {
    switch (m->mState) {
    case 0: {
        f32 top = fn_3_9EF1C(m);
        m->mHeight += 1.0f;
        if (m->mHeight >= top) {
            m->mHeight = top;
            m->mState = 1;
            m->mPhase += 0.69813174f;
        }
        break;
    }
    case 1:
        m->mHeight = fn_3_9EF1C(m);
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
void fn_3_9EEF8(Marker* m) {
    if (m->mState == 2) {
        m->mHeight = 0.0f;
        m->mDone = 1;
    }
}

// The pulse's height (the sine is computed but not used).
f32 fn_3_9EF1C(Marker* m) {
    sin(m->mPhase);
    return 8.0f;
}
}
