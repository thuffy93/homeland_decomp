#ifndef GAME_SERVERPTMF_H
#define GAME_SERVERPTMF_H

#include "types.h"

// The three unreferenced member-function-pointer constants ({this delta 0,
// vtable index -1 = not virtual, function} = {Idle, Idle, Run}) that the
// server's SZone, SAccountPlayer, mpsGameObject, GodCmiRingChase and
// ScriptThread11A5D0 define right after the common statics (.data +0x20). MWCC emits
// a local 12-byte .data constant (@1, @2, ...) for every member-pointer
// expression in an inline function body of a header, even an inline that is
// never called, in reverse order of appearance, with no __sinit and no
// dedup. So these units included a small server header declaring the
// network session class (mpsCommunicationModule, see game/mtStream.h) with
// inline bodies that name Run, then Idle twice.
// Include it right after the common statics, in server builds only. Not
// compatible with game/mtStream.h, which declares the full class: no unit
// includes both.
#if defined(MODULE_SERVER) && !defined(GAME_MTSTREAM_H)
class mpsCommunicationModule {
public:
    typedef void (mpsCommunicationModule::*State)();

    void Idle();
    void Run();

    int IsRunning() { return mState == &mpsCommunicationModule::Run; }
    void Reset() {
        mState = &mpsCommunicationModule::Idle;
        mSubState = &mpsCommunicationModule::Idle;
    }

    /* 0x00 */ void* mVtable;
    /* 0x04 */ State mState;
    /* 0x10 */ State mSubState;
};
#endif

#endif
