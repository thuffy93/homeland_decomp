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
    virtual int GetId() { return 0; }           // slot 0x14; inline (weak copy in the first file that calls it)
    virtual int Unk18();                        // slot 0x18, 0 by default
    virtual void ShowMessage(CCreature* owner); // slot 0x1C; the base hangs (must be overridden)
};

// A motion's definition (0x80 bytes; gMotionDefs, 0x1B0 of them, several
// per motion: one per creature kind). MotionPlayer counts a copy's frame
// fields down as it plays. Placeholder names.
struct MotionSound {
    /* 0x0 */ int mId; // -1: none
    /* 0x4 */ s16 mDelay;
    /* 0x6 */ u8 mVolume;
};
struct MotionDef {
    /* 0x00 */ u8 mKind;   // the creature kind code it is for (0xFF: any)
    /* 0x02 */ s16 mFrame; // the action's frame
    /* 0x04 */ s16 mLength;
    /* 0x06 */ s16 mCameraFrames;
    /* 0x08 */ int mBandTopColor;
    /* 0x0C */ int mBandMiddleColor;
    /* 0x10 */ int mBandBottomColor;
    /* 0x14 */ u8 mShow; // bits 0-1: the weapon shown, 2-3: the shield
    /* 0x15 */ u8 mEffectMode;
    /* 0x16 */ u8 mEffect; // a creature effect at mEnd (0: none)
    /* 0x18 */ s16 mEnd;
    /* 0x1A */ s16 mEffectFrames;
    /* 0x1C */ u8 mEffects[2][0x14]; // EffectSpecs (Effect.h); mId -1: none
    /* 0x44 */ MotionSound mSounds[2];
    /* 0x54 */ int mColorSlot;
    /* 0x58 */ u8 mColorKeys[0x28]; // a colour fade (SampleColorKeys)
};

// Plays a motion (animation sequence) on a creature (MotionPlayer.cpp).
// Placeholder names.
class MotionPlayer {
public:
    MotionPlayer();
    ~MotionPlayer() {} // (inferred: see MotionStateCCreature.cpp)
    void Start(int motion, CCreature* creature);
    s16 GetFrame(); // the definition's mFrame
    int GetEndFrame(); // its mEnd
    s16 GetLength();   // its mLength
    // Callers narrow the result again (`s16 f = CurFrame();`), which leaves
    // an extsh before the second use.
    int CurFrame() const { return mCurFrame; }
    u8 IsDone();
    void Stop();
    // The copy of the definition being played.
    MotionDef* Def() { return (MotionDef*)&unk8; }

    /* 0x00 */ int mMotion;
    /* 0x04 */ int mIndex; // into gMotionDefs
    /* 0x08 */ u8 unk8[2]; // from here, a copy of the MotionDef
    /* 0x0A */ s16 mTick;  // its mFrame, counted down (0 on the action's frame)
    /* 0x0C */ u8 unkC[0x7C];
    /* 0x88 */ CCreature* mCreature;
    /* 0x8C */ s16 mCurFrame; // frames played
    /* 0x8E */ u8 unk8E[2];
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
    u32 b;
};

// Kind 0x2B target data: move to a point.
struct ActionMove {
    f32 mPos[2];
    f32 mAngle;
    u8 mStay;
};

// Base of the ActionTarget union members below: a user-declared (empty)
// assignment makes each member non-trivial, so the implicit
// ActionTarget::operator= copies every member field by field, as the
// original does (server STechniqueFeatDirectAttackNTimes; the POD members
// are folded into one 0x10-byte block copy, which is why mMove is first and
// no POD member is bigger).
struct ActionTargetData {
    ActionTargetData& operator=(const ActionTargetData&) { return *this; }
};

// The same with an empty copy constructor too, for the members the implicit
// ActionTarget copy constructor copies field by field after the union's
// 0x14-byte block (alone CAbio_2.cpp's copy): the header fields and the union
// members from unkM on. The members before it are only part of the block.
struct ActionTargetDataC {
    ActionTargetDataC() {}
    ActionTargetDataC(const ActionTargetDataC&) {}
    ActionTargetDataC& operator=(const ActionTargetDataC&) { return *this; }
};

// A float the copy constructor copies as a float and the assignment as a
// word: a class with a copy constructor of its own and no assignment
// (presumably an angle class; placeholder name).
struct ActionTargetFloat {
    f32 v;
    ActionTargetFloat() {}
    ActionTargetFloat(const ActionTargetFloat& o) { v = o.v; }
};

