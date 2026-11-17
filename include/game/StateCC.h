#ifndef GAME_STATECC_H
#define GAME_STATECC_H

#include "types.h"
#include "game/CCreature.h"
#include "game/TState.h"

// A creature's motion state (MotionStateCCreature.cpp; GetId in
// CCreature.cpp). About 120 subclasses (MotionStateCC*), one per motion:
// attacks, spells, items, damage reactions, ... Slot names are placeholders.
class MotionStateCCreature : public TState<CCreature> {
public:
    virtual int GetId();                        // slot 0x14, 0 by default
    virtual int Unk18();                        // slot 0x18, 0 by default
    virtual void ShowMessage(CCreature* owner); // slot 0x1C; the base hangs (must be overridden)
};

#endif
