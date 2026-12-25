// Random-number builtins (alone RandomScript145948, server RandomScript145948): a range, a
// percent chance and a weighted pick over script integers. Names are
// placeholders.

#include "types.h"

struct Random;
extern Random lbl_801ACAA4; // the game's random generator (main.dol)
extern "C" {
int fn_8001A938(Random* r, int lo, int hi); // in [lo, hi]
int RandomPercent(Random* r, int percent);
}

struct ScriptValue {
    int mRaw; // (n << 2) | 1 for an integer
    int ToInt() const;
    bool IsInt() const { return (mRaw & 3) == 1; }
};

static inline int PickInRange(int lo, int hi) {
    return fn_8001A938(&lbl_801ACAA4, lo, hi);
}

int RandomRange(int lo, int hi) {
    return PickInRange(lo, hi);
}

u8 RandomChance(int percent) {
    return RandomPercent(&lbl_801ACAA4, percent);
}

// Index of a weighted random pick; weights are script integers (at most 16).
int RandomWeighted(int count, ScriptValue* weights) {
    if (count >= 16) {
        while (true) {
        }
    }
    int w[16];
    int total = 0;
    int i;
    for (i = 0; i < count; i++) {
        if (!weights[i].IsInt()) {
            while (true) {
            }
        }
        w[i] = weights[i].ToInt();
        total += w[i];
    }
    int r = PickInRange(0, total - 1);
    for (i = 0; i < count; i++) {
        if (r < w[i]) {
            return i;
        }
        r -= w[i];
    }
    while (true) {
    }
}