// The header fields, copied one by one too.
struct ActionTargetHead : ActionTargetDataC {
    /* 0x00 */ int mKind;
    /* 0x04 */ u16 mId;
    /* 0x06 */ u8 mFlags;
    /* 0x07 */ u8 unk7;
};

// One target of an action (0x1C bytes); its object ID is at +4. The union's
// member order and field types come from the server's copy; most members
// are unidentified (placeholder names).
class ActionTarget : public ActionTargetHead {
public:
    ActionTarget() { mFlags = 0; unk7 = 0; } // copy in CAbio_3.cpp
    void Apply(CCreature* actor, s16 frame, const ActionParam* param); // CAbio_2.cpp
    void Trigger(CCreature* actor) const;                               // fn_3_DA94 (placeholder)
    u8 IsHit();                                                         // fn_3_DA70 (placeholder)
    u16 GetId() const { return mId; }
    void Read(class mpsStream* stream); // fn_3_D48C (CAbio_2.cpp)

    /* 0x08 */ union {
        ActionMove mMove; // kind 0x2B
        struct : ActionTargetData {
            u8 mType;
            int mHp;
            int mDamage;
            u8 mCondition;
            u8 mDamageFlags;
        } unkA, unkB, unkC, unkD, unkE;
        struct : ActionTargetData {
            int mExp;
            int mTotalExp;
            s16 mHp;
            s16 mPower;
            int mMoney;
            int mTotalMoney;
        } unkF;
        struct : ActionTargetData {
            u8 mValue;
            u8 mDelta;
        } unkG, unkH, unkI, unkJ, unkK, unkL;
        struct : ActionTargetDataC {
            f32 mPosX;
            f32 mPosY;
            s16 mDamage;
            s16 mHp;
            s16 mSteps;
            u8 mId;
            u8 mCondition;
            u8 unk10;
            u8 mFlags;
            u8 mMoves;
        } unkM;
        struct : ActionTargetDataC {
            f32 mPosX;
            f32 mPosY;
            s16 mDamage;
            s16 mHp;
            s16 mSteps;
            u8 mDamageFlags;
            u8 mFlags;
            u8 mCondition;
            u8 unk11;
        } unkN;
        struct : ActionTargetDataC {
            f32 mPosX;
            f32 mPosY;
            ActionTargetFloat mFacing;
            u8 mFailed;
            u8 mReason;
        } unkO;
        struct : ActionTargetDataC {
            f32 mPosX;
            f32 mPosY;
            ActionTargetFloat mFacing;
            u8 mFailed;
        } unkP, unkQ, unkR;
        struct : ActionTargetDataC {
            f32 unk0;
            f32 unk4;
            u8 unk8;
        } unkS;
        struct : ActionTargetDataC {
            u8 mSuccess;
            ActionTargetFloat mFacing;
            f32 mPosX;
            f32 mPosY;
        } unkT;
        struct : ActionTargetDataC {
            s8 mHasFacing;
            f32 mFacing;
            f32 unk8;
        } mFace;
        struct : ActionTargetDataC {
            f32 mPosX;
            f32 mPosY;
            ActionTargetFloat mDir;
            u16 mIds[3]; // 0xFFFF: none
        } mClones; // doppelganger
        struct : ActionTargetDataC {
            f32 unk0;
            f32 unk4;
            u8 unk8;
        } unkU;
        // Views of the POD block (no code of their own in the copy).
        struct {
            u8 mParts[4]; // model parts to restore
            s8 mRevert;
        } mDisguise;
        struct {
            u8 mKind;
            s8 mLevel;
        } mField; // field feats
        u8 mRaw[0x10];
    };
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
    const ActionTarget& operator[](int i) const {
        if (i >= mCount) {
            HANG();
        }
        return mItems[i];
    }
};

struct ActionTargetList : public ActionTargetArray {
    ActionTargetList& operator=(const ActionTargetList& o);
    void Add(const ActionTarget& target); // fn_3_26440 (CCreature.cpp)
};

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

// A technique (feat, spell, ...) definition: main.dol 0x803?A678 table,
// 0x14 bytes per entry, IDs 1-0xFA. Placeholder names.
struct TechniqueInfo {
    /* 0x00 */ u8 unk0[0x10];
    /* 0x10 */ int mClass;
};

