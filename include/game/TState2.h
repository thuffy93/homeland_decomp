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

    TState2(T* owner) : mOwner(owner) {}

    virtual void Update() {} // per frame
    virtual void Enter() {} // called right after becoming the current state
    virtual void Exit() {}  // called before being replaced or destroyed
};

#endif
