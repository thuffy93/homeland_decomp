#ifndef GAME_TSTATE2_H
#define GAME_TSTATE2_H

#include "types.h"

// State of an owner object T (Mode uses TState2<Mode>, via ModeState).
// The owner pointer is declared before the virtuals, so the vtable pointer
// lands at 0x4.
template <class T>
class TState2 {
public:
    /* 0x0 */ T* mOwner;
    /* 0x4 */ // vtable

    virtual void Unk08() {}
    virtual void Unk0C() {}
    virtual void Exit() {}

    /* 0x8 */ int mId;
};

#endif
