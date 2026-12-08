// Random-number builtins (alone unk_145948, server unk_0D9ADC): a range, a
// percent chance and a weighted pick over script integers. Names are
// placeholders.
// NONMATCHING: RandomWeighted (98%): register order; the original gives
// count r31 and the weights pointer r26 (ours: the reverse priority).
#include "types.h"

struct Random;
extern Random lbl_801ACAA4; // the game's random generator (main.dol)
extern "C" {
int fn_8001A938(Random* r, int lo, int hi); // in [lo, hi]
int fn_8001A740(Random* r, int percent);
}

struct ScriptValue {
    int mRaw; // (n << 2) | 1 for an integer
    int ToInt() const;
    bool IsInt() const { return (mRaw & 3) == 1; }
};

int RandomRange(int lo, int hi) {
    return fn_8001A938(&lbl_801ACAA4, lo, hi);
}

u8 RandomChance(int percent) {
    return fn_8001A740(&lbl_801ACAA4, percent);
}

// Index of a weighted random pick; weights are script integers (at most 16).
int RandomWeighted(int count, ScriptValue* weights) {
    int i;
    if (count >= 16) {
        while (true) {
        }
    }
    int w[16];
    int total = 0;
    for (i = 0; i < count; i++) {
        if (!weights[i].IsInt()) {
            while (true) {
            }
        }
        w[i] = weights[i].ToInt();
        total += w[i];
    }
    int r = fn_8001A938(&lbl_801ACAA4, 0, total - 1);
    for (i = 0; i < count; i++) {
        if (r < w[i]) {
            return i;
        }
        r -= w[i];
    }
    while (true) {
    }
}
