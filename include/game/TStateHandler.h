#ifndef GAME_TSTATEHANDLER_H
#define GAME_TSTATEHANDLER_H

#include "types.h"
#include "game/TState.h"

// The current state of an owner, with room for N-byte states (two buffers:
// a new state is built in the one the current state is not using); the
// vtable pointer follows the data. (StateCMonster.h has the same template.)
template <class T, int N>
class TStateHandler {
public:
    TStateHandler() {}
    ~TStateHandler() {}

    void Change(TState<T>* state) {
        if (state && mState == state) {
            while (true) {
            }
        }
        if (mState) {
            mState->Exit(mOwner);
        }
        mState = state;
        if (mState) {
            mState->Enter(mOwner);
        }
    }

    /* 0x00 */ TState<T>* mState;
    /* 0x04 */ T* mOwner;
    /* 0x08 */ u8 mBuffers[2][N];
    // vtable
    virtual TState<T>* Get(); // out of line (GodStateHandler.cpp for GodSystem)
};

#endif
