#ifndef GAME_MODE_H
#define GAME_MODE_H

#include "types.h"

// Top-level game mode (boot, play, reset, ...). Defined in Mode.cpp of each
// REL. RTTI shows no base class. The data members are declared before the
// virtual functions, which is why mwcc places the vtable pointer at 0x40C.
class Mode {
public:
    /* 0x000 */ int mId;
    /* 0x004 */ void* mState; // current ModeState
    /* 0x008 */ Mode* mOwner;
    /* 0x00C */ u8 unk00C[0x400];
    /* 0x40C */ // vtable

    Mode(int id);
    virtual ~Mode();
    virtual void Enter() = 0;
    virtual void Exit() = 0;
    virtual void Update() = 0;
    virtual void Draw() = 0;
    virtual void Unk1C() = 0;

    static void operator delete(void* p);
};

#endif