// A technique class (31 entries, 8 bytes). Flags: (f & 3) == 1 faces the
// target; (f & 0x3000) == 0x1000 with kind 1, or 0x40, lets it hit.
struct TechniqueClass {
    /* 0x0 */ const char* mName; // set by client Creature.cpp's __sinit
    /* 0x4 */ u16 mFlags;
    /* 0x6 */ u16 unk6;
};

extern const TechniqueInfo gTechniqueInfo[];
extern TechniqueClass gTechniqueClass[];

// Per-item kind data (6 bytes per item ID). Placeholder names.
struct ItemKind {
    /* 0x0 */ u8 mValue[2];
    /* 0x2 */ u8 mTechniqueClass;
    /* 0x3 */ u8 unk3;
    /* 0x4 */ u16 mFlags;
};
extern const ItemKind gItemKind[];
int ItemCategory(int item); // fn_3_154C (placeholder)
int ItemSubtype(int item);  // fn_3_15B8 (placeholder)

inline const TechniqueInfo& GetTechnique(int id) {
    if (id < 1 || id >= 0xFB) {
        HANG();
    }
    return gTechniqueInfo[id];
}

inline TechniqueClass& GetTechniqueClass(int cls) {
    if (cls >= 0x1F) {
        HANG();
    }
    return gTechniqueClass[cls];
}

// The flags alone, returned by value (the form the item and technique motions
// use; a reference return addresses the table differently).
inline u16 TechniqueClassFlags(int cls) {
    if (cls >= 0x1F) {
        HANG();
    }
    return gTechniqueClass[cls].mFlags;
}

// A technique motion: picks its motion from the technique ID and, for
// hitting techniques, starts the hit on the first target
// (MotionStateCCTechnique.cpp). GetHitFrame's default is defined with
// MotionStateCCFeatField.
class MotionStateCCTechnique : public MotionStateCCAction {
public:
    MotionStateCCTechnique(int technique, const ActionTargetList* targets);
    virtual void Enter(CCreature* owner);
    virtual int GetId();
    virtual s16 GetHitFrame(CCreature* owner, CCreature* target); // slot 0x20
    void Prepare(CCreature* owner);
    void ApplyTargetsAtHitFrame(CCreature* owner);
    int Technique() const { return mTechnique; }

    /* 0x3F0 */ int mTechnique;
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

// A technique that shows an operation message (MotionStateCCTechniqueOpMsg.cpp).
// Placeholder layout.
class MotionStateCCTechniqueOpMsg : public MotionStateCCTechnique {
public:
    MotionStateCCTechniqueOpMsg(int technique, const ActionTargetList* targets);
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual int GetId();
    void ShowOpMessage(CCreature* owner); // fn_3_48078: shows mMessage if any

    /* 0x3F4 */ u8 mHitMessage[0x3E];
    /* 0x432 */ char mMessage[0x3E];
};

// Using an item (MotionStateCCUseItem.cpp).
class MotionStateCCUseItem : public MotionStateCCAction {
public:
    MotionStateCCUseItem(int item, const ActionTargetList* targets);
    virtual void Enter(CCreature* owner);
    virtual int GetId();
    static void ShowWeapon(CCreature* owner);
    static void ShowShield(CCreature* owner, s16 start);

    /* 0x3F0 */ int mItem;
};

// Allocates a motion state for a creature (fn_3_3DA84). Placeholder.
void* operator new(u32 size, CCreature* owner);

// A clone made by MotionStateCCFeatDivide (MotionStateCCDivideMove.cpp):
// hidden until its frame, then appears at the leader and walks to its own
// spot in 15 steps.
class MotionStateCCDivideMove : public MotionStateCCMES {
public:
    MotionStateCCDivideMove(s16 appear, u16 leader, const Vec2& to) : MotionStateCCMES(0xE1) {
        mLeader = leader;
        mTo = to;
        mAppear = appear;
        mSteps = 15;
        mFrame = 0;
    }
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();

    /* 0x98 */ u16 mLeader;
    /* 0x9C */ Vec2 mFrom;
    /* 0xA4 */ Vec2 mTo;
    /* 0xAC */ s16 mAppear;
    /* 0xAE */ s16 mSteps;
    /* 0xB0 */ s16 mFrame;
};

#endif
