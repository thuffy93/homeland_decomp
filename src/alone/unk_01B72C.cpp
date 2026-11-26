// The local link's state (alone; game/LocalLink.h). Placeholder names.
// NONMATCHING: draft.
#include "game/LocalLink.h"
#include "game/common.h"

extern "C" {
int lbl_2_bss_2C88; // the host is connected
int lbl_2_bss_2CE4;
int lbl_2_bss_2CE8;
int lbl_2_bss_2CEC;
Countdowns lbl_2_bss_2CF0;
}

// Opens the link: empties the host's queue and resets the state.
extern "C" void fn_2_1B72C() {
    lbl_2_bss_69B0.Reset();
    lbl_2_bss_2CE4 = 0;
    lbl_2_bss_2CE8 = 0;
    lbl_2_bss_2CEC = 0;
    lbl_2_bss_2CF0.Set(0, 0);
}

extern "C" void fn_2_1B784() {
    lbl_2_bss_2CE4 = 0;
    lbl_2_bss_2CE8 = 0;
}

// A frame of the host's receive interval.
extern "C" void fn_2_1B79C() {
    lbl_2_bss_2CF0.Tick();
}
