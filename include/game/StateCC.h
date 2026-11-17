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
    int GetFrame(); // fn_3_5B040 (placeholder)
    u8 IsDone();
    void Stop();

    /* 0x00 */ u8 unk0[0xA];
    /* 0x0A */ s16 mTick; // 0 on the motion's first frame (placeholder)
    /* 0x0C */ u8 unkC[0x84];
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

// Parameters passed when an action hits a target (8 bytes; {1, 0x9C} by
// default). Placeholder names.
struct ActionParam {
    int a;
    int b;
};

// One target of an action (0x1C bytes); its object ID is at +4.
class ActionTarget {
public:
    ActionTarget();                                // CAbio_3.cpp
    ActionTarget& operator=(const ActionTarget& o); // CCreature.cpp
    void Apply(CCreature* actor, int frame, const ActionParam* param); // CAbio_2.cpp

    /* 0x00 */ u8 unk0[4];
    /* 0x04 */ u16 mId;
    /* 0x06 */ u8 unk6[0x16];
};

#define HANG() while (true) {}

// Up to 30 targets with a count and a checked index. The assignment
// operators are defined in MotionStateCCAction.cpp.
struct ActionTargetArray {
    /* 0x000 */ int mCount;
    /* 0x004 */ ActionTarget mItems[30];

    ActionTargetArray() { mCount = 0; }
    ActionTargetArray& operator=(const ActionTargetArray& o);
    ActionTarget& operator[](int i) {
        if (i >= mCount) {
            HANG();
        }
        return mItems[i];
    }
};

struct ActionTargetList : public ActionTargetArray {
    ActionTargetList& operator=(const ActionTargetList& o);
};

u8 IsActionBlocked(int value); // unk_010BF8.cpp (fn_3_10C44), placeholder name
CCreature* FindCreature(u16 id);        // by network object ID
void AngleBetween(f32* angle, CCreature* from, CCreature* to);

// An action motion: plays its motion, turns toward the first target (mode
// 1: by position, 2: creature to creature) and applies itself to every
// target (MotionStateCCAction.cpp).
class MotionStateCCAction : public MotionStateCCMES {
public:
    MotionStateCCAction(const ActionTargetList* targets, const ActionParam* param, int motion, int mode);
    virtual void Enter(CCreature* owner);
    virtual int GetId();
    void FaceTarget(CCreature* owner);
    void ApplyTargets(CCreature* owner);
    static void ApplyDefault(CCreature* actor, ActionTargetArray* targets);

    /* 0x098 */ ActionTargetList mTargets;
    /* 0x3E4 */ ActionParam mParam;
    /* 0x3EC */ int mMode;
};

// An action motion that also shows a message in the creature's speech
// balloon when it starts (MotionStateCCActionWithMsg.cpp).
class MotionStateCCActionWithMsg : public MotionStateCCAction {
public:
    MotionStateCCActionWithMsg(const ActionTargetList* targets, const ActionParam* param, int motion, int mode,
                               const void* message);
    virtual void Update(CCreature* owner);
    virtual int GetId();

    /* 0x3F0 */ const void* mMessage;
};

#endif
