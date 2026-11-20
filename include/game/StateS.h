#ifndef GAME_STATES_H
#define GAME_STATES_H

#include "game/TState.h"
#include "game/SCreature.h"
#include "game/FrameTimer.h"

// A host player (SPlayer.cpp). Placeholder names.
class SPlayer : public SCreature {
public:
    u8 IsTurnWaitDone();  // fn_2_B82A0 (placeholder)
    void OnIdle();        // fn_2_B85CC (placeholder)
    void EndTurnWait();   // fn_2_B8398 (placeholder)

    void BA1E8(); // fn_2_BA1E8 (placeholder)

    virtual void V158();
    virtual void V15C();
    virtual void V160();
    virtual void V164();
    virtual void V168();
    virtual SCreature* GetHandsLeader(); // slot 0x16C (placeholder)

    /* 0x47C */ u8 unk47C[0x4E5 - 0x47C];
    /* 0x4E5 */ u8 mWaitingTurn;
    /* 0x4E6 */ u8 unk4E6[0x500 - 0x4E6];
    /* 0x500 */ SCreature* mLeader; // placeholder
    /* 0x504 */ u8 unk504[0x518 - 0x504];
    /* 0x518 */ int m518; // placeholder
    /* 0x51C */ u8 unk51C[0x5A2 - 0x51C];
    /* 0x5A2 */ s16 mIdleTime; // placeholder
    /* 0x5A4 */ u8 unk5A4[0x5AC - 0x5A4];
    /* 0x5AC */ u8 mTurnFlag; // placeholder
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
    // Built in the owner's free action-state buffer (unk_0D9EF4.cpp).
    static void* operator new(u32 size, SCreature* owner);
    // The current state, which must have the given ID.
    static ActionStateSCreature* Expect(SStateMachine<ActionStateSCreature>* machine, int id);

    virtual int GetId() { return 0; } // slot 0x14
    virtual u8 V18() { return 0; }    // slot 0x18; inline (weak copy in SCreature)
};

u8 IsActionBlocked(int value); // unk_010BF8.cpp (as in StateCC.h)
u8 IsActionLocked(int value);  // fn_2_10EDC (unk_010BF8.cpp; placeholder)
extern const IdPair gNoIdPair; // placeholder

#ifdef MODULE_SERVER
// Server-only bookkeeping of acting creatures. Placeholder names.
struct SActingList {
    void Remove(u16 id); // fn_4_96A24
    void AddZone(SZone* zone);    // fn_4_95B94 (placeholder)
    void RemoveZone(SZone* zone); // fn_4_95D8C (placeholder)
};
extern SActingList gActingList; // lbl_4_bss_59AB0
#endif

// The base of the host action states that do something (attack, guard,
// use an item...): waits for its turn in the zone's queue, acts, then
// recovers. Phases: 0 waiting, 2 acting, 3 recovering, 4 done, 5 failed.
// Placeholder names.
class StateSCreatureDoAction : public ActionStateSCreature {
public:
    StateSCreatureDoAction();
    virtual void Update(SCreature* owner);
    virtual void Enter(SCreature* owner);
    virtual void Exit(SCreature* owner);
    virtual u8 V18();
    virtual void Start(SCreature* owner);      // slot 0x1C
    virtual void UpdateAct(SCreature* owner);  // slot 0x20
    virtual void UpdateRecover(SCreature* owner); // slot 0x24
    virtual bool IsBlocked(SCreature* owner);    // slot 0x28
    virtual void Fail(SCreature* owner);       // slot 0x2C
    virtual void Act(SCreature* owner) = 0;    // slot 0x30
    virtual void Finish(SCreature* owner);     // slot 0x34
    void FaceTarget(SCreature* owner);
    bool IsTargetGone(SCreature* owner);

    /* 0x04 */ ActionKey mKey;
    /* 0x10 */ s16 mTimer;
    /* 0x12 */ s16 mWait;
    /* 0x14 */ int mPhase;
    /* 0x18 */ int mMsgMode; // 0: tell the clients about a failure
};

s16 VariantB(int id, int kind); // Variants114DA4.cpp (the motion length here)

// Raises the guard. Placeholder names.
class StateSCreatureGuardStart : public StateSCreatureDoAction {
public:
    StateSCreatureGuardStart(SCreature* owner);
    virtual bool IsBlocked(SCreature* owner);
    virtual void Act(SCreature* owner);
    virtual int GetId();
};

// Cannot act (the reason is sent to the clients). Placeholder names.
class StateSCreatureCanNotAction : public StateSCreatureDoAction {
public:
    StateSCreatureCanNotAction(SCreature* owner, int reason, u16 target);
    virtual void Act(SCreature* owner);
    virtual int GetId();
    virtual bool IsBlocked(SCreature* owner);
    /* 0x1C */ int mReason;
};

// A monster swinging at nothing (its target is mTarget). Placeholder names.
class StateSMonsterMissSwing : public StateSCreatureDoAction {
public:
    StateSMonsterMissSwing(SCreature* owner, u16 target);
    virtual void Act(SCreature* owner);
    virtual int GetId();
    /* 0x1C */ u16 mTarget;
};

int ItemSubtype(int item); // (as in StateCC.h)

// An account player equipping or taking off an item. Placeholder names.
class StateSAccountPlayerEquip : public StateSCreatureDoAction {
public:
    StateSAccountPlayerEquip(SCreature* owner, u16 slot, u8 equip);
    virtual bool IsBlocked(SCreature* owner);
    virtual void Act(SCreature* owner);
    virtual int GetId();
    /* 0x1C */ u16 mSlot;
    /* 0x1E */ s8 mEquip;
};

// Escaping from a fight (a monster tries all 16 directions). Placeholder
// names.
class StateSCreatureEscape : public StateSCreatureDoAction {
public:
    StateSCreatureEscape(SCreature* owner, Angle dir);
    virtual bool IsBlocked(SCreature* owner);
    virtual void Act(SCreature* owner);
    virtual void Finish(SCreature* owner);
    virtual int GetId();
    /* 0x1C */ u8 unk1C[4];
    /* 0x20 */ Angle mDir;
    /* 0x24 */ s8 mEscaped;
};

// Standing still, ready to act. Placeholder names.
class StateSCreatureNormal : public ActionStateSCreature {
public:
    virtual void Update(SCreature* owner);
    virtual void Enter(SCreature* owner);
    virtual int GetId();
    /* 0x4 */ s16 mTimer;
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

// A creature whose HP reached zero: after a delay it dies (or a player is
// sent back), then it is removed. Phases: 0 done, 1 waiting, 2 dying,
// 3 removing. Placeholder names.
class AliveStateSCreatureHPZero : public AliveStateSCreature {
public:
    AliveStateSCreatureHPZero(s16 frames);
    virtual void Enter(SCreature* owner);
    virtual void Exit(SCreature* owner);
    virtual void Update(SCreature* owner);
    void Reset();
    void UpdateWait(SCreature* owner);
    void UpdateDying(SCreature* owner);
    void UpdateRemove(SCreature* owner);
    virtual int GetId();

    /* 0x04 */ FrameTimer mTimer;
    /* 0x0C */ s16 mWait;
    /* 0x10 */ int mPhase;
};

// A creature coming back to life after a delay. Placeholder names.
class AliveStateSCreatureRevive : public AliveStateSCreature {
public:
    AliveStateSCreatureRevive(int arg, s16 frames);
    virtual void Update(SCreature* owner);
    virtual int GetId();

    /* 0x04 */ int mArg;
    /* 0x08 */ FrameTimer mTimer;
    /* 0x10 */ int mPhase;
};

#endif
