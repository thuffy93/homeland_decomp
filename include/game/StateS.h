#ifndef GAME_STATES_H
#define GAME_STATES_H

#include "game/TState.h"
#include "game/SCreature.h"

// A host player (SPlayer.cpp). Placeholder names.
class SPlayer : public SCreature {
public:
    u8 IsTurnWaitDone();  // fn_2_B82A0 (placeholder)
    void EndTurnWait();   // fn_2_B8398 (placeholder)

    /* 0x45C */ u8 unk45C[0x4E5 - 0x45C];
    /* 0x4E5 */ u8 mWaitingTurn;
};

// Checks that a creature is a player (type & 0x10; SPlayer.cpp,
// fn_2_BD92C). Named WorldKeyB(void*) by HostWrappers1447D4.cpp.
SPlayer* WorldKeyB(void* creature);
inline SPlayer* ToPlayer(SCreature* creature) {
    return WorldKeyB(creature);
}

// What a host creature is doing (SCreature+0x244; StateS*.cpp). The base
// TState<SCreature> virtuals are empty. Placeholder names.
class ActionStateSCreature : public TState<SCreature> {
public:
    virtual int GetId() { return 0; } // slot 0x14
    virtual u8 V18() { return 0; }    // slot 0x18; inline (weak copy in SCreature)
};

// Tells the clients that a player left (unk_0A3084.cpp). Placeholder.
void HostSendEscaped(SPlayer* player); // fn_2_A31D0

// A player that escaped, removed after a delay. Placeholder names.
class StateSPlayerEscaped : public ActionStateSCreature {
public:
    virtual void Update(SCreature* owner);
    virtual void Enter(SCreature* owner);
    virtual int GetId();
    /* 0x4 */ s16 mTimer;
};

// A player waiting for its turn. Placeholder names.
class StateSPlayerWaitTurn : public ActionStateSCreature {
public:
    virtual void Update(SCreature* owner);
    virtual void Enter(SCreature* owner);
    virtual void Exit(SCreature* owner);
    virtual int GetId();
};

#endif
