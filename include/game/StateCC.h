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

// Plays a motion (animation sequence) on a creature (unk_05A9F0.cpp).
// Placeholder names.
class MotionPlayer {
public:
    MotionPlayer();
    void Start(int motion, CCreature* creature);
    u8 IsDone();
    void Stop();

    /* 0x00 */ u8 unk0[0x90];
};

// A motion state that plays one motion ("MES"), then returns the creature
// to its idle motion (MotionStateCCMES.cpp). Motion 0xE1 means none.
// ShowMessage is an empty override (defined in MotionStateCCGrow.cpp's
// part of the module).
class MotionStateCCMES : public MotionStateCCreature {
public:
    MotionStateCCMES(int motion);
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();
    virtual void ShowMessage(CCreature* owner);

    /* 0x04 */ MotionPlayer mPlayer;
    /* 0x94 */ int mMotion;
};

#endif
