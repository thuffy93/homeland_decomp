// Whether an area is one of the ten special areas (alone, one player only):
// no saving there (MenuGame) and no going home (AmiRingRetreat).
// Placeholder names.
#include "types.h"
#include "game/common.h"

extern "C" {
extern int lbl_804D6DA4; // online
const int lbl_2_rodata_3AAA0[10] = {0xF1, 0xF2, 0xF3, 0xF4, 0xF5, 0xF6, 0xF7, 0xF8, 0xF9, 0xFA};

u8 IsNoSaveArea(int area) {
    if (!lbl_804D6DA4) {
        for (int i = 0; i < 10; i++) {
            if (area == lbl_2_rodata_3AAA0[i]) {
                return 1;
            }
        }
    }
    return 0;
}
}
