// Picks one of four main.dol tables by a value's band (<200, <500, <1000,
// >=1000), using the larger of two values. Placeholder names.
#include "types.h"

extern "C" const u8 lbl_800F4B48[16];
extern "C" const u8 lbl_800F4B58[16];
extern "C" const u8 lbl_800F4B68[16];
extern "C" const u8 lbl_800F4B78[16];

const u8* BandTable(u16 value);

const u8* BandTableOfMax(u16 a, u16 b) {
    return BandTable(b < a ? a : b);
}

const u8* BandTable(u16 value) {
    if (value < 200) {
        return lbl_800F4B78;
    }
    if (value < 500) {
        return lbl_800F4B68;
    }
    if (value < 1000) {
        return lbl_800F4B58;
    }
    return lbl_800F4B48;
}

int IsBelow500(u16 value) {
    return value < 500;
}
