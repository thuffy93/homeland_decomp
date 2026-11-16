#ifndef GAME_MODESTATE_H
#define GAME_MODESTATE_H

#include "types.h"
#include "game/TState2.h"

class Mode;

// A state of a Mode. States are constructed in place in one of the owning
// Mode's two 0x200-byte buffers (see operator new), alternating so the new
// state never overwrites the current one.
class ModeState : public TState2<Mode> {
public:
    ModeState(int id, Mode* owner);

    static void* operator new(u32 size, Mode* mode);

    virtual void Update() = 0;
    virtual void Draw() = 0;

    // Helpers taking the address of a Mode's current-state pointer.
    static ModeState* GetIfId(ModeState** current, int id);
    static void UpdateCurrent(ModeState** current);

    /* 0x8 */ int mId;
};

#endif
