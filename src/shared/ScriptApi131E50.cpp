// Host-side script helpers (alone unk_131E50, server unk_0C6204).
// Generated from the assembly: simple call chains only; the callees are
// reached through game/ScriptBuiltinCallees.h by their alone address.
// Function names are placeholders (their alone address).
// NONMATCHING: the other functions of this unit are not written yet.
#include "types.h"
#define SBD_DECLARE
#include "game/ScriptBuiltinCallees.h"

int Script131E50() {
    return SBC_11ACFC(SBD_A8FBC);
}

int Script131E7C(f32 fp0) {
    return SBC_11AD0C(SBD_A8FBC, fp0);
}

int Script131EC0(int p0, int p1) {
    return SBC_A07F0(p0, p1 != 0, 0);
}

int Script131F40(int p0, int p1) {
    return SBC_A0920(p0, p1 != 0, 0, 1);
}

int Script13200C() {
    return SBC_A09F0();
}

int Script13202C(int p0) {
    return SBC_A0A24(p0, 0);
}

int Script1320A0(int p0) {
    return SBC_A0B54(p0, 0);
}
