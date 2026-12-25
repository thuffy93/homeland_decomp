// Picks one of four main.dol tables by a value's band (<200, <500, <1000,
// >=1000), using the larger of two values. Placeholder names.
#include "types.h"

extern "C" const u8 kRectSignalOver1000[16];
extern "C" const u8 kRectSignalUnder1000[16];
extern "C" const u8 kRectSignalUnder500[16];
extern "C" const u8 kRectSignalUnder200[16];

const u8* BandTable(u16 value);

const u8* BandTableOfMax(u16 a, u16 b) {
    return BandTable(b < a ? a : b);
}

const u8* BandTable(u16 value) {
    if (value < 200) {
        return kRectSignalUnder200;
    }
    if (value < 500) {
        return kRectSignalUnder500;
    }
    if (value < 1000) {
        return kRectSignalUnder1000;
    }
    return kRectSignalOver1000;
}

u8 IsBelow500(u16 value) {
    return value < 500;
}
