// Base class of the Mode states. Shared by the alone, client and server RELs;
// each src/<module>/ModeState.cpp includes this file.
#include "game/ModeState.h"
#include "game/Mode.h"

void* ModeState::operator new(u32 size, Mode* mode) {
    if (size > sizeof(mode->mStateBuf[0])) {
        while (true) {}
    }
    if ((void*)mode->mState != mode->mStateBuf[0]) {
        return mode->mStateBuf[0];
    }
    return mode->mStateBuf[1];
}

ModeState::ModeState(int id, Mode* owner) : TState2<Mode>(owner) {
    mId = id;
}

ModeState* ModeState::GetIfId(ModeState** current, int id) {
    ModeState* state = *current;
    if (state != NULL && id == state->mId) {
        return state;
    }
    return NULL;
}

void ModeState::UpdateCurrent(ModeState** current) {
    ModeState* state = *current;
    if (state != NULL) {
        state->Update();
    }
}
