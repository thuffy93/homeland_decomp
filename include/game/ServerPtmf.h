#ifndef GAME_SERVERPTMF_H
#define GAME_SERVERPTMF_H

#include "types.h"

// Three unreferenced member-function pointers (MWCC's {this delta, vtable
// index -1 = not virtual, function}) that the server's SZone, SAccountPlayer,
// mpsGameObject, GodCmiRingChase and unk_0AE828 all define right after the
// common statics (.data +0x20). They are file statics of a shared server
// header: a task state machine's default states. fn_4_B4C is an empty inline
// member whose kept copy is at the start of ModeReset.inc's unit; fn_4_F0EF0
// (mtStreamOutputBuffer) runs the state pointer at +0x10 through
// __ptmf_scall, then advances when fn_4_F08C0 says the state is done.
// mtStreamOutputBuffer's own 4-entry state tables ({B4C, F0EF0, B4C, B4C} at
// 0x1A04C, {B4C, F0EF0, F07FC, B4C} at 0x1A0A0) are that class's states.
// Raw words until that header is written. Include it right after the common
// statics, in server builds only.
#ifdef MODULE_SERVER
extern "C" void fn_4_B4C();
extern "C" void fn_4_F0EF0();
struct ServerPtmf {
    s32 mDelta;
    s32 mVIndex;
    void (*mFunc)();
};
static ServerPtmf sServerState0 = {0, -1, fn_4_B4C};
static ServerPtmf sServerState1 = {0, -1, fn_4_B4C};
static ServerPtmf sServerState2 = {0, -1, fn_4_F0EF0};
#endif

#endif
