// A creature on the client (alone and client): its construction, stats as
// shown, model, motions, effects, conditions and the host's messages about
// it. Placeholder names throughout: the plain ones (HurtLook, StartGuard,
// ...) describe what the function does and are not original.
#ifdef MODULE_ALONE
#include "alone/CCreature.h"
#endif
#include "game/CCreature.h"
#include "game/StateCC.h"
#include "game/Camera.h"
#include "game/main/CellArray.h"
#include "game/common.h"
#include "game/Effect.h"
#include "game/StateCCP.h"
#include "game/NetMsg.h"

// A field of the creature by offset (for the fields not yet named).
#include "game/CreatureHeadTable.h"

// The camera's creature slots and area number (smaller in alone).
#include "game/MaxPlayers.h"
#ifdef MODULE_ALONE
#define CAMERA_PLAYER_SLOTS 0x12
#define CAMERA_AREA 0xC0
#else
#define CAMERA_PLAYER_SLOTS 0x23
#define CAMERA_AREA 0x104
#endif

#define CF(T, off) (*(T*)((u8*)this + (off)))
#define PF(p, T, off) (*(T*)((u8*)(p) + (off)))

extern "C" {
void SetupCreatureKind(CCreature* c, int type, int a, int b, const f32* facing); // Creature's init
void* memcpy(void* dst, const void* src, u32 n);
void AttachMotionBuffers(CCreature* c); // its motion buffer (CMyPlayer.cpp)
void CreateReflectSet(CCreature* c); // its reflect buffer (CMyPlayer.cpp)
void DestroyReflectSlots(CCreature* c);
void ExitCreatureMotion(CCreature* c);
u16 ObjArrayIdOf(CellArray* table, void* object); // the object's index (main.dol)
void ResetSentControl(CCreature* c);
void ArriveByEntrance(CCreature* c, int frames);
u8 LevelForExpChange(CCreature* c, int level, int oldExp, int exp); // the level for the experience
void GainLevels(CCreature* c, int levels, s16 frame);
}
extern u8 gTakeBackBalloon[]; // the shared balloon (placeholder)
extern u16 gFocusedCreatureId; // the creature using it (0xFFFF: none)
void DropFrames(int frames);
int CountNonPlayers();
#include "game/ObjArray.h" // the object table (CMyPlayer.cpp defines it)
extern ObjArray gObjectTable;

// The camera's creature slots (gCamera; main.dol). Client still has the
// function under a placeholder name.
#ifdef MODULE_ALONE
class Zone;
class SCreature;
int TakeZoneSlot(Zone* zone, SCreature* c, int from, int to); // ZoneSlots.cpp
#define TakeCameraSlot(c, from, to) TakeZoneSlot((Zone*)&gCamera, (SCreature*)(c), from, to)
#else
class SlotTable65 {
public:
    void Add(void* item, int lo, int hi);
};
#define TakeCameraSlot(c, from, to) ((SlotTable65*)&gCamera)->Add(c, from, to)
#endif

inline void CreatureInit(Creature* cr, int type, int a, int b, const f32* facing) {
    for (int i = 3; i-- > 0;) {
        (&cr->mFlags21)[i] = 0;
    }
    SetupCreatureKind((CCreature*)cr, type, a, b, facing);
}

CCreature::CCreature(u16 id, int type, int a, int b, int c, int d, s16 e, s16 f)
    : Creature(type, a, b, (const f32*)c), mCondition(this), mShownCondition(this), mBinds(0), mFlags36D(0), mReleased(0) {
    if (!((mFlags23 >> 4) & 1)) {
        mFacing2E8 = *(const f32*)c;
    }
    memcpy(&mFlags21, &d, 3);
    mHp = e;
    mPower = f;
    mId = id;
    mDeletePending = 0;
    mBobPhase = 0.0f;
    mTurning = 0;
    mWasTurning = 0;
    mHpDelay = 0;
    mDelayedHp = mHp;
    mDelayedPower = mPower;
    mDelayedMaxHp = GetMaxHp();
    mDelayedMaxPower = GetMaxPower();
    CCondition* now = &mCondition; // (the original keeps its address in a register)
    mShownCondition = *now;
    mDelayedExp = mExp;
    mExpDelay = 0;
    mDelayedLevel = mLevel;
    mLevelDelay = 0;
    mGuardFrames = 0;
    mNameShowCount = 0;
    mNameAlpha = 0;
    mForm = 0;
    for (u8 i = 0; i < 2; i++) {
        (&mHeldBy)[i] = 0xFFFF;
    }
    mMovingToHold = 0;
    mPullBlocked = 0;
    mHoldCount = 60;
    Balloon* balloon = GetBalloon();
    *(f32*)((u8*)balloon + 0x10) = -1.5f;
    mBeamNode = ObjArrayIdOf(&gObjectTable, this);
    mTurnFrames = 0;
    mTurnSpeed = 0.0f;
    mFacingHi = 31.415928f;
    mFacingLo = 31.415928f;
    if (mType & 0x10) {
        TakeCameraSlot(this, 0, CAMERA_PLAYER_SLOTS);
    } else {
        TakeCameraSlot(this, CAMERA_PLAYER_SLOTS, CAMERA_SLOTS);
    }
    mHeight = 0.0f;
    ResetSentControl(this);
    mSunk = 0;
    mDodgeFree = 1;
    mTurnFree = 1;
    mBlink = 0;
    mFade = 0.0f;
    mFadeStep = 0.0f;
    mShakeKind = 0;
    mReflect = 0;
    AttachMotionBuffers(this);
    CreateReflectSet(this);
}

// Creature's destructor (its vtable back in place).
#ifndef MODULE_ALONE // Creature's destructor is elsewhere in alone
#endif

CCreature::~CCreature() {
    if (!CF(s8, 0x3B4)) {
        while (true) {
        }
    }
}

// Deletes the creature.
extern "C" void DeleteCreature(CCreature* c) {
    c->V90();
    delete c;
}

// The host's state for a new creature: expression, knockback and frames.
extern "C" void ApplyNewCreatureHostState(CCreature* c, int anim, int expression, int knockback, f32 distance, f32 power, int frames) {
    c->mAnimOverride = anim;
    if (expression != -1) {
        c->SetExpression(expression, -1);
    }
    if (knockback) {
        c->Knockback(knockback, distance, power, -1);
    }
    DropFrames(frames);
    ArriveByEntrance(c, frames);
}

// Leaving the world: the field reflect ends, the buffers are freed, the
// camera forgets it and the model goes.
void CCreature::V90() {
    EndFieldReflect();
    DestroyReflectSlots(this);
    ExitCreatureMotion(this);
    int i = CAMERA_SLOTS;
    while (i-- != 0) {
        if (((CCreature**)&gCamera)[i] == this) {
            ((CCreature**)&gCamera)[i] = 0;
            break;
        }
    }
    if (mModel) {
        delete mModel;
        mModel = 0;
    }
    CF(u8, 0x3B4) = 1;
}

void* CCreature::operator new(unsigned long size) {
    if (CountNonPlayers() < 30) {
        return gObjectTable.Alloc(size);
    }
    return 0;
}

void CCreature::operator delete(void* p) {
    ObjArray* table = &gObjectTable;
    table->Free(table->IndexOf(p));
}

// The shared balloon while this creature uses it, else its own label.
Balloon* CCreature::GetBalloon() {
    if (gFocusedCreatureId == mId) {
        return (Balloon*)gTakeBackBalloon;
    }
    return (Balloon*)&mLabel;
}

// The HP set, shown after frames (now if 0).
extern "C" void SetHpShown(CCreature* c, s16 hp, s16 frames) {
    if (c->mHpDelay > 0) {
        c->mDelayedHp = c->mHp;
    }
    c->SetHp(hp);
    c->mHpDelay = frames;
    if (c->mHpDelay == 0) {
        c->mDelayedHp = c->mHp;
    }
}

// The power set, shown after frames (now if 0).
extern "C" void SetPowerShown(CCreature* c, s16 power, s16 frames) {
    c->mPower = power;
    c->mHpDelay = frames;
    if (c->mHpDelay == 0) {
        c->mDelayedPower = c->mPower;
    }
}

// How hurt it looks: 0 above half HP, 2 at a fifth or less, else 1.
extern "C" int HurtLook(CCreature* c) {
    s16 max = c->mDelayedMaxHp;
    s16 shown = c->mDelayedHp;
    if (shown > max / 2) {
        return 0;
    }
    int look = 2;
    if (shown > max / 5) {
        look = 1;
    }
    return look;
}

// The experience set: the level follows (shown after frames + 3).
extern "C" void SetExpShown(CCreature* c, int exp, s16 frames) {
    int old = c->mExp;
    c->mExp = exp;
    c->mExpDelay = frames;
    u8 level = c->mLevel;
    s16 later = frames + 3;
    u8 now = LevelForExpChange(c, level, old, c->mExp);
    if (now != c->mLevel) {
        GainLevels(c, now - c->mLevel, later);
    }
    if (c->mLevel != level) {
        c->mLevelDelay = later;
    }
}

// The experience set now (the level follows; the shown level too).
extern "C" void SetExpNow(CCreature* c, int exp) {
    int old = c->mExp;
    c->mExp = exp;
    c->mDelayedExp = exp;
    u8 now = LevelForExpChange(c, c->mLevel, old, c->mExp);
    if (now != c->mLevel) {
        GainLevels(c, now - c->mLevel, -1);
    }
    c->mDelayedLevel = c->mLevel;
}

extern "C" u8 SetBaseValue__FPvii(u8* level, u8 max, int delta); // raises or lowers a level within 1..max

// Levels gained: players get their stats.
extern "C" void GainLevels(CCreature* c, int levels, s16 frame) {
    if (c->mType & 0x10) {
        u8 old = c->mLevel;
        SetBaseValue__FPvii(&c->mLevel, 50, levels);
        c->SetStats(old, c->mLevel, frame);
    }
}

struct LevelStats {
    s16 mHp;
    s16 mMp;
    u8 mForce;
    u8 mAgility;
    u8 mMind;
    u8 pad;
};
void GetLevelStats(int cls, u8 level, LevelStats* out);
struct LevelUpInfo {
    /* 0x00 */ s16 mLife;
    /* 0x02 */ s16 mPower;
    /* 0x04 */ s16 mForce;
    /* 0x06 */ s16 mMind;
    /* 0x08 */ s16 mAgility;
    /* 0x0C */ int mTechCount;
    /* 0x10 */ u8 mTechs[0x30];
};
class CLevelUpCreature : public CCreature {
public:
    void GetLevelUp(LevelUpInfo* out, u8 from, u8 to);
};
extern "C" int TechniquesLearnedBetween(u8* techs, int kind, u8 from, u8 to); // techniques learned (placeholder)

// The gains between two levels.
void CLevelUpCreature::GetLevelUp(LevelUpInfo* out, u8 from, u8 to) {
    int kind = mModelId;
    LevelStats a;
    LevelStats b;
    GetLevelStats(kind, from, &a);
    GetLevelStats(kind, to, &b);
    out->mLife = b.mHp - a.mHp;
    out->mPower = b.mMp - a.mMp;
    out->mForce = b.mForce - a.mForce;
    out->mAgility = b.mAgility - a.mAgility;
    out->mMind = b.mMind - a.mMind;
    out->mTechCount = TechniquesLearnedBetween(out->mTechs, kind, from, to);
}

extern "C" void UpdateShownConditions(CCreature* c, u8 effects);

// Per frame: the shown HP, power and experience catch up after their delays.
extern "C" void UpdateShownStats(CCreature* c) {
    if (c->mHpDelay <= 0) {
        c->mDelayedHp = c->mHp;
        c->mDelayedPower = c->mPower;
        UpdateShownConditions(c, 1);
    }
    if (c->mHpDelay >= 0) {
        c->mHpDelay--;
    }
    if (c->mExpDelay <= 0) {
        c->mDelayedExp = c->mExp;
    }
    if (c->mExpDelay >= 0) {
        c->mExpDelay--;
    }
}

// A condition's look: its effect, a model flag and a sound (11 entries).
struct ConditionLook {
    /* 0x00 */ int mCondition;
    /* 0x04 */ s16 mModelFlag;
    /* 0x08 */ int mSound;
    /* 0x0C */ EffectSpec mEffect;
};
static const ConditionLook sConditionLooks[11] = {
    {0x0, 0, 0x96, {0x69F, 0, 0, 1.0f, 4, 0, 0, 0, 1, 1}},
    {0x1, 0x1E, 0x8A, {0x640, 0, 0, 1.0f, 5, 0, 0, 0, 0, 0}},
    {0x2, 0, 0x92, {0x68C, 0, 0, 1.0f, 0, 0, 0, 0, 0, 0}},
    {0x3, 0, 0x77, {0x592, 0, 0, 1.0f, 0, 0, 0, 1, 0, 0}},
    {0x4, 0x1A, 0xFB, {0x5FF, 0, 0, 1.0f, 5, 0, 0, 8, 0, 0}},
    {0x6, 0, 0x84, {0x5FF, 0, 0, 1.0f, 5, 0, 0, 4, 0, 0}},
    {0x7, 0, 0x91, {0x688, 0, 0, 1.0f, 5, 0, 0, 1, 1, 0}},
    {0x9, 0x14, 0x7A, {0x679, 0, 0, 1.0f, 5, 0, 0, 0, 0, 0}},
    {0xA, 0x14, 0x90, {0x679, 0, 0, 1.0f, 5, 0, 0, 0, 0, 0}},
    {0xB, 0, 0x9B, {0x6AF, 0, 0, 1.0f, 5, 0, 1, 0, 0, 0}},
    {0xC, 0, 0x9B, {0x6AF, 0, 0, 1.0f, 5, 0, 1, 0, 0, 0}},
};
extern "C" void PlaySoundAtPosition(int sound, const Vec3& pos, u8 volume, s16 a, u8 attenuate);

// The conditions shown catch up with the real ones: the new ones start
// their effects and sounds, and the shown set becomes the real one.
extern "C" void UpdateShownConditions(CCreature* c, u8 effects) {
    CCondition* real = (CCondition*)&c->mCondition;
    if (effects) {
        for (u32 i = 0; i < 11; i++) {
            const ConditionLook* look = &sConditionLooks[i];
            int cond = look->mCondition;
            if (cond == c->mShownCondition.mSlots[c->mShownCondition.Find(cond)]) {
                continue;
            }
            if (cond != real->mSlots[real->Find(cond)]) {
                continue;
            }
            EffectPtr<EffectCCr> effect;
            effect.Set(new (4) EffectCCr(&look->mEffect, c));
            if (look->mModelFlag > 0) {
                c->mModel->HideEffectFor(look->mModelFlag);
            }
            if (look->mSound != -1) {
                PlaySoundAtPosition(look->mSound, c->GetPosition(), 100, 0, 1);
            }
        }
        if (c->mShownCondition.mSlots[3] == 5 && real->mSlots[3] != 5) {
            c->mBlink = 0x11;
        }
    }
    if (c->mType == 0x4011) {
        if (c->mShownCondition.mSlots[0xD] != 0x17 && real->mSlots[0xD] == 0x17) {
            if (effects) {
                c->mFadeStep = 0.1f;
            } else {
                c->mFade = 1.0f;
            }
        } else if (c->mShownCondition.mSlots[0xD] == 0x17 && real->mSlots[0xD] != 0x17) {
            if (effects) {
                c->mFadeStep = -0.1f;
            } else {
                c->mFade = 0.0f;
            }
        }
    }
    c->mShownCondition = *real;
}

extern const char* const gMsgLevelUp; // "up to level %d!" (placeholder)
extern const char* const gMsgLevelDown; // "down to level %d!" (placeholder)
extern "C" int ItemFormat(char* buf, int size, const char* fmt, ...);

// The level changed: a message with the new level, and an effect if it rose.
void CCreature::V98(u8 from, u8 to) {
    char text[0x20];
    if (to > from) {
        EffectParam e;
        e.mId = 0x16;
        e.mDelay = 0;
        e.unk8 = 0xB7;
        StartEffect(&e);
        ItemFormat(text, 0x20, gMsgLevelUp, to);
    } else if (to < from) {
        ItemFormat(text, 0x20, gMsgLevelDown, to);
    }
    FloatText* ft = &mFloatText;
    ft->ShowDefault(text);
}

// The kind's variant: the maxima follow.
void CCreature::SetRank(s8 a) {
    mRank = a;
    mDelayedMaxHp = GetMaxHp();
    mDelayedMaxPower = GetMaxPower();
}

// Per frame: the shown level catches up after its delay.
extern "C" void UpdateShownLevel(CCreature* c) {
    if (c->mLevelDelay <= 0) {
        if (c->mLevel == c->mDelayedLevel) {
            return;
        }
        c->mDelayedMaxHp = c->GetMaxHp();
        c->mDelayedMaxPower = c->GetMaxPower();
        c->V98(c->mDelayedLevel, c->mLevel);
        c->mDelayedLevel = c->mLevel;
    }
    if (c->mLevelDelay > 0) {
        c->mLevelDelay--;
    }
}

extern CCreature* gLocalPlayer;
u8 CanSeeHidden(CCreature* c);
extern "C" {
u8 IsInChainOf__FP9CCreatureP9CCreature(CCreature* c, CCreature* viewer); // sees through its invisibility (placeholder)
u8 IsShownInBindView(void* view, CCreature* c);         // in the local player's view (placeholder)
u8 IsCreatureDrawnNow(CCreature* c);
}

static inline u8 IsLocalPlayer(CCreature* c) {
    u8 local = 0;
    if (c->mType == 0x4011 || c->mType == 0x4012) {
        local = 1;
    }
    return local;
}

// Whether the creature is drawn: not hidden, in view, and (unless the
// local player sees hidden things) not invisible or blinking off.
#pragma push
#pragma opt_propagation off
u8 IsDrawn(CCreature* c) {
    if (!c->FieldCheckB()) {
        return 0;
    }
    if (!c->FieldCheckA()) {
        return 0;
    }
    if (!IsCreatureDrawnNow(c)) {
        return 0;
    }
    CCreature* me = gLocalPlayer;
    if (!CanSeeHidden(me)) {
        if (!IsLocalPlayer(c) && c->mShownCondition.mSlots[3] == 5 && !IsInChainOf__FP9CCreatureP9CCreature(c, me)) {
            return 0;
        }
        u8 blink = c->mBlink;
        if (blink != 0) {
            u8 n = blink - 1;
            if (n < 9) {
                if (n % 3 == 0) {
                    return 0;
                }
            } else if ((n - 9) % 2 == 0) {
                return 0;
            }
        }
    }
    return 1;
}
#pragma pop

u8 CCreature::FieldCheckB() {
    s8 flags = mFlags36D;
    if ((flags & 1) || (flags & 2) || (flags & 4) || (flags & 8)) {
        return 0;
    }
    return 1;
}

u8 CCreature::FieldCheckA() {
    return IsShownInBindView((u8*)gLocalPlayer + 0x72C, this);
}


// In some states only the local players are drawn.
extern "C" u8 IsCreatureDrawnNow(CCreature* c) {
    u8 others = 1;
    if (PF(gLocalPlayer, u8, 0x308) != 6) {
        bool m = ((CControllablePlayer*)gLocalPlayer)->GetInputMode() == 13;
        if (!m) {
            others = 0;
        }
    }
    if (others && !IsLocalPlayer(c)) {
        return 0;
    }
    return 1;
}

// Players are friends of players (a named remote player only while it
// says so); monsters of monsters.
#pragma push
#pragma optimization_level 1
u8 CCreature::IsFriendOf(Creature* other_) {
    CCreature* other = (CCreature*)other_;
    u16 type = mType;
    if (type & 0x10) {
        if (other->mType == 0x4013 && PF(other, s8, 0x411)) {
            return PF(other, s8, 0x413) != 0;
        }
        return (other->mType >> 4) & 1;
    }
    if (type & 0x20) {
        return (other->mType >> 5) & 1;
    }
    return 0;
}
#pragma pop

extern "C" void SetCreatureGuard(CCreature* c, int a, s16 frame);

// An element taken on (shown from the frame); fire and ice stop a burning one.
extern "C" void TakeElement(CCreature* c, int element, s16 frame) {
    c->mCondition.Add(element);
    c->mHpDelay = frame;
    if ((element == 4 || element == 3) && (s8)c->mGuarding) {
        SetCreatureGuard(c, 0, frame);
    }
}

void CCreature::ShowFieldReflect(int kind, s16 frame) {
    mCondition.Drop(kind);
    mHpDelay = frame;
}

// Warping in and out (condition 0x19).
extern "C" void CreatureWarpConditionOn(CCreature* c, int condition) {
    if (condition == 0x19) {
        c->mWarpCount++;
    }
}

extern "C" void CreatureWarpConditionOff(CCreature* c, int condition) {
    if (condition == 0x19) {
        c->mWarpCount--;
    }
}

// The zone map (gCamera+0x108); its objects are the areas a creature may
// be blocked by.
static inline CameraField* ZoneField() {
    return (CameraField*)((u8*)&gCamera + CAM_OFS(0x108));
}
extern "C" u8 CanCreatureWalkTo(CCreature* c, const Vec2* pos, int a);

// The camera with its zone map as a member; the map's objects are the areas a
// creature may be blocked by.
struct CameraAreas {
    // One area (checked).
    FieldObject& At(u16 i) {
        if (!mField.mObjects) {
            HANG_CF();
        }
        if (i >= mField.mHead.mObjectCount) {
            HANG_CF();
        }
        return mField.mObjects[i];
    }

    /* 0x000 */ u8 unk0[CAM_OFS(0x108)];
    /* 0x108 */ CameraField mField;
};
static inline void CheckAreasLoaded() {
    if (!ZoneField()->mObjects) {
        HANG_CF();
    }
}
static inline void FlagAllAreas(const u32& flag) {
    CameraAreas* cam = (CameraAreas*)&gCamera;
    CheckAreasLoaded();
    for (u16 i = 0; i < cam->mField.mHead.mObjectCount; i++) {
        cam->At(i).mFlags |= flag;
    }
}
static inline void OpenArea(u16 area) {
    CameraAreas* cam = (CameraAreas*)&gCamera;
    CheckAreasLoaded();
    if (area >= cam->mField.mHead.mObjectCount) {
        HANG_CF();
    }
    cam->mField.mObjects[area].mFlags &= ~0x10;
}
static inline void BlockFlaggedAreas(const u32& blocked) {
    CameraAreas* cam = (CameraAreas*)&gCamera;
    CheckAreasLoaded();
    for (u16 i = 0; i < cam->mField.mHead.mObjectCount; i++) {
        if (cam->At(i).mFlags & 4) {
            cam->mField.mObjects[i].mFlags |= blocked;
        } else {
            cam->mField.mObjects[i].mFlags &= ~0x10;
        }
    }
}

// Whether the creature can stand with every area but one blocked; if
// not, the host is told (SCreature::TurnToRegion on the host). Each step takes
// its own handle on the camera.
extern "C" void ReportStuckInFieldObject(CCreature* c, u16 area) {
    static const u32 kBlocked = 0x10;
    Vec2 pos = c->mPos;
    if (c->mMover.mActive) {
        pos = *(Vec2*)&c->mMover;
    }
    FlagAllAreas(kBlocked);
    CanCreatureWalkTo(c, &pos, 3);
    OpenArea(area);
    bool blocked = !CanCreatureWalkTo(c, &pos, 3);
    BlockFlaggedAreas(kBlocked);
    if (blocked) {
        u16 id = c->mId;
        if (NetMsgBegin(0x15A)) {
            NetMsgWriteU16(id);
            NetMsgWriteU16(area);
            NetMsgEnd();
        }
    }
}

extern const char* const gMsgCannotUseNow; // (placeholders)
extern const char* const gMsgCannotUseHere0;
extern const char* const gMsgCannotUseHere1;

// Why an action can't be done (0-2).
extern "C" const char* CantActText(int reason) {
    switch (reason) {
    case 2:
        return gMsgCannotUseNow;
    case 0:
        return gMsgCannotUseHere0;
    case 1:
        return gMsgCannotUseHere1;
    }
    return 0;
}

extern "C" CCreature* ResolveRoot__FP9CCreature(CCreature* c); // the creature holding it (placeholder)

// The walk speed (a held creature moves at its holder's).
extern "C" f32 EffectiveWalkSpeed(CCreature* c) {
    if (c->V74() && !(c->mFlags21 & 0x80)) {
        c = ResolveRoot__FP9CCreature(c);
    }
    return c->WalkSpeed(c->mWalkMode);
}

void CCreature::SetModelFlag(u8 value) {
    if (mModel) {
        *((u8*)mModel + 0xBC6A) = value;
    }
}

extern "C" void SetCreatureModelReversed(CCreature* c, u8 value) {
    if (c->mModel) {
        *((u8*)c->mModel + 0xBC6B) = value;
    }
}

extern "C" u8 CanCreatureStandAt(CCreature* c, Camera* camera, const Vec2* pos, int a); // can stand at pos (placeholder)

extern "C" u8 CanCreatureWalkTo(CCreature* c, const Vec2* pos, int a) {
    return CanCreatureStandAt(c, &gCamera, pos, a);
}

// The control last sent: none, at the creature's place and facing.
extern "C" void ResetSentControl(CCreature* c) {
    c->mSentControl = 0;
    c->mSentPos.x = c->mPos.x;
    c->mSentPos.y = c->mPos.y;
    c->mSentFacing = c->mFacing;
}

// One-pointer holders (PointerSlot.cpp, CreatureRef.cpp).
struct PointerSlot {
    void Set(void* p);
    void* Get();

    void* mPtr;
};
struct CreatureRef {
    void Refresh();
    CCreature* mCreature;
};

#include "game/main/mpsStream.h"
// ManualMsgSender::Begin and Send (src/shared/net/ManualMsgSender.cpp), by their
// symbol names.
#define fn_3_368C Begin__15ManualMsgSenderFUs
#define fn_3_36A4 Send__15ManualMsgSenderFv
extern "C" {
mpsStream* fn_3_368C(void* sender, int id); // begins a manual message (CManualMsgSender)
void fn_3_36A4(void* sender);                // ends it
extern u8 gManualMsgSender[];
}

// Whether the creature has moved since its position was last sent.
static inline u8 SentPosDiffers(const CCreature* c) {
    u8 moved = 0;
    if (c->mSentPos.x != c->mPos.x || c->mSentPos.y != c->mPos.y) {
        moved = 1;
    }
    return moved;
}

// Sends the creature's control (and the chain it leads) when it changed.
// The facing is sent from a word copy of the sent facing.
// Identity inline: passing a value through it changes MWCC's register allocation (docs/guides/permuter.md).
template <class T> static inline T ReadRef(T& v) { return v; }
u8 CCreature::SetControl(int control, int b, int c, int d) {
    u8 changed = 0;
    if (!(u8)control || (u8)c) {
        mHoldCount = 60;
    }
    if ((u8)c) {
        mSentControl = control;
        changed = 1;
        mSentPos.x = *(f32*)((u8*)&mMover + 0);
        mSentPos.y = *(f32*)((u8*)&mMover + 4);
        mSentFacing = *(f32*)((u8*)&mMover + 8);
        goto done;
    }
    if (mMover.mActive) {
        goto done;
    }
    if ((u8)d || !V74()) {
        if (mSentControl != (u8)control || SentPosDiffers(this) || mSentFacing != mFacing) {
            mSentControl = control;
            changed = 1;
            mSentPos.x = mPos.x;
            mSentPos.y = mPos.y;
            mSentFacing = mFacing;
        }
    }
    if (V74()) {
        goto done;
    }
    {
        PointerSlot it;
        it.Set(this);
        CCreature* chain[CAMERA_SLOTS];
        u32 n = 0;
        while (it.mPtr) {
            chain[n] = (CCreature*)it.Get();
            if (n != 0) {
                if (PF(chain[n], s8, 0x368)) {
                    break;
                }
                changed = changed | chain[n]->SetControl(control, b, 0, 1);
            }
            ((CreatureRef*)&it)->Refresh();
            n++;
        }
        if ((u8)d || !changed) {
            goto done;
        }
        if (mSentControl) {
            if (n == 1) {
                u32 facing = CF(u32, 0x378);
                Vec2 pos = mSentPos;
                u16 id = ReadRef(mId);
                if (NetMsgBegin(0x138)) {
                    NetMsgWriteU16(id);
                    NetMsgWriteU8(b);
                    NetMsgWriteVec2(&pos);
                    NetMsgWriteFloatPtr((f32*)&facing);
                    NetMsgEnd();
                }
            } else {
                mpsStream* s = fn_3_368C(gManualMsgSender, 0x139);
                s->WriteS16(mId);
                s->WriteU8(b);
                s->WriteU32(n);
                for (u32 i = 0; i < n; i++) {
                    s->WriteVec2(&chain[i]->mSentPos.x);
                    s->WriteF32((const f32*)((u8*)chain[i] + 0x378));
                }
                fn_3_36A4(gManualMsgSender);
            }
        } else if (n == 1) {
            u32 facing = CF(u32, 0x378);
            Vec2 pos = mSentPos;
            u16 id = ReadRef(mId);
            if (NetMsgBegin(0x13A)) {
                NetMsgWriteU16(id);
                NetMsgWriteU8(b);
                NetMsgWriteVec2(&pos);
                NetMsgWriteFloatPtr((f32*)&facing);
                NetMsgEnd();
            }
        } else {
            mpsStream* s = fn_3_368C(gManualMsgSender, 0x13B);
            s->WriteS16(mId);
            s->WriteU8(b);
            s->WriteU32(n);
            for (u32 i = 0; i < n; i++) {
                s->WriteVec2(&chain[i]->mSentPos.x);
                s->WriteF32((const f32*)((u8*)chain[i] + 0x378));
            }
            fn_3_36A4(gManualMsgSender);
        }
    }
done:
    return changed;
}

// Faces an angle and locks the facing.
extern "C" void FaceAndLock(CCreature* c, const f32* angle) {
    c->mFlags23 &= ~0x10;
    if (!(c->mFlags23 & 0x10)) {
        c->mFacing = *angle;
    }
    if (!(c->mFlags23 & 0x10)) {
        c->mFacing2E8 = c->mFacing;
    }
    c->mFlags23 |= 0x10;
}

struct Angle {
    f32 value;
    bool Clamp(f32 lo, f32 hi);
    f32 Distance(const Angle& other) const;
    f32 Direction(const Angle& other) const;
};
f32 NormalizeAngle(f32 angle);
extern "C" f32 TurnSpeed(const CCreature* c);

// Turns the shown facing toward the facing at the turn speed (or over a
// set number of frames).
extern "C" void TurnShownFacing(CCreature* c) {
    f32 speed = TurnSpeed(c);
    c->mWasTurning = c->mTurning;
    f32 left = ((Angle*)&c->mFacing)->Distance(*(Angle*)&c->mFacing2E8);
    s16 frames = c->mTurnFrames;
    if (frames != 0) {
        if (frames > 0) {
            c->mTurnFrames--;
        }
        if (c->mTurnFrames == 0) {
            if (!(c->mFlags23 & 0x10)) {
                c->mFacing2E8 = c->mFacing;
            }
            c->mTurnSpeed = 0.0f;
        } else {
            f32 a = NormalizeAngle(c->mFacing2E8 + NormalizeAngle(speed));
            if (!(c->mFlags23 & 0x10)) {
                c->mFacing2E8 = a;
            }
        }
    } else if (left <= speed) {
        c->mTurnSpeed = 0.0f;
        c->mTurning = 0;
        if (0.0f != left && !(c->mFlags23 & 0x10)) {
            c->mFacing2E8 = c->mFacing;
        }
    } else {
        f32 dir = ((Angle*)&c->mFacing2E8)->Direction(*(Angle*)&c->mFacing);
        f32 a = NormalizeAngle(c->mFacing2E8 + NormalizeAngle(speed * dir));
        if (!(c->mFlags23 & 0x10)) {
            c->mFacing2E8 = a;
        }
    }
}


// The turn speed: set, or by kind (players and held creatures turn faster).
extern "C" f32 TurnSpeed(const CCreature* c) {
    f32 speed = c->mTurnSpeed;
    if (0.0f != speed) {
        return speed;
    }
    if (c->CanGuard()) {
        return 0.5235988f;
    }
    if (c->V74()) {
        return 0.17453293f;
    }
    if (c->mType == 0x4011 || c->mType == 0x4012) {
        return 0.5235988f;
    }
    if (c->mType == 0x4013 && !PF(c, s8, 0x411) && !PF(c, s8, 0x412)) {
        return 0.5235988f;
    }
    return 0.2617994f;
}

// Hovering: 0 off, 1 risen, 2 bobbing; the height keeps the creature where it is.
void CCreature::PlayLoopMotion(int motion) {
    f32 before = GroundHeight();
    mFlags21 |= 2;
    switch (motion) {
    case 1:
        mFlags21 |= 4;
        mFlags21 &= ~8;
        break;
    case 2:
        mFlags21 |= 4;
        mFlags21 |= 8;
        break;
    case 0:
        mFlags21 &= ~4;
        mFlags21 &= ~8;
        break;
    }
    mBobPhase = 0.0f;
    mHeight = before + mHeight - GroundHeight();
}

void CCreature::SnapToGround() {
    f32 before = GroundHeight();
    mFlags21 &= ~2;
    mFlags21 &= ~4;
    mFlags21 &= ~8;
    mHeight = before + mHeight - GroundHeight();
}

extern "C" {
double cos(double x);
double sin(double x);
Vec3* Vec2ToXZ(Vec3* out, const Vec2* pos); // a field point (main.dol)
f32 CreatureGroundYKeepCells(CCreature* c);
}

// The creature's position: its point, swaying when shaken, at its height.
Vec3 CCreature::GetPosition() {
    Vec3 p;
    Vec2ToXZ(&p, &mPos);
    if (mShakeKind == 1) {
        f32 c = cos(mShakePhase);
        p.x += mShakeSize * c;
    }
    f32 ground = GroundHeight();
    f32 h = CreatureGroundYKeepCells(this);
    p.y = h + ground;
    return p;
}


// The height above the ground (hovering and bobbing, and shaken).
f32 CCreature::GroundHeight() {
    f32 h = mHeight;
    s8 flags = mFlags21;
    if ((flags >> 1) & 1) {
        h += 5.0f;
        if (flags & 4) {
            f32 s = sin(mBobPhase);
            h += s * ((mFlags21 & 8) ? 1.5f : 0.5f);
        }
    }
    if (mShakeKind == 2) {
        h += mShakeSize * (f32)cos(mShakePhase);
    }
    return h;
}

extern "C" void SetHeldFacingArc(CCreature* c);

static inline bool NoneSet(const s8* flags, int count) {
    while (count--) {
        if (flags[count]) {
            return false;
        }
    }
    return true;
}

// Keeps a held or holding creature's facing within its allowed arc.
extern "C" void ClampHeldFacing(CCreature* c) {
    u8 bound = 0;
    if (c->V74() || c->V78()) {
        bound = 1;
    }
    if (!bound) {
        return;
    }
    bool free = NoneSet(&c->mBinds, 1) && !(c->mFlags21 & 0x80);
    if (!free) {
        return;
    }
    SetHeldFacingArc(c);
    if (31.415928f == c->mFacingLo) {
        return;
    }
    Angle a;
    a.value = c->mFacing;
    bool clamped = a.Clamp(c->mFacingLo, c->mFacingHi);
    if (!(c->mFlags23 & 0x10)) {
        c->mFacing = a.value;
    }
    if (clamped && !c->V74()) {
        c->SetFacing(NormalizeAngle(c->mFacingLo));
    }
}

// Whether the facing is within the allowed arc.
extern "C" bool FacingInArc(CCreature* c) {
    SetHeldFacingArc(c);
    if (31.415928f != c->mFacingLo) {
        Angle a;
        a.value = c->mFacing;
        return !a.Clamp(c->mFacingLo, c->mFacingHi);
    }
    return 1;
}

extern "C" f32 GetFieldGroundHeight(CameraField* field, const Vec3* pos, s16* cells, int* out); // the ground's height

// The ground's height at the creature (its cells remembered).
f32 CCreature::GroundY() {
    f32 y = 0.0f;
    CameraField* field = gCamera.GetField();
    if (field) {
        Vec3 p;
        Vec2ToXZ(&p, &mPos);
        int out = 0;
        y = GetFieldGroundHeight(field, &p, mCells, &out);
        if (mCells[0] == -1) {
            y = -1.0f;
        }
    }
    return y;
}

// The same, leaving the remembered cells alone.
extern "C" f32 CreatureGroundYKeepCells(CCreature* c) {
    f32 y = 0.0f;
    CameraField* field = gCamera.GetField();
    if (field) {
        Vec3 p;
        Vec2ToXZ(&p, &c->mPos);
        int out = 0;
        s16 cells[4];
        for (int i = 0; i < 4; i++) {
            cells[i] = c->mCells[i];
        }
        y = GetFieldGroundHeight(field, &p, cells, &out);
        if (cells[0] == -1) {
            y = -1.0f;
        }
    }
    return y;
}

// The ground's height at a point.
f32 GroundYAt(const Vec2* pos) {
    f32 y = 0.0f;
    CameraField* field = gCamera.GetField();
    if (field) {
        Vec3 p;
        Vec2ToXZ(&p, pos);
        int out = 0;
        s16 cells[4];
        for (int i = 0; i < 4; i++) {
            cells[i] = -1;
        }
        y = GetFieldGroundHeight(field, &p, cells, &out);
        if (cells[0] == -1) {
            y = -1.0f;
        }
    }
    return y;
}

void CreatureEffect(CCreature* c, int anim, u8 priority, int mode, bool hold, int arg, int speed);

// Sinks into the ground (or rises): the shadow and a player's shield follow.
extern "C" void SetSunk(CCreature* c, u8 on, u8 sound) {
    if (on) {
        CreatureEffect(c, 10, 2, 1, 0, 0, 1);
        c->mSunk = 1;
        c->mModel->SetShadow(1);
        if (c->mType & 0x10) {
            ((AppearanceCPlayer*)c->mModel)->SetShieldShow(1);
        }
        if (sound) {
            PlaySoundAtPosition(9, c->GetPosition(), 100, 0, 1);
        }
    } else {
        c->StopMotionEffect();
        c->mSunk = 0;
        c->mModel->SetShadow(0);
        if (c->mType & 0x10) {
            ((AppearanceCPlayer*)c->mModel)->SetShieldShow(0);
        }
    }
}

// A disguise: another model.
extern "C" void SetDisguise(CCreature* c, int model) {
    c->VBC();
    c->InitModel(model, 0);
}

void CCreature::SetForm(int form) {
    VBC();
    mForm = form;
    InitModel(form, 1);
}

extern "C" s8 gSpotlightsOn; // (placeholder)

// In areas 0x6B-0x6D and 0x80-0x81.

// A costume on (0x251, or 0x249 in some areas) or off.
void CCreature::SetCostume(int on) {
    int model = 0;
    if ((u8)on) {
        model = 0x251;
    }
    if (gSpotlightsOn) {
        switch (*(int*)((u8*)GetCamera() + CAMERA_AREA)) {
        case 0x6B:
        case 0x6C:
        case 0x6D:
        case 0x80:
        case 0x81:
            model = 0x249;
            break;
        }
    }
    VBC();
    InitModel(model, 2);
}

// Whether the creature wears the area's costume.
extern "C" u8 WearsAreaCostume(CCreature* c) {
    if (!gSpotlightsOn) {
        return 0;
    }
    if (((u8*)c->GetStatus())[0xB] != 0x10) {
        return 0;
    }
    switch (*(int*)((u8*)c->GetCamera() + CAMERA_AREA)) {
    case 0x6B:
    case 0x6C:
    case 0x6D:
    case 0x80:
    case 0x81:
        return 1;
    }
    return 0;
}

// Back to its own model and name.
void CCreature::ResetModel() {
    mForm = 0;
    VBC();
    InitModel(mModelId, 0);
    mLabel.SetText(GetName());
}

void CCreature::VBC() {
    while (true) {
    }
}

f32 GetDirAngle(s8 dir); // (main.dol)

// Builds the model at the creature (mode 2 keeps its facing).
void CCreature::InitModel(int model, int mode) {
    if (!mModel) {
        while (true) {
        }
    }
    Vec3 pos(mPos.x, 0.0f, mPos.y);
    f32 angle;
    if (mode == 2) {
        angle = mFacing;
    } else {
        angle = GetDirAngle(0);
    }
    if (!mModel->Setup(model, &pos, mode, angle)) {
        while (true) {
        }
    }
}


// Per frame: the model follows the creature, the label and balloon its
// head; the bobbing and the shaking run on.
void CCreature::UpdateModel() {
    if (mModel) {
        Vec3 p = GetPosition();
        if (mDodgeFree) {
            mModel->SetPosition(&p);
        }
        if (mTurnFree) {
            mModel->SetAngle(mFacing2E8);
        }
        mModel->V14();
        *(Vec3*)&mFloatText = p;
        *(Vec3*)((u8*)GetBalloon() + 0x18) = p;
        Vec3 head;
        mModel->HeadPosition(&head);
        p = head;
        *(Vec3*)((u8*)GetBalloon() + 0x4) = p;
    }
    if (((mFlags21 >> 1) & 1) && (mFlags21 & 4)) {
        mBobPhase += (mFlags21 & 8) ? 0.05235988f : 0.10471976f;
    }
    if (mShakeKind != 0) {
        f32 a = mShakePhase + 3.1415927f / mShakeSpeed;
        while (a < 0.0f) {
            a += 6.2831855f;
        }
        while (a > 6.2831855f) {
            a -= 6.2831855f;
        }
        mShakePhase = a;
        if (mShakeFrames >= 0 && --mShakeFrames <= 0) {
            mShakeKind = 0;
        }
    }
}

// Plays an animation on the creature's model.
void CreatureEffect(CCreature* c, int anim, u8 priority, int mode, bool hold, int arg, int speed) {
    c->mModel->PlayAnim(mode, anim, priority, hold, arg, speed);
}

void CCreature::StopMotionEffect() {
    if (mModel) {
        mModel->ClearFlag69();
    }
}

class MotionStateCCWarpOut : public MotionStateCCreature {
public:
    MotionStateCCWarpOut(int motion);
    u8 unk4[0x14];
};
class MotionStateCCCycloneOut : public MotionStateCCreature {
public:
    MotionStateCCCycloneOut();
    u8 unk4[0x10];
};
class MotionStateCCHoleOut : public MotionStateCCreature {
public:
    MotionStateCCHoleOut(int motion);
    u8 unk4[0x14];
};
class MotionStateCCGetouted : public MotionStateCCreature {
public:
    MotionStateCCGetouted(int motion);
    u8 unk4[0x1C];
};
extern "C" u8 CanCreatureWarpOut(CCreature* c);

// Leaving by a kind of exit: warp, cyclone, hole, or thrown out.
extern "C" void LeaveByExit(CCreature* c, int kind) {
    switch (kind) {
    case 1:
    case 6:
        c->ChangeMotion(new (c) MotionStateCCWarpOut(0xFF));
        break;
    case 2:
        if (CanCreatureWarpOut(c)) {
            c->ChangeMotion(new (c) MotionStateCCWarpOut(8));
        } else {
            c->ChangeMotion(new (c) MotionStateCCWarpOut(0xFF));
        }
        break;
    case 3:
        c->ChangeMotion(new (c) MotionStateCCCycloneOut);
        break;
    case 4:
    case 5:
        c->ChangeMotion(new (c) MotionStateCCHoleOut(0xFF));
        break;
    case 8:
        c->ChangeMotion(new (c) MotionStateCCGetouted(5));
        break;
    case 0:
    case 7:
    case 9:
        break;
    }
}

// Motion states made here (their own units). Sizes from the original's news.
#define MOTION_CLASS(Name, size, params)            \
    class Name : public MotionStateCCreature {      \
    public:                                         \
        Name params;                                \
        u8 unk4[(size) - 4];                        \
    };
MOTION_CLASS(MotionStateCCWarpIn, 0x14, ())
MOTION_CLASS(MotionStateCCCycloneIn, 0x14, ())
MOTION_CLASS(MotionStateCCHoleIn, 0x14, ())
MOTION_CLASS(MotionStateCCGetoutedIn, 0xC, (int motion))
MOTION_CLASS(MotionStateCCJumpOut, 0x24, (Vec2 from, Vec2 to))
MOTION_CLASS(MotionStateCCDroped, 0xC, ())
MOTION_CLASS(MotionStateCCGolemAceOut, 0x28, (const Vec2& from, const Vec2& to, s16 frames))
MOTION_CLASS(MotionStateCCUseToolBoomerang, 0x3FC, (int item, const ActionTargetList* targets))
MOTION_CLASS(MotionStateCCThrowItem, 0x3F0, (CCreature* owner, const ActionTargetList* targets, int item))
MOTION_CLASS(MotionStateCCUseItemHealWidely, 0x3F4, (int item, const ActionTargetList* targets))
MOTION_CLASS(MotionStateCCThrow, 0xAC, (CCreature* owner, int motion, const Vec2& to, f32 height, int frames))
MOTION_CLASS(MotionStateCCUseItemBigBraveSwordToDevil, 0x3F4, (int item, const ActionTargetList* targets))
MOTION_CLASS(MotionStateCCUseItemBigBraveSwordNormal, 0x3F4, (int item, const ActionTargetList* targets))
MOTION_CLASS(MotionStateCCUseItemShieldBigBrave, 0x3F4, (int item, const ActionTargetList* targets))

// Arriving by a kind of entrance.
extern "C" void ArriveByEntrance(CCreature* c, int kind) {
    switch (kind) {
    case 1:
    case 2:
    case 5:
    case 7:
        c->ChangeMotion(new (c) MotionStateCCWarpIn);
        break;
    case 3:
        c->ChangeMotion(new (c) MotionStateCCCycloneIn);
        break;
    case 4:
    case 6:
        c->ChangeMotion(new (c) MotionStateCCHoleIn);
        break;
    case 8:
        c->ChangeMotion(new (c) MotionStateCCGetoutedIn(5));
        break;
    case 9:
        c->ChangeMotion(new (c) MotionStateCCJumpOut(c->mPos, c->mPos));
        break;
    case 0xA:
        c->ChangeMotion(new (c) MotionStateCCDroped);
        break;
    case 0xD:
        c->ChangeMotion(new (c) MotionStateCCGolemAceOut(Vec2(c->mPos), Vec2(c->mPos), 30));
        break;
    case 0xC: {
        CCreature* me = gLocalPlayer;
        if (me) {
            c->ChangeMotion(new (c) MotionStateCCJumpOut(me->mPos, c->mPos));
        }
        break;
    }
    }
}

// Using an item: its motion by item.
extern "C" void StartItemMotion(CCreature* c, int item, const ActionTargetList* targets) {
    switch (item) {
    case 0x93:
    case 0x94:
    case 0x95:
    case 0x96:
    case 0x97:
        c->ChangeMotion(new (c) MotionStateCCUseToolBoomerang(item, targets));
        break;
    case 0x7A:
    case 0x7B:
    case 0x7C:
    case 0x7D:
    case 0x7F:
    case 0x80:
    case 0x81:
    case 0x82:
    case 0x83:
    case 0x8B:
    case 0x8C:
    case 0x98:
        c->ChangeMotion(new (c) MotionStateCCThrowItem(c, targets, item));
        break;
    case 0x7E:
        c->ChangeMotion(new (c) MotionStateCCUseItemHealWidely(item, targets));
        break;
    case 0x78:
    case 0x79:
        u16 id = (*targets)[0].mId;
        if (id == c->mId) {
            ActionParam param;
            param.a = 2;
            param.b = 0x79;
            ActionTarget t((*targets)[0]);
            t.Apply(c, 0, &param);
        } else {
            c->ChangeMotion(new (c) MotionStateCCUseItem(item, targets));
        }
        break;
    case 0x8A:
        if (*((u8*)&(*targets)[0] + 0x8) == 0) {
            Vec2 to;
            to.x = *(f32*)((u8*)targets + 0x10);
            to.y = *(f32*)((u8*)targets + 0x14);
            c->ChangeMotion(new (c) MotionStateCCThrow(c, 0xF6, to, 0.0f, 30));
        } else {
            c->ChangeMotion(new (c) MotionStateCCUseItem(item, targets));
        }
        break;
    case 0x33:
        if (targets->mCount == 1 && (*targets)[0].mKind == 0x3E) {
            c->ChangeMotion(new (c) MotionStateCCUseItemBigBraveSwordToDevil(item, targets));
        } else {
            c->ChangeMotion(new (c) MotionStateCCUseItemBigBraveSwordNormal(item, targets));
        }
        break;
    case 0x55:
        c->ChangeMotion(new (c) MotionStateCCUseItemShieldBigBrave(item, targets));
        break;
    default:
        c->ChangeMotion(new (c) MotionStateCCUseItem(item, targets));
        break;
    }
}

// Technique motions (their own units). Inline ones only set their vtable
// after the technique's; sizes from the original's news.
#define TECH_CLASS(Name, Base, size, params)        \
    class Name : public Base {                      \
    public:                                         \
        Name params;                                \
        u8 pad[(size) - sizeof(Base)];              \
    };
#define TECH_CLASS0(Name, Base, params)             \
    class Name : public Base {                      \
    public:                                         \
        Name params;                                \
    };
#define TECH_INLINE(Name, Base, size)                                                      \
    class Name : public Base {                                                             \
    public:                                                                                \
        Name(int technique, const ActionTargetList* targets) : Base(technique, targets) {} \
        virtual int GetId();                                                               \
        u8 pad[(size) - sizeof(Base)];                                                     \
    };
#define TECH_INLINE0(Name, Base)                                                           \
    class Name : public Base {                                                             \
    public:                                                                                \
        Name(int technique, const ActionTargetList* targets) : Base(technique, targets) {} \
        virtual int GetId();                                                               \
    };
#define TL (int technique, const ActionTargetList* targets)
class MotionStateCCFeatHeal : public MotionStateCCTechnique {
public:
    MotionStateCCFeatHeal(int technique, const ActionTargetList* targets) : MotionStateCCTechnique(technique, targets) {}
    virtual int GetId();
    static void HealNow(CCreature* actor, ActionTargetList* targets);
};
TECH_INLINE0(MotionStateCCTechHealWidely, MotionStateCCTechnique)
class MotionStateCCSpellLightning : public MotionStateCCTechnique {
public:
    MotionStateCCSpellLightning(int technique, const ActionTargetList* targets) : MotionStateCCTechnique(technique, targets) {}
    virtual int GetId();
    static void Strike(CCreature* caster, int technique, ActionTargetArray* targets);
};
TECH_INLINE0(MotionStateCCSpellFire, MotionStateCCTechnique)
TECH_INLINE0(MotionStateCCSpellBlast, MotionStateCCTechnique)
TECH_INLINE0(MotionStateCCSpellFrost, MotionStateCCTechnique)
TECH_INLINE0(MotionStateCCSpellPlasmaDash, MotionStateCCTechnique)
TECH_CLASS0(MotionStateCCSpellDevilCurse, MotionStateCCTechnique, TL)
TECH_CLASS(MotionStateCCFeatBlowAround, MotionStateCCTechnique, 0x3F8, TL)
TECH_INLINE(MotionStateCCSpellAbsorb, MotionStateCCTechnique, 0x400)
TECH_INLINE0(MotionStateCCSpellWideDefault, MotionStateCCTechnique)
TECH_INLINE0(MotionStateCCFeatBlock, MotionStateCCTechnique)
TECH_CLASS0(MotionStateCCFeatPenetrateGuardAttack, MotionStateCCTechnique, (CCreature* owner, const ActionTargetList* targets))
TECH_CLASS0(MotionStateCCFeatUnfailingAttack, MotionStateCCTechnique, (CCreature* owner, const ActionTargetList* targets))
TECH_CLASS0(MotionStateCCFeatRemoteAttack, MotionStateCCTechnique, TL)
TECH_CLASS0(MotionStateCCFeatAttackTwice, MotionStateCCTechnique, TL)
TECH_CLASS0(MotionStateCCFeatCombo, MotionStateCCTechnique, TL)
TECH_CLASS(MotionStateCCFeatTransform, MotionStateCCTechnique, 0x3F8, TL)
TECH_CLASS(MotionStateCCFeatRevertDisguise, MotionStateCCTechnique, 0x3F8, TL)
TECH_CLASS0(MotionStateCCFeatConceal, MotionStateCCTechnique, TL)
TECH_CLASS0(MotionStateCCFeatTeletransport, MotionStateCCTechnique, TL)
TECH_CLASS(MotionStateCCFeatSearchTreasure, MotionStateCCTechnique, 0x3F8, TL)
TECH_CLASS(MotionStateCCFeatField, MotionStateCCTechnique, 0x408, TL)
TECH_INLINE0(MotionStateCCFeatExploitToRecover, MotionStateCCTechnique)
TECH_CLASS0(MotionStateCCFeatExploitToRecoverLifePow, MotionStateCCTechnique, (CCreature* owner, int technique, const ActionTargetList* targets))
TECH_CLASS0(MotionStateCCFeatExploitToRevival, MotionStateCCTechnique, (CCreature* owner, int technique, const ActionTargetList* targets))
TECH_INLINE0(MotionStateCCFeatExchangeLife, MotionStateCCTechnique)
TECH_INLINE0(MotionStateCCFeatColdBreathRemotely, MotionStateCCTechnique)
TECH_CLASS0(MotionStateCCFeatZapWidely, MotionStateCCTechnique, TL)
TECH_CLASS0(MotionStateCCFeatBarrage, MotionStateCCTechnique, TL)
TECH_CLASS(MotionStateCCFeatSentinelBeam, MotionStateCCTechnique, 0x408, TL)
TECH_CLASS(MotionStateCCFeatSentinelZapWidely, MotionStateCCTechnique, 0x3F8, TL)
TECH_CLASS(MotionStateCCFeatSentinelFlash, MotionStateCCTechnique, 0x3F8, TL)
TECH_CLASS(MotionStateCCFeatSpotRadiation, MotionStateCCTechnique, 0x3F8, TL)
TECH_INLINE(MotionStateCCFeatThroughWall, MotionStateCCTechnique, 0x3F8)
TECH_INLINE(MotionStateCCSpellDoppelganger, MotionStateCCTechnique, 0x400)
TECH_INLINE(MotionStateCCFeatDivide, MotionStateCCTechniqueOpMsg, 0x484)
TECH_CLASS0(MotionStateCCFeatRockstoneWidely, MotionStateCCTechnique, TL)
TECH_INLINE0(MotionStateCCFeatSlashAround, MotionStateCCTechnique)
TECH_INLINE0(MotionStateCCFeatEarthquake, MotionStateCCTechnique)
TECH_INLINE(MotionStateCCFeatHighJumpKick, MotionStateCCTechnique, 0x40C)
TECH_INLINE(MotionStateCCFeatWarp, MotionStateCCTechnique, 0x404)
TECH_INLINE0(MotionStateCCFeatRedirectCreature, MotionStateCCTechnique)

class MotionStateCCDevilTransform : public MotionStateCCreature {
public:
    MotionStateCCDevilTransform(s8 toDevil);
    u8 unk4[4];
};

// A shot: its effect, then how it hits.
struct TechShotSpec {
    EffectSpec mSpec;
    int mShotA;
    u32 mDelay;
};
class MotionStateCCTechShot : public MotionStateCCTechnique {
public:
    MotionStateCCTechShot(int technique, const ActionTargetList* targets, const TechShotSpec& spec)
        : MotionStateCCTechnique(technique, targets), mShot(spec) {}
    virtual int GetId();
    TechShotSpec mShot;
};

struct TechBeamSpec {
    EffectSpec mSpec;
    int mBeamA;
};
class MotionStateCCTechBeam : public MotionStateCCTechniqueOpMsg {
public:
    MotionStateCCTechBeam(int technique, const ActionTargetList* targets, const TechBeamSpec& spec)
        : MotionStateCCTechniqueOpMsg(technique, targets), mBeam(spec) {}
    virtual int GetId();
    TechBeamSpec mBeam;
};

#define CHANGE(expr) c->ChangeMotion(expr)

// Doing a technique: its motion by technique.
extern "C" void StartTechniqueMotion(CCreature* c, int technique, const ActionTargetList* targets) {
    switch (technique) {
    case 0x5:
    case 0x6:
    case 0x7:
    case 0xA:
    case 0xB:
    case 0xA1:
    case 0xA2:
        c->mMotions.Change(new (c) MotionStateCCFeatHeal(technique, targets));
        break;
    case 0x8:
    case 0x9:
    case 0xB3:
    case 0xB4:
        c->mMotions.Change(new (c) MotionStateCCTechHealWidely(technique, targets));
        break;
    case 0xBA:
    case 0xBB:
    case 0xBC:
    case 0xBD:
    case 0xBE:
    case 0xF2:
    case 0xF3:
        CHANGE(new (c) MotionStateCCSpellLightning(technique, targets));
        break;
    case 0x97:
    case 0x98:
    case 0x99:
        MotionStateCCSpellLightning::Strike(c, technique, (ActionTargetArray*)targets);
        break;
    case 0x9C:
        MotionStateCCAction::ApplyDefault(c, (ActionTargetArray*)targets);
        break;
    case 0x9A:
    case 0x9B:
        MotionStateCCFeatHeal::HealNow(c, (ActionTargetList*)targets);
        break;
    case 0xB5:
    case 0xB6:
    case 0xB7:
    case 0xB8:
    case 0xB9:
    case 0xF1:
        CHANGE(new (c) MotionStateCCSpellFire(technique, targets));
        break;
    case 0xC1:
    case 0xC2:
    case 0xC3:
    case 0xF4:
        CHANGE(new (c) MotionStateCCSpellBlast(technique, targets));
        break;
    case 0xC4:
        CHANGE(new (c) MotionStateCCSpellFrost(technique, targets));
        break;
    case 0xE2:
        CHANGE(new (c) MotionStateCCSpellPlasmaDash(0xE2, targets));
        break;
    case 0xF0:
        CHANGE(new (c) MotionStateCCSpellDevilCurse(technique, targets));
        break;
    case 0x1D:
        CHANGE(new (c) MotionStateCCFeatBlowAround(technique, targets));
        break;
    case 0xC9:
    case 0xCA:
    case 0xCB:
    case 0xCC:
        CHANGE(new (c) MotionStateCCSpellAbsorb(technique, targets));
        break;
    case 0xD1:
    case 0xD3:
    case 0xD5:
    case 0xD8:
    case 0xD9:
    case 0xDB:
        CHANGE(new (c) MotionStateCCSpellWideDefault(technique, targets));
        break;
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x17:
    case 0xA3:
        CHANGE(new (c) MotionStateCCFeatBlock(technique, targets));
        break;
    case 0x18:
        CHANGE(new (c) MotionStateCCFeatPenetrateGuardAttack(c, targets));
        break;
    case 0x28:
        CHANGE(new (c) MotionStateCCFeatUnfailingAttack(c, targets));
        break;
    case 0x2A:
    case 0xAA:
        CHANGE(new (c) MotionStateCCFeatRemoteAttack(technique, targets));
        break;
    case 0x61:
        CHANGE(new (c) MotionStateCCFeatAttackTwice(technique, targets));
        break;
    case 0x62:
    case 0x63:
    case 0x64:
        CHANGE(new (c) MotionStateCCFeatCombo(technique, targets));
        break;
    case 0x37:
    case 0x38:
    case 0x39:
    case 0x3A:
    case 0x3B:
    case 0x3C:
    case 0x3D:
    case 0x3E:
        CHANGE(new (c) MotionStateCCFeatTransform(technique, targets));
        break;
    case 0x3F:
    case 0x40:
        CHANGE(new (c) MotionStateCCFeatRevertDisguise(technique, targets));
        break;
    case 0x42:
        CHANGE(new (c) MotionStateCCFeatConceal(technique, targets));
        break;
    case 0x20:
        CHANGE(new (c) MotionStateCCFeatTeletransport(technique, targets));
        break;
    case 0x22:
        CHANGE(new (c) MotionStateCCFeatSearchTreasure(technique, targets));
        break;
    case 0x2B:
    case 0x2C:
    case 0x2D:
    case 0x2E:
    case 0x2F:
    case 0x30:
    case 0x9E:
        CHANGE(new (c) MotionStateCCFeatField(technique, targets));
        break;
    case 0x32:
        CHANGE(new (c) MotionStateCCFeatExploitToRecover(technique, targets));
        break;
    case 0x33:
        CHANGE(new (c) MotionStateCCFeatExploitToRecoverLifePow(c, technique, targets));
        break;
    case 0x34:
    case 0xA0:
        CHANGE(new (c) MotionStateCCFeatExploitToRevival(c, technique, targets));
        break;
    case 0x35:
        {
            TechShotSpec spec = {{0x653, 0, -1, 1.0f, 9, 0, 1, 3, 0, 0}, 4, 10};
            CHANGE(new (c) MotionStateCCTechShot(technique, targets, spec));
        }
        break;
    case 0x36:
        {
            TechShotSpec spec = {{0x651, 0, -1, 1.0f, 9, 0, 1, 5, 0, 0}, 4, 10};
            CHANGE(new (c) MotionStateCCTechShot(technique, targets, spec));
        }
        break;
    case 0x8F:
        CHANGE(new (c) MotionStateCCFeatExchangeLife(technique, targets));
        break;
    case 0x5C:
    case 0x65:
    case 0x66:
    case 0x67:
    case 0x68:
        {
            TechBeamSpec spec = {{0x58D, 0, 10, 1.0f, 9, 2, 1, 6, 0, 0}, 4};
            switch (technique) {
            case 0x65:
                spec.mSpec.mVariant = 2;
                spec.mSpec.mDuration = 13;
                break;
            case 0x66:
                spec.mSpec.mVariant = 5;
                spec.mSpec.mDuration = 13;
                break;
            case 0x67:
                spec.mSpec.mVariant = 0;
                spec.mSpec.mDuration = 13;
                break;
            case 0x68:
                spec.mSpec.mVariant = 1;
                spec.mSpec.mDuration = 13;
                break;
            }
            CHANGE(new (c) MotionStateCCTechBeam(technique, targets, spec));
        }
        break;
    case 0x1F:
    case 0x27:
    case 0x45:
    case 0x46:
    case 0x47:
    case 0x48:
    case 0x49:
    case 0x4A:
    case 0x4B:
    case 0x4C:
    case 0x4D:
    case 0x4E:
    case 0x4F:
    case 0x50:
    case 0x52:
    case 0x53:
    case 0x54:
    case 0x56:
    case 0x57:
    case 0x58:
    case 0x5A:
    case 0x5B:
    case 0x5E:
    case 0x5F:
    case 0x60:
    case 0x69:
    case 0x6A:
    case 0x6B:
    case 0x6C:
    case 0x6D:
    case 0x6E:
    case 0x6F:
    case 0x70:
    case 0x72:
    case 0x73:
    case 0x74:
    case 0x75:
    case 0x76:
    case 0x77:
    case 0x78:
    case 0x79:
    case 0x7A:
    case 0x7B:
    case 0x7C:
    case 0x7D:
    case 0x7E:
    case 0x7F:
    case 0x80:
    case 0x81:
    case 0x82:
    case 0x89:
    case 0x90:
        CHANGE(new (c) MotionStateCCTechniqueOpMsg(technique, targets));
        break;
    case 0x59:
        CHANGE(new (c) MotionStateCCFeatColdBreathRemotely(technique, targets));
        break;
    case 0x83:
        CHANGE(new (c) MotionStateCCFeatZapWidely(technique, targets));
        break;
    case 0x84:
        CHANGE(new (c) MotionStateCCFeatBarrage(technique, targets));
        break;
    case 0x85:
        CHANGE(new (c) MotionStateCCFeatSentinelBeam(technique, targets));
        break;
    case 0x86:
        CHANGE(new (c) MotionStateCCFeatSentinelZapWidely(technique, targets));
        break;
    case 0x87:
        CHANGE(new (c) MotionStateCCFeatSentinelFlash(technique, targets));
        break;
    case 0x88:
        CHANGE(new (c) MotionStateCCFeatSpotRadiation(technique, targets));
        break;
    case 0x5D:
        CHANGE(new (c) MotionStateCCFeatThroughWall(technique, targets));
        break;
    case 0xEE:
    case 0xEF:
        CHANGE(new (c) MotionStateCCSpellDoppelganger(technique, targets));
        break;
    case 0x8E:
        CHANGE(new (c) MotionStateCCFeatDivide(technique, targets));
        break;
    case 0x8C:
    case 0x8D:
        CHANGE(new (c) MotionStateCCFeatRockstoneWidely(technique, targets));
        break;
    case 0x29:
    case 0xAF:
        CHANGE(new (c) MotionStateCCFeatSlashAround(technique, targets));
        break;
    case 0x91:
        CHANGE(new (c) MotionStateCCFeatEarthquake(technique, targets));
        break;
    case 0x92:
        CHANGE(new (c) MotionStateCCFeatHighJumpKick(technique, targets));
        break;
    case 0x95:
        CHANGE(new (c) MotionStateCCFeatWarp(technique, targets));
        break;
    case 0x94:
        CHANGE(new (c) MotionStateCCFeatRedirectCreature(technique, targets));
        break;
    case 0x93:
        CHANGE(new (c) MotionStateCCDevilTransform(1));
        break;
    case 0x71:
        break;
    default:
        CHANGE(new (c) MotionStateCCTechnique(technique, targets));
        break;
    }
}

template <>
void TState<CCreature>::Enter(CCreature* owner) {
}

template <>
void TState<CCreature>::Exit(CCreature* owner) {
}

void CCreature::ChangeMotion(MotionStateCCreature* state) {
    mMotions.Change(state);
}

void CCreature::ToIdleMotion() {
    mMotions.Change(0);
}

extern "C" void* ObjArrayFindById(void* objects, u16 id); // an object by ID (main.dol)

// The creature it is held by (0) or holds (1).
extern "C" CCreature* GetLinkedCreature(const CCreature* c, u8 which) {
    return (CCreature*)ObjArrayFindById(&gObjectTable, (&c->mHeldBy)[which]);
}

// Whether the creature sees hidden things (a buff, or a sharp enough eye).
u8 CanSeeHidden(CCreature* c) {
    u8 sees = 0;
    if ((c->mBuffs & 0x8000) || c->mFade >= 0.5f) {
        sees = 1;
    }
    return sees;
}

// Whether the creature is hidden from the local player.
extern "C" u8 HiddenFromLocal(CCreature* c) {
    u8 hidden = 0;
    CCreature* me = gLocalPlayer;
    if ((!me || !CanSeeHidden(me)) && c->mShownCondition.mSlots[3] == 5) {
        hidden = 1;
    }
    return hidden;
}

// Holds another creature.
void CCreature::VC8(CCreature* other, u8 effect) {
    const u16 node = other->mBeamNode;
    VC4(1, node);
    const u16 mine = mBeamNode;
    other->VC4(0, mine);
    other->mPullBlocked = 0;
    other->mHoldCount = 60;
    const u16 held = other->mBeamNode; // (read again after the calls, as the original does)
    mModel->Hold(held, effect);
    if (mType & 0x10) {
        ((CPlayer*)this)->V100(0);
    }
    if (other->mType & 0x10) {
        ((CPlayer*)other)->V100(0);
    }
}

extern "C" void OnCreatureLetGo(CCreature* c, bool held, bool holding);

// Lets go: of the creature holding it, and of the one it holds.
#pragma push
#pragma optimization_level 2
extern "C" void UnlinkCreature(CCreature* c, bool held, bool holding) {
    if (held) {
        CCreature* holder = GetLinkedCreature(c, 0);
        if (!holder) {
            while (true) {
            }
        }
        if (holder->mHolding != c->mBeamNode) {
            while (true) {
            }
        }
        c->VC4(0, 0xFFFF);
        holder->VC4(1, 0xFFFF);
        u16 node = c->mBeamNode;
        holder->mModel->Detach(node);
        OnCreatureLetGo(holder, 0, 1);
    }
    if (holding) {
        CCreature* other = GetLinkedCreature(c, 1);
        if (!other) {
            while (true) {
            }
        }
        if (other->mHeldBy != c->mBeamNode) {
            while (true) {
            }
        }
        c->VC4(1, 0xFFFF);
        other->VC4(0, 0xFFFF);
        u16 node = other->mBeamNode;
        c->mModel->Detach(node);
        OnCreatureLetGo(other, 1, 0);
    }
    OnCreatureLetGo(c, held, holding);
}
#pragma pop

void CCreature::SetFlagPair(int index, int on) {
    if ((u32)index >= 2) {
        while (true) {
        }
    }
    if ((u8)on) {
        ((u8*)&mBinds)[(u32)index >> 3] |= 1 << (index & 7);
    } else {
        ((u8*)&mBinds)[(u32)index >> 3] &= ~(1 << (index & 7));
    }
    mModel->UpdateBind(0);
}

// Whether the creature can be led (a free-standing monster; placeholder
// name). The body is an inline: the original copies its zero and one
// between the flag registers (li, then mr), which MWCC gives for an
// inlined function and not for the same code written in CanCreatureBePulled.
static inline u8 CanBeLed(CCreature* c) {
    u8 ok, notMonster, still, boss, led;
    led = 0;
    notMonster = 1;
    boss = 0;
    still = 0;
    ok = 1;
    if (((u8*)c->V4C())[2] != 3 && ((u8*)c->V4C())[0xB] != 0x10) {
        ok = 0;
    }
    if (!ok && ((u8*)c->V4C())[0xB] != 0x12) {
        notMonster = 0;
    }
    if (!notMonster && !c->mMover.mActive) {
        still = 1;
    }
    if (still && !c->CanGuard()) {
        boss = 1;
    }
    if (boss) {
        u8 held = 0;
        if (c->V78() && GetLinkedCreature(c, 1)->mMovingToHold) {
            held = 1;
        }
        if (!held) {
            led = 1;
        }
    }
    return led;
}

extern "C" u8 CanCreatureBePulled(CCreature* c) {
    return CanBeLed(c);
}

f32 CreatureDistance(CCreature* a, CCreature* b);
extern "C" int FindFreePos__FP9CCreatureP4Vec2iiP4Vec2PfiiffUs(CCreature* c, Vec2* out, int a, Camera* camera, const Vec2* from, const f32* angle,
                          int b, int view, f32 range, f32 step, int d); // a free spot beside (placeholder)

// Leads a monster beside the creature: 0 moved, 1 not yet, 2 timed out,
// 3 blocked, 4 already near.
static inline f32 Reach(CCreature* c) {
    return 0.1f * c->mModel->ScaledSize() + c->mRadius;
}
static inline f32 Reach2(CCreature* c) {
    return c->mRadius + 0.1f * c->mModel->ScaledSize();
}

extern "C" int PullLinkedCreature(CCreature* c, CCreature* target, u8 quiet) {
    f32 mineSize = c->mModel->ScaledSize();
    f32 theirSize = target->mModel->ScaledSize();
    f32 mine = 0.1f * mineSize + c->mRadius;
    f32 range = mine + target->mRadius + 0.1f * theirSize;
    if (CreatureDistance(c, target) > range) {
        if (!CanCreatureBePulled(target)) {
            return 1;
        }
        if (target->mFlags23 & 8) {
            if (!(target->mType & 0x80)) {
                while (true) {
                }
            }
            if (quiet) {
                while (true) {
                }
            }
            if (--c->mHoldCount <= 0) {
                c->mHoldCount = 60;
                return 2;
            }
            return 1;
        }
        int view = target->VCC();
        if (!quiet) {
            int mine = c->VCC();
            switch (view) {
            case 0:
                view = mine;
                break;
            case 1:
                if (mine == 3) {
                    view = mine;
                }
                break;
            }
        }
        f32 angle;
        AngleBetween(&angle, c, target);
        Vec2 spot;
        int found = FindFreePos__FP9CCreatureP4Vec2iiP4Vec2PfiiffUs(target, &spot, 1, c->GetCamera(), &c->mPos, &angle, 0x2D, view, range, 0.017453292f,
                               target->mRouteNodeU);
        if (found > 0) {
            target->mPos = spot;
            target->mPullBlocked = 0;
            return 0;
        }
        if (!quiet && found == -1 && (target->mFlags21 & 1) && target->mPullBlocked == 0) {
            target->mPullBlocked = 60;
            return 3;
        }
        return 1;
    }
    c->mHoldCount = 60;
    return 4;
}

extern "C" u8 IsCreatureInWayAt(CCreature* c, Camera* camera, const Vec2* pos, int a); // out of view (placeholder)

int CCreature::VCC() {
    int far = 0;
    if (IsCreatureInWayAt(this, &gCamera, &mPos, 0)) {
        far = 2;
    }
    return far;
}

static inline f32 WrapAngle(f32 a) {
    while (a < 0.0f) {
        a += 6.2831855f;
    }
    while (a > 6.2831855f) {
        a -= 6.2831855f;
    }
    return a;
}

extern "C" void IntersectArcs(CCreature* c, f32* lo, f32* hi, f32 a0, f32 a1, f32 b0, f32 b1);

// The angle from one creature toward another.
static inline f32 AngleToward(CCreature* from, CCreature* to) {
    f32 angle;
    AngleBetween(&angle, from, to);
    return angle;
}

// The facing arc a held or holding creature may turn within (none: the
// 31.415928 sentinel).
extern "C" void SetHeldFacingArc(CCreature* c) {
    f32 holdLo = 31.415928f;
    f32 holdHi = holdLo;
    f32 heldLo = holdLo;
    f32 heldHi = holdLo;
    CCreature* other = GetLinkedCreature(c, 1);
    if (other) {
        f32 a = AngleToward(c, other);
        holdLo = WrapAngle(-2.3561945f + a);
        holdHi = WrapAngle(a);
    }
    other = GetLinkedCreature(c, 0);
    if (other) {
        f32 a = AngleToward(c, other);
        heldLo = WrapAngle(a);
        heldHi = WrapAngle(2.3561945f + a);
    }
    if (31.415928f != holdLo || 31.415928f != heldLo) {
        IntersectArcs(c, &c->mFacingLo, &c->mFacingHi, holdLo, holdHi, heldLo, heldHi);
        if (31.415928f == c->mFacingLo) {
            f32 mid = WrapAngle(0.5f * (heldHi + holdLo + (heldHi > holdLo ? 6.2831855f : 0.0f)));
            c->mFacingHi = mid;
            c->mFacingLo = mid;
        }
    } else {
        c->mFacingLo = 31.415928f;
        c->mFacingHi = 31.415928f;
    }
}

// Intersects the arcs [a0, a1] and [b0, b1] (either may be none).
extern "C" void IntersectArcs(CCreature* c, f32* lo, f32* hi, f32 a0, f32 a1, f32 b0, f32 b1) {
    if (31.415928f == a0 || 31.415928f == a1) {
        *lo = b0;
        *hi = b1;
        return;
    }
    if (31.415928f == b0 || 31.415928f == b1) {
        *lo = a0;
        *hi = a1;
        return;
    }
    if (a0 > a1) {
        a1 += 6.2831855f;
    }
    if (b0 > b1) {
        b1 += 6.2831855f;
    }
    if (a1 < b0) {
        a0 += 6.2831855f;
        a1 += 6.2831855f;
    } else if (b1 < a0) {
        b0 += 6.2831855f;
        b1 += 6.2831855f;
    }
    *lo = a0 >= b0 ? a0 : b0;
    *hi = a1 <= b1 ? a1 : b1;
    if (*lo > *hi) {
        *hi = 31.415928f;
        *lo = 31.415928f;
        return;
    }
    *lo = WrapAngle(*lo);
    *hi = WrapAngle(*hi);
}

void PlaySituationTune();

// After letting go: the chain it leads drops its model flag.
extern "C" void OnCreatureLetGo(CCreature* c, bool held, bool holding) {
    if (held) {
        if (c->V74()) {
            while (true) {
            }
        }
        PointerSlot it;
        it.Set(c);
        while (it.mPtr) {
            CCreature* m = (CCreature*)it.Get();
            if (m->mMover.mActive) {
                m->mMover.mMovingFlag = 0;
            } else {
                m->SetModelFlag(0);
            }
            ((CreatureRef*)&it)->Refresh();
        }
    }
    PlaySituationTune();
}

// Whether the camera may move for the creature (not in some areas).
u8 CanControlCamera(CCreature* c) {
    int area = *(int*)((u8*)c->GetCamera() + CAMERA_AREA);
    if (area == 4 || area == 0x22 || area == 0x5C || area == 0xE9) {
        return 0;
    }
    return 1;
}


extern CCreature* gSubPlayer;
s16 MotionParam6(int motion, int kind); // the attack camera's frames (placeholder)
int MotionParam8(int motion, int kind);
int MotionParamC(int motion, int kind);
int MotionParam10(int motion, int kind);
extern "C" {
void MovePointAlongAngle(Vec3* pos, const f32* angle, f32 distance); // move along an angle
void StartBindView(void* view, CCreature* c, const Vec3* eye, const Vec3* at, s16 frames, s16 length, u32 a, u32 b,
                f32 yaw, u32 d); // starts an attack camera (placeholder; types as BindView.cpp defines it)
}
s16 MotionLength(int motion, int kind);

// An attack's camera, for the local player's (or its ally's) attacks.
void CCreature::StartAttack(int motion, CCreature* target) {
    int a, b, d; // the camera's parameters
    int frames = MotionParam6(motion, mModelId);
    if (!CanControlCamera(this)) {
        return;
    }
    if (IsGolemAce(mModelId) || (target && IsGolemAce(target->mModelId))) {
        return;
    }
    if (frames <= 0) {
        return;
    }
    if (gSubPlayer) {
        return;
    }
    if (CreatureLinked(this)) {
        return;
    }
    if (CanGuard() && VA0() != 1) {
        return;
    }
    u8 show = 0;
    if (mType == 0x4011) {
        show = 1;
    } else if (V64(gLocalPlayer) && gLocalPlayer->VA0() == 1) {
        show = 1;
    }
    if (!show) {
        return;
    }
    Vec3 eye;
    Vec2ToXZ(&eye, &mPos);
    Vec3 at;
    Vec2ToXZ(&at, &mPos);
    // dir stays in a register; facing is the copy whose address is passed.
    f32 dir = mFacing;
    f32 facing = dir;
    f32 yaw = 6.2831855f - dir;
    f32 dist = mRadius;
    dist *= 1.5f;
    if (!CanGuard()) {
        MovePointAlongAngle(&eye, &facing, dist);
        yaw += 0.34906587f;
        f32 back = NormalizeAngle(3.1415927f + facing);
        MovePointAlongAngle(&at, &back, 1.5f * dist);
    } else {
        MovePointAlongAngle(&eye, &facing, dist);
        if (dir < 3.1415927f) {
            yaw += 0.7853982f;
        } else {
            yaw -= 0.7853982f;
        }
    }
    yaw = NormalizeAngle(yaw);
    eye.y = 2.0f + GroundY();
    f32 back = NormalizeAngle(3.1415927f + facing);
    MovePointAlongAngle(&at, &back, 1.5f * dist);
    at.y = GroundY();
    d = MotionParam10(motion, mModelId);
    b = MotionParamC(motion, mModelId);
    a = MotionParam8(motion, mModelId);
    s16 length = MotionLength(motion, mModelId);
    StartBindView((u8*)gLocalPlayer + 0x72C, this, &eye, &at, frames, length, a, b, yaw, d);
}

int CCreature::V84() const {
    return (int)&gCamera;
}

extern "C" {
void UpdateShownStats(CCreature* c);
void UpdateGuardLook(CCreature* c);
void UpdateCreatureMotionQueue(void* p);
void SetScreenFade(f32 sight); // (main.dol, placeholder)
void ClampHeldFacing(CCreature* c);
void TurnShownFacing(CCreature* c);
}

// Per frame: stats, moving, motions, facing, blinking, the local
// player's sight, and the hidden flags.
void CCreature::VDC() {
    UpdateShownStats(this);
    UpdateShownLevel(this);
    UpdateGuardLook(this);
    mMover.Update(this);
    if (!mMover.mActive) {
        mMovingToHold = 0;
    }
    UpdateCreatureMotionQueue(mMotionQueue);
    if (mMotions.mCurrent) {
        mMotions.mCurrent->Update(mMotions.mOwner);
    }
    if (mReflect) {
        mReflect->Update(this);
    }
    ClampHeldFacing(this);
    TurnShownFacing(this);
    if (mBlink) {
        mBlink--;
    }
    if (mType == 0x4011) {
        const f32 clear = 0.0f;
        const f32 dark = 1.0f;
        if (mFadeStep) {
            mFade += mFadeStep;
            if (mFade <= clear) {
                mFade = clear;
                mFadeStep = 0.0f;
            } else if (mFade >= dark) {
                mFade = dark;
                mFadeStep = 0.0f;
            }
        }
        SetScreenFade(mFade);
    }
    if (mFlags21 & 0x10) {
        mFlags36D |= 2;
    } else {
        mFlags36D &= ~2;
    }
    if (mFlags21 & 0x20) {
        mFlags36D |= 4;
    } else {
        mFlags36D &= ~4;
    }
    if (mFlags21 & 0x40) {
        mFlags36D |= 8;
    } else {
        mFlags36D &= ~8;
    }
}

template <>
void TState<CCreature>::Update(CCreature* owner) {
}

static inline CCreature* const& BinderAt(const BinderList& list, int i) {
    if (i >= list.mCount) {
        while (true) {
        }
    }
    return list.mItems[i];
}

// Whether a creature of the list is of the kind (placeholder name).
static inline u8 HasKind(const BinderList& list, int kind) {
    for (int i = 0; i < list.mCount; i++) {
        if (kind == BinderAt(list, i)->mModelId) {
            return 1;
        }
    }
    return 0;
}

// Whether a creature of the kind binds it.
u8 CCreature::V68(int kind) {
    return HasKind(VA4(1), kind);
}

// The creature of the kind in the list (placeholder name).
static inline CCreature* FindKind(const BinderList& list, int kind) {
    for (int i = 0; i < list.mCount; i++) {
        if (kind == BinderAt(list, i)->mModelId) {
            return BinderAt(list, i);
        }
    }
    return 0;
}

// The binder of the kind.
extern "C" CCreature* CreatureBinderOfKind(CCreature* c, int kind) {
    return FindKind(c->VA4(1), kind);
}

extern "C" void SetHpShown(CCreature* c, s16 hp, s16 frames);
extern const int gMsgExpGained; // (placeholder)

// HP taken (shown after a delay); a zombie's charm glows.
extern "C" void TakeHp(CCreature* c, int a, int amount, s16 hp, s16 frames) {
    SetHpShown(c, hp, frames);
    if (((u8*)c->GetStatus())[0xB] == 0x21 && c->mHp > 0 && c->GetWeapon() &&
        *(u16*)((u8*)c->GetWeapon() + 4) == 0x66) {
        EffectParam param(0x63, 0x21);
        int at = frames + 1;
        param.mDelay = at;
        param.unk8 = 0xB5;
        param.unkC = gMsgExpGained;
        f32 f = amount;
        param.unk10 = f;
        c->StartEffect(&param);
        c->mExpDelay = at;
        c->mLevelDelay = at;
    }
}


// Dies.
void CCreature::VA8() {
    mHp = 0;
    mActive49 = 1;
    mCondition.DropAll();
}

// Revives.
void CCreature::VAC(s16 hp, s16 power) {
    mActive49 = 0;
    mHp = hp;
    mPower = power;
    mCondition.DropAll();
    MotionStateCCreature* state = mMotions.Current();
    if (state && state->GetId() == 0x6B) {
        ChangeMotion(0);
    }
    PlaySituationTune();
}

extern const char* const gMsgCouldNotEscape; // (placeholder)

// Faces an angle with a word over its head.
void CCreature::VB4(const f32* facing) {
    { FloatText* ft = &mFloatText; ft->ShowDefault(gMsgCouldNotEscape); }
    if (!(mFlags23 & 0x10)) {
        mFacing = *facing;
    }
    if (!(mFlags23 & 0x10)) {
        mFacing2E8 = mFacing;
    }
}


// Guards (shown at once).
extern "C" void GuardNow(CCreature* c) {
    SetCreatureGuard(c, 1, -1);
    CreatureEffect(c, 4, 2, 1, 0, 0, 1);
}

extern "C" void SetCreatureGuard(CCreature* c, int guarding, s16 frames) {
    c->mGuarding = guarding;
    c->mGuardFrames = frames;
}

// Per frame: the guard's look ends with its time.
extern "C" void UpdateGuardLook(CCreature* c) {
    if (c->mGuardFrames == 0 && !(s8)c->mGuarding && (int)*((u8*)c->mModel + 0xBC48) == 4) {
        c->StopMotionEffect();
    }
    if (c->mGuardFrames >= 0) {
        c->mGuardFrames--;
    }
}

class MotionStateCCGuardStart : public MotionStateCCMES {
public:
    MotionStateCCGuardStart() : MotionStateCCMES(0x9D) {}
    virtual int GetId();
};

// Guards (with its motion).
extern "C" void StartGuard(CCreature* c) {
    SetCreatureGuard(c, 1, -1);
    c->mMotions.Change(new (c) MotionStateCCGuardStart);
}

extern const char* const gMsgGuardBroken; // (placeholder)

// Stops guarding; a broken guard says so.
extern "C" void EndGuard(CCreature* c, const u8* msg) {
    SetCreatureGuard(c, 0, -1);
    if ((int)*((u8*)c->mModel + 0xBC48) == 4) {
        c->StopMotionEffect();
    }
    if (msg[2]) {
        { FloatText* ft = &c->mFloatText; ft->ShowDefault(gMsgGuardBroken); }
        PlaySoundAtPosition(0x74, c->GetPosition(), 100, 0, 1);
    }
}

// Shakes (a kind-6 creature to the end).
extern "C" void SetShaking(CCreature* c, int on) {
    if (on) {
        if (c->mModelId == 6) {
            c->mModel->PlayAnim(1, 7, 2, 0, -1, 1);
            c->mModel->ShakeToEnd();
        } else {
            c->mModel->PlayAnim(1, 4, 2, 0, -1, 1);
        }
    }
}

extern "C" void QueueCreatureMotion(void* effects, const EffectParam* param);

void CCreature::StartEffect(const EffectParam* param) {
    QueueCreatureMotion(mMotionQueue, param);
}

// Whether the creature can warp out with its own motion (alive, and not
// of kinds 3 or 4; placeholder name). An inline for the same reason as
// CanBeLed: can is set to 0 and alive copied from it (li, then mr).
#pragma push
#pragma opt_propagation off
static inline u8 CanWarpOut(CCreature* c) {
    u8 alive;
    u8 can;
    can = 0;
    alive = 0;
    bool dead = c->mHp <= 0;
    if (!dead && ((u8*)c->V4C())[2] != 4) {
        alive = 1;
    }
    if (alive && ((u8*)c->V4C())[2] != 3) {
        can = 1;
    }
    return can;
}

extern "C" u8 CanCreatureWarpOut(CCreature* c) {
    return CanWarpOut(c);
}
#pragma pop

class MotionStateCCFeatMeditate : public MotionStateCCTechnique {
public:
    MotionStateCCFeatMeditate(int technique, const ActionTargetList* targets);
    u8 mAuraTimer[4];
};

// Meditates.
void CCreature::VD4() {
    ActionTargetList none;
    mMotions.Change(new (this) MotionStateCCFeatMeditate(0xC, &none));
}

// Stops meditating.
void CCreature::VD8() {
    mMotions.Change(0);
}

extern "C" void StartCreatureMeditating(CCreature* c) {
    c->VD4();
}

void CCreature::SetExpression(int effect, int frames) {
    mModel->SetEffect(effect, frames);
}

extern "C" void ClearCreatureExpression(CCreature* c) {
    c->mModel->ClearEffect();
}

// Shaken: sideways (1) or up and down (2), with a speed and size.
void CCreature::Knockback(int kind, f32 speed, f32 size, int frames) {
    if (kind == 0) {
        while (true) {
        }
    }
    if (!speed) {
        while (true) {
        }
    }
    mShakeKind = kind;
    mShakeSpeed = speed;
    mShakeSize = size;
    mShakeFrames = frames;
    mShakePhase = 0.0f;
}

extern "C" void StopCreatureShake(CCreature* c) {
    c->mShakeKind = 0;
}

void CCreature::EndFieldReflect() {
    if (mReflect) {
        mReflect->Exit(this);
        mReflect = 0;
    }
}

extern "C" void DeleteCreature(CCreature* c);

extern "C" void PsOn_0187(CCreature* c) {
    DeleteCreature(c);
}

// The host's move messages: to a point with a facing (+4, +0xC).
extern "C" void PsOn_0188(CCreature* c, const u8* msg) {
    c->mMover.Start(c, (const Vec2*)(msg + 4), (const f32*)(msg + 0xC), 0, 0, msg[2], 0.0f);
}

extern "C" void PsOn_018C(CCreature* c, const u8* msg) {
    c->mMover.Start(c, (const Vec2*)(msg + 4), (const f32*)(msg + 0xC), ((const s8*)msg)[0x14] != 0, 0, 0,
                    *(const f32*)(msg + 0x10));
}

extern "C" void PsOn_018A(CCreature* c, const u8* msg) {
    c->mMover.Start(c, (const Vec2*)(msg + 4), (const f32*)(msg + 0xC), 0, 1, msg[2], 0.0f);
}

extern "C" {
void fn_800087E0(f32* angle, const Vec2* from, const Vec2* to); // the angle from one point to another
f32 Vec2Distance(const Vec2* a, const Vec2* b);                  // the distance
}

// Walks to a point, facing it.
extern "C" void PsOn_018D(CCreature* c, const u8* msg) {
    f32 facing;
    f32 angle;
    fn_800087E0(&angle, &c->mPos, (const Vec2*)(msg + 4));
    facing = angle;
    c->mMover.Start(c, (const Vec2*)(msg + 4), &facing, 0, 1, 0, 0.0f);
}

// Slides to a point (at most a tenth of a frame's... the speed by distance).
extern "C" void PsOn_018E(CCreature* c, const u8* msg) {
    f32 speed = Vec2Distance(&c->mPos, (const Vec2*)(msg + 4)) / 9.0f;
    if (speed > 1.0) {
        speed = 1.0f;
    }
    c->mMover.Start(c, (const Vec2*)(msg + 4), (const f32*)(msg + 0xC), 1, 1, 0, speed);
}

extern "C" void PsOn_018F(CCreature* c, const u8* msg) {
    c->mMover.Start(c, (const Vec2*)(msg + 4), (const f32*)(msg + 0xC), 1, 1, 1, 0.0f);
}

extern "C" void PsOn_0190(CCreature* c, const u8* msg) {
    c->mMover.Start(c, (const Vec2*)(msg + 4), (const f32*)(msg + 0xC), 1, 1, 2, 0.0f);
}

// A chain's move: each member to its point, all arriving together.
extern "C" void PsOn_0189(CCreature* c, mpsStream* s) {
    u16 id;
    s->ReadU16(&id);
    u8 mode;
    s->ReadU8(&mode);
    u32 count;
    s->ReadU32(&count);
    if (c->V74()) {
        return;
    }
    f32 speed = c->WalkSpeed(mode);
    f32 frames;
    PointerSlot it;
    it.Set(c);
    for (u32 i = 0; it.mPtr && i < count; i++) {
        CCreature* m = (CCreature*)it.Get();
        Vec2 to;
        s->ReadVec2((f32*)&to);
        f32 facing;
        s->ReadAngle(&facing);
        if (i == 0) {
            frames = Vec2Distance(&m->mPos, &to) / speed;
            if (0.0f == frames) {
                frames = 1.0f;
            }
        }
        m->mMover.Start(m, &to, &facing, 1, 0, 0, Vec2Distance(&m->mPos, &to) / frames);
        ((CreatureRef*)&it)->Refresh();
    }
}

extern "C" void PsOn_018B(CCreature* c, mpsStream* s) {
    u16 id;
    s->ReadU16(&id);
    u8 mode;
    s->ReadU8(&mode);
    u32 count;
    s->ReadU32(&count);
    if (c->V74()) {
        return;
    }
    f32 speed = c->WalkSpeed(mode);
    f32 frames;
    PointerSlot it;
    it.Set(c);
    for (u32 i = 0; it.mPtr && i < count; i++) {
        CCreature* m = (CCreature*)it.Get();
        Vec2 to;
        s->ReadVec2((f32*)&to);
        f32 facing;
        s->ReadAngle(&facing);
        if (i == 0) {
            frames = Vec2Distance(&m->mPos, &to) / speed;
            if (0.0f == frames) {
                frames = 1.0f;
            }
        }
        m->mMover.Start(m, &to, &facing, 1, 1, 0, Vec2Distance(&m->mPos, &to) / frames);
        ((CreatureRef*)&it)->Refresh();
    }
}

extern "C" void PsOn_0191(CCreature* c, const u8* msg) {
    c->mMover.Start(c, (const Vec2*)(msg + 4), (const f32*)(msg + 0xC), 1, 0, 0, 2.0f);
}

// A chain's quick move (each member at speed 2).
extern "C" void PsOn_0192(CCreature* c, mpsStream* s) {
    u16 id;
    s->ReadU16(&id);
    u32 count;
    s->ReadU32(&count);
    PointerSlot it;
    it.Set(c);
    for (u32 i = 0; it.mPtr && i < count; i++) {
        CCreature* m = (CCreature*)it.Get();
        Vec2 to;
        s->ReadVec2((f32*)&to);
        f32 facing;
        s->ReadAngle(&facing);
        m->mMover.Start(m, &to, &facing, 1, 0, 0, 2.0f);
        ((CreatureRef*)&it)->Refresh();
    }
}

extern "C" void PsOn_0193(CCreature* c, const u8* msg) {
}

// The host's flag messages (msg[2]: on).
extern "C" void PsOn_0194(CCreature* c, const u8* msg) {
    if (((const s8*)msg)[2]) {
        c->mFlags22 |= 4;
    } else {
        c->mFlags22 &= ~4;
    }
}

extern "C" void PsOn_0195(CCreature* c, const u8* msg) {
    if (((const s8*)msg)[2]) {
        c->mFlags22 |= 8;
    } else {
        c->mFlags22 &= ~8;
    }
}

extern const char* const gMsgHandCurseStart; // (placeholders)
extern const char* const gMsgHandCurseEnd;

extern "C" void PsOn_0196(CCreature* c, const u8* msg) {
    if (((const s8*)msg)[2]) {
        c->mFlags22 |= 0x10;
    } else {
        c->mFlags22 &= ~0x10;
    }
    if (((const s8*)msg)[2]) {
        { FloatText* ft = &c->mFloatText; ft->ShowDefault(gMsgHandCurseStart); }
    } else {
        { FloatText* ft = &c->mFloatText; ft->ShowDefault(gMsgHandCurseEnd); }
    }
}

extern "C" void PsOn_0197(CCreature* c, const u8* msg) {
    if (((const s8*)msg)[2]) {
        c->mFlags22 |= 0x20;
    } else {
        c->mFlags22 &= ~0x20;
    }
}

extern "C" void SetCreatureModelReversed(CCreature* c, u8 value);

extern "C" void PsOn_0198(CCreature* c, const u8* msg) {
    SetCreatureModelReversed(c, ((const s8*)msg)[2] != 0);
}

extern "C" void PsOn_01A6(CCreature* c, const u8* msg) {
}

extern "C" {
void ClearBalloonMessage(Balloon* balloon); // clears it (placeholder)
void FinishBalloonTyping(Balloon* balloon);
void StartBalloonMessage(Balloon* balloon, int kind, const void* text, int a, u8 b, u8 d); // says (placeholder)
}

// The host's balloon messages.
extern "C" void PsOn_01A7(CCreature* c, const u8* msg) {
    Balloon* balloon = c->GetBalloon();
    ClearBalloonMessage(balloon);
    balloon->Set(msg + 8);
}

extern "C" void PsOn_01A8(CCreature* c, const u8* msg) {
    StartBalloonMessage(c->GetBalloon(), *(const int*)(msg + 4), msg + 8, 1, 0, ((const s8*)msg)[0x9E] != 0);
}

extern "C" void PsOn_01A9(CCreature* c, const u8* msg) {
    int other = *(const u16*)(msg + 0x9E) != gLocalPlayer->mId ? 1 : 0;
    StartBalloonMessage(c->GetBalloon(), *(const int*)(msg + 4), msg + 8, other, ((const s8*)msg)[0xA0] != 0, ((const s8*)msg)[0xA1] != 0);
}

extern "C" void PsOn_01AB(CCreature* c) {
    FinishBalloonTyping(c->GetBalloon());
}

extern "C" void PsOn_01AA(CCreature* c, const u8* msg) {
    StartBalloonMessage(c->GetBalloon(), *(const int*)(msg + 4), msg + 8, 2, 0, 0);
}

extern "C" void PsOn_01AC(CCreature* c) {
    ClearBalloonMessage(c->GetBalloon());
}

extern "C" void PsOn_01AD(CCreature* c) {
    Balloon* b = c->GetBalloon();
    b->mShowTimer = 0;
}

static char sEmptyMessage[4] = ""; // an empty balloon message

extern "C" void PsOn_01AE(CCreature* c) {
    Balloon* balloon = c->GetBalloon();
    balloon->Set(sEmptyMessage);
    balloon->mShown = 0;
}

extern "C" {
void ResetBalloon(NameLabel* label);   // clears it (placeholder)
void SetFocusedCreature(CCreature* c, u8 talking);
}

// Talking: the window shows the creature's name.
extern "C" void PsOn_01AF(CCreature* c, const u8* msg) {
    ResetBalloon((NameLabel*)gTakeBackBalloon);
    if (((const s8*)msg)[3]) {
        ((NameLabel*)gTakeBackBalloon)->SetText(c->GetName());
    }
#ifndef MODULE_ALONE
    SetFocusedCreature(c, ((const s8*)msg)[2] != 0);
#endif
}

extern "C" void PsOn_01B0(CCreature* c, const u8* msg) {
    { FloatText* ft = &c->mFloatText; ft->ShowDefault((const char*)(msg + 8)); }
}

extern const char* const gMsgWaitingForTurn; // (placeholder)

extern "C" void PsOn_01B1(CCreature* c) {
    { FloatText* ft = &c->mFloatText; ft->ShowDefault(gMsgWaitingForTurn); }
}

extern "C" void PsOn_01B2(CCreature* c) {
    c->VA8();
}

extern "C" void PsOn_01B3(CCreature* c, const u8* msg) {
    c->VAC(*(const s16*)(msg + 2), *(const s16*)(msg + 4));
}

extern "C" void PsOn_019A(CCreature* c, const u8* msg) {
    c->SetHp(*(const s16*)(msg + 2));
}

extern "C" void SetPower__9CCreatureFs(CCreature* c, s16 power);

extern "C" void PsOn_019B(CCreature* c, const u8* msg) {
    SetPower__9CCreatureFs(c, *(const s16*)(msg + 2));
}

extern "C" void SetExpNow(CCreature* c, int exp);

extern "C" void PsOn_019C(CCreature* c, const u8* msg) {
    SetExpNow(c, *(const int*)(msg + 4));
    c->SetHp(*(const s16*)(msg + 8));
    SetPower__9CCreatureFs(c, *(const s16*)(msg + 0xA));
}

extern "C" void PsOn_0199(CCreature* c, const u8* msg) {
    c->mBaseSpeed = *(const f32*)(msg + 4);
}

class CControllablePlayer;
extern "C" CControllablePlayer* ToControllablePlayer(CCreature* c);

// Facing messages: at once, turning fully, or at a speed.
extern "C" void PsOn_019D(CCreature* c, const u8* msg) {
    if (!(c->mFlags23 & 0x10)) {
        c->mFacing = *(const f32*)(msg + 4);
    }
    PF(c, f32, 0x90) = *(const f32*)(msg + 4);
    c->mTurnSpeed = 0.0f;
    if (IsLocalPlayer(c)) {
        CControllablePlayer* player = ToControllablePlayer(c);
        PF(player, f32, 0x434) = *(const f32*)(msg + 4);
    }
}

extern "C" void PsOn_019E(CCreature* c, const u8* msg) {
    if (!(c->mFlags23 & 0x10)) {
        c->mFacing = *(const f32*)(msg + 4);
    }
    PF(c, f32, 0x90) = *(const f32*)(msg + 4);
    c->mTurnSpeed = 6.2831855f;
    if (IsLocalPlayer(c)) {
        CControllablePlayer* player = ToControllablePlayer(c);
        PF(player, f32, 0x434) = *(const f32*)(msg + 4);
    }
}

extern "C" void PsOn_019F(CCreature* c, const u8* msg) {
    if (!(c->mFlags23 & 0x10)) {
        c->mFacing = *(const f32*)(msg + 4);
    }
    PF(c, f32, 0x90) = *(const f32*)(msg + 4);
    c->mTurnSpeed = *(const f32*)(msg + 8);
    if (IsLocalPlayer(c)) {
        CControllablePlayer* player = ToControllablePlayer(c);
        PF(player, f32, 0x434) = *(const f32*)(msg + 4);
    }
}

static inline int Abs(int x) {
    return x < 0 ? -x : x;
}

// Spins round a number of times on the way to a facing (-1: for ever).
extern "C" void PsOn_01A0(CCreature* c, const u8* msg) {
    if (!(c->mFlags23 & 0x10)) {
        c->mFacing = *(const f32*)(msg + 4);
    }
    int turns = *(const s16*)(msg + 2);
    f32 speed;
    f32 total = 6.2831855f * turns;
    speed = *(const f32*)(msg + 8);
    if (speed > 0.0f) {
        f32 d = c->mFacing - c->mFacing2E8;
        if (0.0f != d) {
            if (d > 0.0f) {
                total += d;
            } else {
                total += 6.2831855f + d;
            }
        }
    } else {
        f32 d = c->mFacing - c->mFacing2E8;
        if (0.0f != d) {
            if (d > 0.0f) {
                total += 6.2831855f - d;
            } else {
                total -= d;
            }
        }
    }
    int frames = (int)(total / speed);
    frames = Abs(frames);
    if (turns == -1) {
        frames = -1;
    }
    c->mTurnFrames = frames;
    c->mTurnSpeed = *(const f32*)(msg + 8);
}

extern "C" void FaceAndLock(CCreature* c, const f32* angle);

extern "C" void PsOn_01A1(CCreature* c, const u8* msg) {
    FaceAndLock(c, (const f32*)(msg + 4));
}

extern "C" void PsOn_01A2(CCreature* c) {
    c->mFlags23 &= ~0x10;
}

// Put at a point.
extern "C" void PsOn_01A3(CCreature* c, const u8* msg) {
    c->mMover.Stop(c);
    c->mPos = *(const Vec2*)(msg + 4);
    if (!(c->mFlags23 & 0x10)) {
        c->mFacing = *(const f32*)(msg + 0xC);
    }
}

// Two creatures moved together.
extern "C" void PsOn_01A4(CCreature* c, const u8* msg) {
    c->mMover.Start(c, (const Vec2*)(msg + 4), (const f32*)(msg + 0xC), 1, 0, 0, 0.5f);
    CCreature* other = FindCreature(*(const u16*)(msg + 0x10));
    if (other) {
        other->mMover.Start(other, (const Vec2*)(msg + 0x14), (const f32*)(msg + 0x1C), 1, 0, 0, 0.5f);
    }
}

extern "C" void PsOn_01A5(CCreature* c, const u8* msg) {
    PF(c, u16, 0xA0) = *(const u16*)(msg + 2);
}

u32 ReadActionTargets(ActionTargetList* list, void* buf, u32 size);
class CToolItem {
public:
    static void ShowGot(int id, CCreature* creature, CCreature* from);
};
extern const char* gItemNames[];
extern const char* const gMsgUsedItemNoEffect; // (placeholders)
extern const char* const gMsgUsedItem;
extern const char* const gMsgHasNoItems;
extern "C" int sprintf(char* buf, const char* format, ...);
extern "C" void SetTechniqueHitMessage(MotionStateCCTechniqueOpMsg* state, const char* message); // sets its message

// An item used (kind 0), or failing to be (with a message).
extern "C" void PsOn_01BE(CCreature* c, mpsStream* s) {
    u16 id;
    s->ReadU16(&id);
    ActionTargetList unused;
    u8 kind;
    s->ReadU8(&kind);
    u16 from;
    s->ReadU16(&from);
    u16 b;
    s->ReadU16(&b);
    u16 item;
    s->ReadU16(&item);
    s16 power;
    s->ReadU16((u16*)&power);
    u32 size;
    s->ReadU32(&size);
    if (kind == 0) {
        ActionTargetList targets;
        ReadActionTargets(&targets, s->mCur, size);
        CToolItem::ShowGot(item, c, FindCreature(from));
        StartItemMotion(c, item, &targets);
        SetPower__9CCreatureFs(c, power);
    } else {
        ActionTargetList none;
        MotionStateCCTechniqueOpMsg* state = new (c) MotionStateCCTechniqueOpMsg(0x71, &none);
        char text[0x80];
        if (kind == 1) {
            sprintf(text, gMsgUsedItemNoEffect, gItemNames[item]);
        } else if (kind == 2) {
            sprintf(text, gMsgHasNoItems);
        } else if (kind == 3) {
            sprintf(text, gMsgUsedItem, gItemNames[item]);
        }
        SetTechniqueHitMessage(state, text);
        c->mMotions.Change(state);
    }
}

// A technique done; one aimed at the local player pulls the camera in.
extern "C" void PsOn_01BF(CCreature* c, mpsStream* s) {
    u16 id;
    s->ReadU16(&id);
    ActionTargetList targets;
    s16 power;
    s->ReadU16((u16*)&power);
    u8 technique;
    s->ReadU8(&technique);
    u32 size;
    s->ReadU32(&size);
    ReadActionTargets(&targets, s->mCur, size);
    SetPower__9CCreatureFs(c, power);
    StartTechniqueMotion(c, technique, &targets);
    if (c->mType == 0x4011) {
        return;
    }
    CameraFollow* follow = &gCamera.mFollow;
    if (!*((u8*)follow + 0xA4)) { // (a follow flag, read through it)
        return;
    }
    CCreature* me = gLocalPlayer;
    for (int i = 0; i < targets.mCount; i++) {
        ActionTarget* t = &targets[i];
        if (t->mId == me->mId) {
            if (!c->V64(me) && !*((u8*)gLocalPlayer + 0x72D)) {
                follow->ResetDistance();
            }
            break;
        }
    }
}

class MotionStateCCMissCast : public MotionStateCCMES {
public:
    MotionStateCCMissCast(int motion, int technique, int reason);
    u8 unk98[8];
};

// A technique failed.
extern "C" void PsOn_01C0(CCreature* c, const u8* msg) {
    SetPower__9CCreatureFs(c, *(const s16*)(msg + 2));
    c->ChangeMotion(new (c) MotionStateCCMissCast(0x89, msg[4], msg[5]));
}

extern "C" const char* CantActText(int reason);
extern const char* const gMsgActionNotEnoughPow; // (placeholders)
extern const char* const gMsgActionFailed;
extern const char* const gMsgDoNotLeaveFriends;
extern const char* const gMsgCannotDoNow;
extern const char* const gMsgCannotLeaveNow;
extern const char* const gMsgJumpOutFailedBug;

// Why the local player's action failed, over its head.
extern "C" void PsOn_01C1(CCreature* c, const u8* msg) {
    if (c->mType != 0x4011) {
        return;
    }
    switch (msg[2]) {
    case 1:
        { const char* t = CantActText(((const s8*)msg)[3]); FloatText* ft = &c->mFloatText; ft->ShowDefault(t); }
        break;
    case 7:
        { FloatText* ft = &c->mFloatText; ft->ShowDefault(gMsgJumpOutFailedBug); }
        break;
    case 3:
        { FloatText* ft = &c->mFloatText; ft->ShowDefault(gMsgActionNotEnoughPow); }
        break;
    case 4:
        { FloatText* ft = &c->mFloatText; ft->ShowDefault(gMsgActionFailed); }
        break;
    case 5:
        { FloatText* ft = &c->mFloatText; ft->ShowDefault(gMsgDoNotLeaveFriends); }
    case 6:
        { FloatText* ft = &c->mFloatText; ft->ShowDefault(gMsgCannotDoNow); }
        break;
    case 2:
        { FloatText* ft = &c->mFloatText; ft->ShowDefault(gMsgCannotLeaveNow); }
        break;
    }
}

extern "C" void PsOn_01C2(CCreature* c) {
    c->VD4();
}

extern "C" void PsOn_01C3(CCreature* c) {
    c->VD8();
}

class MotionStateCCParamChanged : public MotionStateCCMES {
public:
    MotionStateCCParamChanged(int motion, const char* format, int value, u8 reaction, int flag)
        : MotionStateCCMES(motion) {
        mFormat = format;
        mValue = value;
        mReaction = reaction;
        mReactionFlag = flag;
    }
    virtual int GetId();

    /* 0x98 */ const char* mFormat;
    /* 0x9C */ int mValue;
    /* 0xA0 */ u8 mReaction;
    /* 0xA4 */ int mReactionFlag;
};
class MotionStateCCDamaged : public MotionStateCCMES {
public:
    MotionStateCCDamaged(int motion, int damage, int reaction);
    u8 unk98[8];
};
class MotionStateCMFakeDead : public MotionStateCCreature {
public:
    MotionStateCMFakeDead();
    u8 unk4[4];
};
struct Random;
extern "C" {
extern Random gRandom;
int fn_8001A938(Random* r, int lo, int hi);
}
extern const char* const gMsgFullyRecovered; // (placeholder)

// A reaction the host shows.
extern "C" void PsOn_01C4(CCreature* c, const u8* msg) {
    MotionStateCCreature* state;
    u8 reaction;
    int hurt;
    int motion;
    int value;
    switch (msg[2]) {
    case 0:
        state = new (c) MotionStateCCParamChanged(0xC3, gMsgFullyRecovered, 0, 0x21, 0);
        break;
    case 1:
        state = new (c) MotionStateCCParamChanged(0xBE, gMsgFullyRecovered, 0, 0x21, 0);
        break;
    case 2:
        motion = 0xC5;
        reaction = 0xD;
        value = fn_8001A938(&gRandom, 1, 0x7F);
        goto changed;
    case 3:
        motion = 0xC9;
        reaction = 0xE;
        value = fn_8001A938(&gRandom, 1, 0x7F);
        goto changed;
    case 4:
        motion = 0xC7;
        reaction = 0xF;
        value = fn_8001A938(&gRandom, 1, 0x7F);
    changed:
        state = new (c) MotionStateCCParamChanged(motion, 0, 0, reaction, value);
        break;
    case 5:
        hurt = 0x9E;
        goto damaged;
    case 6:
        hurt = 0xA7;
        goto damaged;
    case 7:
        hurt = 0xA4;
        goto damaged;
    case 8:
        hurt = 0xA5;
    damaged: {
        value = fn_8001A938(&gRandom, 10, 0x6F);
        state = new (c) MotionStateCCDamaged(hurt, value, 0x21);
        break;
    }
    case 9:
        state = new (c) MotionStateCMFakeDead;
        break;
    default:
        while (true) {
        }
    }
    c->ChangeMotion(state);
}

extern const char* const gMsgSearchedMemory; // (placeholders)
extern const char* const gMsgKnewNoSpell;

// Turns the creature toward a point, unless its facing is locked. The angle
// is in an inline of its own: its stack slot is below ShowDefault's colour.
static inline void FacePoint(CCreature* c, const Vec2* to) {
    f32 angle;
    fn_800087E0(&angle, &c->mPos, to);
    if (!(c->mFlags23 & 0x10)) {
        c->mFacing = angle;
    }
}

// The same if it isn't at the point already (CAbio_2's FaceActor).
static inline void TurnToPoint(CCreature* c, const Vec2* to) {
    u8 moved = 0;
    if (c->mPos.x != to->x || c->mPos.y != to->y) {
        moved = 1;
    }
    if (moved) {
        FacePoint(c, to);
    }
}

// Looked at (by msg+2); a message names the looker.
extern "C" { // (one block, or 01B4 is emitted after the inlines it uses)
void PsOn_01C5(CCreature* c, const u8* msg) {
    CCreature* other = FindCreature(*(const u16*)(msg + 2));
    if (other) {
        const Vec2* to = &other->mPos;
        TurnToPoint(c, to);
    }
    if (((const s8*)msg)[4]) {
        ActionTargetList none;
        MotionStateCCTechniqueOpMsg* state = new (c) MotionStateCCTechniqueOpMsg(0x80, &none);
        char text[0x80];
        sprintf(text, gMsgSearchedMemory, FindCreature(*(const u16*)(msg + 2))->GetName());
        SetTechniqueHitMessage(state, text);
        c->ChangeMotion(state);
    } else {
        { FloatText* ft = &c->mFloatText; ft->ShowDefault(gMsgKnewNoSpell); }
    }
}

#include "game/ManualMsgRecver.h"

class ActionTargetReader {
public:
    ActionTargetReader(void* buf, u32 size);
    u8 Next(ActionTarget* target);

    /* 0x00 */ MemReader mReader;
    /* 0x10 */ u32 mSize;
};
class MotionStateCCAttack : public MotionStateCCAction {
public:
    MotionStateCCAttack(const ActionTargetList* targets, int mode, const void* message);
    u8 unk3F0[4];
};

// Attacks the one target in the message.
void PsOn_01B4(CCreature* c, const u8* msg) {
    SetPower__9CCreatureFs(c, *(const s16*)(msg + 4));
    if (!FindCreature(*(const u16*)(msg + 2))) {
        while (true) {
        }
    }
    ActionTargetList targets;
    ActionTarget target;
    ActionTargetReader reader((void*)(msg + 0xC), *(const u32*)(msg + 8));
    reader.Next(&target);
    targets.Add(target);
    c->ChangeMotion(new (c) MotionStateCCAttack(&targets, 1, 0));
}
}

#ifndef MODULE_ALONE // in ActionTargetReader.cpp in alone
#include "shared/phenomenon/ActionTargetCopy.inc"
#endif

extern "C" const char* const gMsgMissCast4;
extern "C" const char* const gMsgMissCast5;
extern const char* const gMsgCastNotEnoughPow; // (placeholders)
extern const char* const gMsgBodyWillNotMove;
extern const char* const gMsgDeepAsleep;
extern const char* const gMsgDidNotKnowWhatToDo;
extern const char* const gMsgStaringFixedly;

// Why a technique can't be used (8: no word).
extern "C" void PsOn_01B7(CCreature* c, const u8* msg) {
    static const char* sReasons[] = {
        gMsgCastNotEnoughPow, gMsgBodyWillNotMove, gMsgDeepAsleep, gMsgDidNotKnowWhatToDo,
        gMsgMissCast4,      gMsgMissCast5,      gMsgStaringFixedly,
    };
    if (msg[2] != 8) {
        FloatText* text = &c->mFloatText;
        text->ShowDefault(sReasons[msg[2]]);
    }
}

extern "C" void QueueSound(int sound, int volume, int pan, int a, int b, int d); // plays a sound

// Moved (with a sound) or turned by the host.
extern "C" void PsOn_01B8(CCreature* c, const u8* msg) {
    if (((const s8*)msg)[2]) {
        c->VB0((const Vec2*)(msg + 4));
        QueueSound(0x67, 100, 0x40, 0, 0, 0);
    } else {
        c->VB4((const f32*)(msg + 0xC));
    }
}

class MotionStateCCReflectBySentinelShield : public MotionStateCCreature {
public:
    MotionStateCCReflectBySentinelShield(s16 frames, u16 node);
    u8 unk4[8];
};

// A sentinel's shield reflects the attack.
extern "C" void PsOn_01B9(CCreature* c, const u8* msg) {
    ActionTarget target;
    ActionTargetReader reader((void*)(msg + 8), *(const u32*)(msg + 4));
    reader.Next(&target);
    c->ChangeMotion(new (c) MotionStateCCReflectBySentinelShield(*(const s16*)(msg + 2),
                                                                 FindCreature(target.mId)->mBeamNode));
    target.Apply(c, *(const s16*)(msg + 2) + 0xF, &sReflectParam);
}

void PlaySoundAt(int sound, const Vec3& pos, u8 volume, s16 delay);

// A shield blocks the attack.
extern "C" void PsOn_01BA(CCreature* c, const u8* msg) {
    ActionTarget target;
    ActionTargetReader reader((void*)(msg + 8), *(const u32*)(msg + 4));
    reader.Next(&target);
    MotionStateCCUseItem::ShowShield(c, *(const s16*)(msg + 2));
    PlaySoundAt(0x106, c->GetPosition(), 100, *(const s16*)(msg + 2));
    ActionParam param = {5, 0};
    target.Apply(c, *(const s16*)(msg + 2) + 0xF, &param);
}

// (The hit's effect is EffectCCrFeatBlockGas.)

// A hit of a kind (2-6): the attacker's effect and motion, the flying
// effect, then the target's damage when it lands. Kinds 3 and 4 get no
// flying effect: the original's switch handles 2, 5 and 6 only.
// (Until 2026-12-16 3 and 4 shared case 6, which ran the gas effect for them.)
extern "C" { // (one block, or 01BC is emitted first)
void PsOn_01BB(CCreature* c, const u8* msg) {
    EffectParam param;
    int kind = msg[2];
    param.mDelay = *(const s16*)(msg + 4);
    int motions[5] = {0xB0, 0xB1, 0xB2, 0xB3, 0xB4};
    int motion = motions[kind - 2];
    ActionTarget target;
    ActionTargetReader reader((void*)(msg + 0xC), *(const u32*)(msg + 8));
    reader.Next(&target);
    param.mId = 0x63;
    param.unk8 = 0xAE;
    param.unkC = 0;
    param.unk10 = 0;
    param.mReaction = 0x21;
    param.mReactionFlag = 0;
    param.unk8 = motion;
    c->StartEffect(&param);
    s16 length = MotionLength(motion, *(int*)((u8*)c->mModel + 0xBC44));
    CCreature* other = FindCreature(target.GetId());
    switch (kind) {
    case 6: {
        f32 scale[3] = {1.0f, 1.0f, 1.0f};
        EffectSpec spec = {0x5FB, 0, -1, 1.0f, 4, 1, 1, 0, 0, 1};
        spec.mStart = *(const s16*)(msg + 4);
        spec.mVariant = 4;
        EffectPtr<EffectCCrFeatBlockGas> effect;
        effect.Set(new (4) EffectCCrFeatBlockGas(&spec, c, other, (const Vec3*)scale));
        length = EffectCCrFeatBlockGas::TravelFrames(c, other) + 5;
        break;
    }
    case 5: {
        f32 scale[3] = {1.0f, 1.0f, 1.0f};
        EffectSpec spec = {0x5FB, 0, -1, 1.0f, 4, 1, 1, 0, 0, 1};
        spec.mStart = *(const s16*)(msg + 4);
        spec.mVariant = 8;
        EffectPtr<EffectCCrFeatBlockGas> effect;
        effect.Set(new (4) EffectCCrFeatBlockGas(&spec, c, other, (const Vec3*)scale));
        length = EffectCCrFeatBlockGas::TravelFrames(c, other) + 5;
        break;
    }
    case 2: {
        EffectSpec spec = {0x5E3, 0, 0, 1.0f, 0, 1, 0, 0, 1, 1};
        spec.mStart = *(const s16*)(msg + 4);
        EffectCCr* effect = new (4) EffectCCr(&spec, other);
        if (effect && !effect->mAlive) {
            delete effect;
        }
        break;
    }
    }
    ActionParam hit = {4, 0};
    hit.b = msg[2];
    target.Apply(c, *(const s16*)(msg + 4) + length, &hit);
}

// A guard broken by the host.
void PsOn_01BC(CCreature* c, const u8* msg) {
    c->mBlockLevel = 0;
    c->mModel->ClearFlag69();
    if (msg[2]) {
        { FloatText* ft = &c->mFloatText; ft->ShowDefault(gMsgGuardBroken); }
        PlaySoundAtPosition(0x74, c->GetPosition(), 100, 0, 1);
    }
    MotionStateCCreature* state = c->mMotions.Current();
    if (state && state->GetId() == 0x31) {
        c->ChangeMotion(0);
    }
}
}

class MotionStateCCFieldReflect {
public:
    static void Start(CCreature* owner, int technique, CCreature* caster, s8 show, ActionTargetList* targets);
};

// A field reflect starts.
extern "C" void PsOn_01BD(CCreature* c, mpsStream* s) {
    u16 id;
    s->ReadU16(&id);
    ActionTargetList targets;
    u8 technique;
    s->ReadU8(&technique);
    u16 caster;
    s->ReadU16(&caster);
    s8 show;
    s->ReadS8(&show);
    u32 size;
    s->ReadU32(&size);
    ReadActionTargets(&targets, s->mCur, size);
    MotionStateCCFieldReflect::Start(c, technique, FindCreature(caster), show, &targets);
}

// Elements and conditions the host sets.
extern "C" void PsOn_01C6(CCreature* c, const u8* msg) {
    TakeElement(c, msg[2], 0);
    c->mCondition.Play(msg[2], 0);
}

static inline void CheckLevelKind(u32 kind) {
    if (kind < 0xD || kind > 0xF) {
        while (true) {
        }
    }
}

extern "C" void PsOn_01C7(CCreature* c, const u8* msg) {
    CheckLevelKind(msg[2]);
    CCondition* reaction = &c->mCondition;
    reaction->Add(msg[2]);
    int kind = msg[2];
    s8 level = msg[3];
    if (kind < 0xD || kind > 0xF) {
        while (true) {
        }
    }
    reaction->mParams[kind - 0xD] = level;
    reaction->Play(kind, msg[4]);
}


extern "C" void PsOn_01C8(CCreature* c, const u8* msg) {
    CCondition* reaction = &c->mCondition;
    reaction->Drop(msg[2]);
    reaction->PlayEnd(msg[2]);
}

extern "C" void PsOn_01C9(CCreature* c) {
    c->mCondition.DropAll();
}

extern "C" void FormatFullWidthNumber(int n, char* out); // formats a count
extern "C" void StartReflectEffects(u8 effect, CCreature* c, int frame);
extern const char* const gMsgPoisonDamage; // (placeholders)
extern const char* const gMsgDeadlyPoisonDamage;
extern const char* const gMsgMagmaDamage;
extern const char* const gMsgElectricDamage;
extern const u32 gFloatTextDamageColor; // the red of damage numbers

// Healed (0xB: HP, 0xC: power).
extern "C" void PsOn_01CA(CCreature* c, const u8* msg) {
    c->SetHp(*(const s16*)(msg + 4));
    char count[0xC];
    FormatFullWidthNumber(*(const s16*)(msg + 6), count);
    char text[0x44];
    switch (msg[2]) {
    case 0xB:
        sprintf(text, gMsgPoisonDamage, count);
        break;
    case 0xC:
        sprintf(text, gMsgDeadlyPoisonDamage, count);
        break;
    }
    FloatText* ft = &c->mFloatText;
    ft->mNextDelay = 7;
    u32 color = gFloatTextDamageColor;
    ft->Show(text, &color);
    if (*(const s16*)(msg + 6) > 0) {
        Vec3 p;
        PlaySoundAtPosition(0x76, *Vec2ToXZ(&p, &c->mPos), 100, 0, 1);
        CreatureEffect(c, 5, 1, 0, 0, 0xF, 1);
    }
    StartReflectEffects(msg[8], c, 0);
}

// Hurt by a condition (poison 0xA, ...), with its motion.
extern "C" void PsOn_01CB(CCreature* c, const u8* msg) {
    const char* format;
    int motion;
    switch (msg[6]) {
    case 0xA:
        motion = 0xA9;
        format = gMsgPoisonDamage;
        break;
    case 0xB:
        motion = 0xA7;
        format = gMsgMagmaDamage;
        break;
    case 0xC:
        motion = 0xA4;
        format = gMsgElectricDamage;
        break;
    default:
        while (true) {
        }
    }
    char count[0xC];
    FormatFullWidthNumber(*(const s16*)(msg + 4), count);
    char text[0x40];
    sprintf(text, format, count);
    FloatText* ft = &c->mFloatText;
    ft->mNextDelay = 7;
    u32 color = gFloatTextDamageColor;
    ft->Show(text, &color);
    if (*(const s16*)(msg + 4) > 0) {
        c->SetHp(*(const s16*)(msg + 2));
        c->ChangeMotion(new (c) MotionStateCCMES(motion));
    }
    StartReflectEffects(msg[7], c, 0);
}

extern "C" void PsOn_01CC(CCreature* c, const u8* msg) {
    StartReflectEffects(msg[2], c, 0);
}

extern "C" void PsOn_01CD(CCreature* c, const u8* msg) {
    if (((const s8*)msg)[2]) {
        c->mFlags21 |= 0x10;
    } else {
        c->mFlags21 &= ~0x10;
    }
}

extern "C" void PsOn_01CE(CCreature* c) {
    c->mFlags21 |= 0x40;
}

// More flags the host sets.
extern "C" void PsOn_01CF(CCreature* c, const u8* msg) {
    if (((const s8*)msg)[2]) {
        c->mFlags23 |= 0x20;
    } else {
        c->mFlags23 &= ~0x20;
    }
}

extern "C" void PsOn_01D0(CCreature* c, const u8* msg) {
    if (((const s8*)msg)[2]) {
        *(s8*)&c->mFlags22 |= 1;
    } else {
        *(s8*)&c->mFlags22 &= ~1;
    }
}

extern "C" void PsOn_01D1(CCreature* c, const u8* msg) {
    if (((const s8*)msg)[2]) {
        c->mFlags22 |= 2;
    } else {
        c->mFlags22 &= ~2;
    }
}

extern "C" void PsOn_01D2(CCreature* c, const u8* msg) {
    if (((const s8*)msg)[2]) {
        c->mFlags21 |= 0x80;
    } else {
        c->mFlags21 &= ~0x80;
    }
    c->mModel->UpdateBind(0);
}

extern const char* const gMsgLightOn; // (placeholders)
extern const char* const gMsgLightOff;

extern "C" void PsOn_01D3(CCreature* c, const u8* msg) {
    if (((const s8*)msg)[2]) {
        c->mFlags22 |= 0x40;
    } else {
        c->mFlags22 &= ~0x40;
    }
    if (((const s8*)msg)[3]) {
        const char* t = ((const s8*)msg)[2] ? gMsgLightOn : gMsgLightOff;
        FloatText* text = &c->mFloatText;
        text->ShowDefault(t);
    }
}

extern "C" void PsOn_01D4(CCreature* c, const u8* msg) {
    if (((const s8*)msg)[2]) {
        *(s8*)&c->mFlags22 |= 0x80;
    } else {
        *(s8*)&c->mFlags22 &= ~0x80;
    }
}

extern "C" void PsOn_01D5(CCreature* c, const u8* msg) {
    if (((const s8*)msg)[2]) {
        c->mFlags23 |= 1;
    } else {
        c->mFlags23 &= ~1;
    }
}

static inline void MarkMoved(CCreature* c, const Vec2* to) {
    u8 moved = 0;
    if (c->mPos.x != to->x || c->mPos.y != to->y) {
        moved = 1;
    }
    if (moved) {
        c->mMovingToHold = 1;
    }
}

// Picks a creature up: both move into place, then hold.
extern "C" void PsOn_01D6(CCreature* c, const u8* msg) {
    CCreature* other = FindCreature(*(const u16*)(msg + 0x10));
    if (!other) {
        while (true) {
        }
    }
    c->mMover.Start(c, (const Vec2*)(msg + 8), (const f32*)(msg + 4), 1, 0, 0, 1.0f);
    MarkMoved(c, (const Vec2*)(msg + 8));
    other->mMover.Start(other, (const Vec2*)(msg + 0x18), (const f32*)(msg + 0x14), 1, 0, 0, 1.0f);
    MarkMoved(other, (const Vec2*)(msg + 0x18));
    int f = ((const s8*)msg)[0x20] != 0;
    c->VC8(other, f);
    PlaySituationTune();
}

extern const char* const gMsgHandsWereParted; // (placeholders)
extern const char* const gMsgLetGoOfHand;

// Let go (bit 0: of its holder, bit 1: of what it holds).
extern "C" void PsOn_01D7(CCreature* c, const u8* msg) {
    UnlinkCreature(c, msg[8] & 1, (msg[8] >> 1) & 1);
    if (!(c->mFlags23 & 0x10)) {
        c->mFacing = *(const f32*)(msg + 4);
    }
    switch (msg[9]) {
    case 1:
        { FloatText* ft = &c->mFloatText; ft->ShowDefault(gMsgHandsWereParted); }
        PlaySoundAtPosition(0x69, c->GetPosition(), 100, 0, 1);
        break;
    case 2:
        { FloatText* ft = &c->mFloatText; ft->ShowDefault(gMsgLetGoOfHand); }
        break;
    }
}

// A whole chain lets go, each member facing its way.
struct ChainFacingMsg {
    u8 unk0[2];
    u8 mShow;
    u8 unk3;
    u32 mCount;
    f32 mFacings[1];
};
extern "C" void PsOn_01D8(CCreature* c, const ChainFacingMsg* msg) {
    CCreature* m = c;
    for (u32 i = 0; m && i < msg->mCount; i++) {
        CCreature* next = GetLinkedCreature(m, 1);
        UnlinkCreature(m, m->V74(), m->V78());
        if (!(m->mFlags23 & 0x10)) {
            m->mFacing = msg->mFacings[i];
        }
        m = next;
    }
    if (msg->mShow) {
        { FloatText* ft = &c->mFloatText; ft->ShowDefault(gMsgHandsWereParted); }
        PlaySoundAtPosition(0x69, c->GetPosition(), 100, 0, 1);
    }
}

struct AngleSlot {
    AngleSlot();
    f32 value;
};

// A chain picked up again: each member moves into place and holds the one
// before it.
// The most creatures a zone holds (the object table's size).
#ifdef MODULE_ALONE
#define CHAIN_MAX 0x30
#else
#define CHAIN_MAX 0x41
#endif

extern "C" void PsOn_01D9(CCreature* c, mpsStream* s) {
    Vec2 to[CHAIN_MAX];
    CCreature* chain[CHAIN_MAX];
    AngleSlot facing[CHAIN_MAX];
    u16 id;
    s->ReadU16(&id);
    u32 count;
    s->ReadU32(&count);
    CCreature* m = c;
    u32 n = 0;
    for (; m && n < count; n++) {
        chain[n] = m;
        s->ReadVec2(&to[n].x);
        s->ReadAngle(&facing[n].value);
        CCreature* next = GetLinkedCreature(m, 1);
        UnlinkCreature(m, m->V74(), m->V78());
        m = next;
    }
    for (int i = n - 1; i >= 0; i--) {
        chain[i]->mMover.Start(chain[i], (const Vec2*)&to[i], &facing[i].value, 1, 0, 0, 0.0f);
        MarkMoved(chain[i], (const Vec2*)&to[i]);
        if (i > 0) {
            chain[i]->VC8(chain[i - 1], 1);
        } else {
            PlaySituationTune();
        }
    }
}

AngleSlot::AngleSlot() {
}

extern const char* const gMsgCannotReverse; // (placeholder)
extern const u32 gFloatTextErrorColor;         // (placeholder colour)

// A word over each creature listed.
extern "C" void PsOn_01DA(CCreature* c, const u8* msg) {
    for (u32 i = 0; i < *(const u32*)(msg + 4); i++) {
        CCreature* other = FindCreature(((const u16*)msg)[i + 4]);
        if (other) {
            FloatText* text = &other->mFloatText;
            text->ShowColored(gMsgCannotReverse, gFloatTextErrorColor);
        }
    }
}

extern "C" void PsOn_01DB(CCreature* c, const u8* msg) {
    c->mRouteNode = *(const u16*)(msg + 2);
    if (((const s8*)msg)[4]) {
        c->mFlags21 |= 1;
    } else {
        c->mFlags21 &= ~1;
    }
}

extern "C" void SetPowerShown(CCreature* c, s16 power, s16 frames);
extern const char* const gMsgHandsPowerUp; // (placeholder)

// The kind's variant (set by SetRank).
static inline s8 RankOf(const CCreature* c) {
    return c->mRank;
}

// A new level (the local player is told when it rises).
extern "C" void PsOn_01DC(CCreature* c, const u8* msg) {
    int old = RankOf(c);
    c->SetRank(((const s8*)msg)[2]);
    SetHpShown(c, *(const s16*)(msg + 4), 0);
    SetPowerShown(c, *(const s16*)(msg + 6), 0);
    if ((((const s8*)msg)[8] & (c->mType == 0x4011)) && ((const s8*)msg)[2] > old) {
        { FloatText* ft = &c->mFloatText; ft->ShowDefault(gMsgHandsPowerUp); }
    }
}

extern "C" void PsOn_01DD(CCreature* c, const u8* msg) {
    SetSunk(c, 1, ((const s8*)msg)[2] != 0);
}

extern "C" void PsOn_01DE(CCreature* c, const u8* msg) {
    SetSunk(c, 0, ((const s8*)msg)[2] != 0);
}

extern const char* const gMsgReceivedItem; // (placeholder)

// An item found.
#pragma push
#pragma opt_propagation off
extern "C" void PsOn_01DF(CCreature* c, const u8* msg) {
    char text[0x80];
    u16 item = *(const u16*)(msg + 2);
    sprintf(text, gMsgReceivedItem, gItemNames[item]);
    { FloatText* ft = &c->mFloatText; ft->ShowDefault(text); }
    PlaySoundAtPosition(9, c->GetPosition(), 100, 0, 1);
}
#pragma pop

struct ExpressionMsg {
    u8 unk0[2];
    s8 mExpression;
    s16 mFrames;
};
extern "C" void PsOn_01E0(CCreature* c, const ExpressionMsg* msg) {
    c->SetExpression(msg->mExpression, msg->mFrames);
}

extern "C" void PsOn_01E1(CCreature* c) {
    ClearCreatureExpression(c);
}

// An animation, or an effect while it lasts.
extern "C" void PsOn_01E2(CCreature* c, const u8* msg) {
    int frames = *(const s16*)(msg + 4);
    if (frames != 0) {
        EffectParam param;
        param.mId = 0x15;
        param.mDelay = frames;
        param.unk8 = msg[2];
        *(s16*)&param.unkC = *(const s16*)(msg + 6);
        c->StartEffect(&param);
    } else {
        s16 hold = *(const s16*)(msg + 6);
        CreatureEffect(c, msg[2], 2, 0, hold == 0 ? true : false, hold > 0 ? hold : 0, 1);
    }
}

extern "C" void PsOn_01E3(CCreature* c, const u8* msg) {
    c->mAnimOverride = msg[2];
    c->StopMotionEffect();
}

extern "C" void ClearCreatureMotionQueue(void* effects);

extern "C" void PsOn_01E4(CCreature* c) {
    ClearCreatureMotionQueue(c->mMotionQueue);
}

extern "C" void PsOn_01E5(CCreature* c, const u8* msg) {
    if (((const s8*)msg)[2]) {
        c->mFlags23 |= 4;
    } else {
        c->mFlags23 &= ~4;
    }
}

class MotionStateCCVanish : public MotionStateCCreature {
public:
    MotionStateCCVanish();
    u8 unk4[4];
};

extern "C" void PsOn_01E6(CCreature* c) {
    c->ChangeMotion(new (c) MotionStateCCVanish);
}

// An effect the host puts on the creature (following it).
extern "C" void PsOn_01E7(CCreature* c, const u8* msg) {
    EffectSpec spec = {0, 0, 0, 0.0f, 0, 0, 0, 0, 0, 0};
    spec.mId = *(const int*)(msg + 4);
    spec.mStart = *(const s16*)(msg + 8);
    spec.mDuration = *(const s16*)(msg + 0xA);
    spec.mScale = *(const f32*)(msg + 0xC);
    spec.mJoint = msg[0x10];
    spec.mFollowMode = msg[0x11];
    spec.mScaleMode = msg[0x12];
    spec.mVariant = msg[0x13];
    spec.mAdditive = ((const s8*)msg)[0x14];
    spec.mCheckField = ((const s8*)msg)[0x15];
    EffectPtr<EffectCCr> effect;
    effect.Set(new (4) EffectCCr(&spec, c));
    if (effect.mEffect) {
        effect.mEffect->mFollow = 1;
    }
}

class MotionStateCCGrow : public MotionStateCCreature {
public:
    MotionStateCCGrow(f32 scale);
    u8 unk4[0x98];
};
class MotionStateCCChangeSize : public MotionStateCCreature {
public:
    MotionStateCCChangeSize(int frames, f32 from, f32 to);
    u8 unk4[0xC];
};
class MotionStateCCJump : public MotionStateCCreature {
public:
    MotionStateCCJump(f32 height, s16 frames, const Vec2& to);
    u8 unk4[0x24];
};
class MotionStateCCYMove : public MotionStateCCreature {
public:
    MotionStateCCYMove(f32 height, s16 frames, f32 c, f32 d, u8 a, int b);
    u8 unk4[0x14];
};

extern "C" void PsOn_01EA(CCreature* c, const u8* msg) {
    c->ChangeMotion(new (c) MotionStateCCGrow(*(const f32*)(msg + 4)));
}

extern "C" void PsOn_01EB(CCreature* c, const u8* msg) {
    c->ChangeMotion(new (c) MotionStateCCChangeSize(*(const int*)(msg + 4), *(const f32*)(msg + 8),
                                                     *(const f32*)(msg + 0xC)));
}

static inline u8 Differs(const Vec2& a, const Vec2& b) {
    u8 differs = 0;
    if (a.x != b.x || a.y != b.y) {
        differs = 1;
    }
    return differs;
}

struct JumpMsg {
    u8 unk0[4];
    Vec2 mTo;
    f32 mHeight;
    s16 mFrames;
    s8 mFace;
};

// Jumps to a point (facing it, if told).
extern "C" void PsOn_01E8(CCreature* c, const JumpMsg* msg) {
    c->mMover.Stop(c);
    if (msg->mFace && Differs(c->mPos, msg->mTo)) {
        const Vec2* pos = &c->mPos;
        if (Differs(*pos, msg->mTo)) {
            f32 angle;
            fn_800087E0(&angle, &c->mPos, &msg->mTo);
            if (!(c->mFlags23 & 0x10)) {
                c->mFacing = angle;
            }
        }
    }
    c->ChangeMotion(new (c) MotionStateCCJump(msg->mHeight, msg->mFrames, Vec2(msg->mTo)));
}

extern "C" void PsOn_01E9(CCreature* c, const u8* msg) {
    c->mMover.Stop(c);
    c->ChangeMotion(new (c) MotionStateCCYMove(*(const f32*)(msg + 4), *(const s16*)(msg + 8), *(const f32*)(msg + 0xC),
                                                *(const f32*)(msg + 0x10), ((const s8*)msg)[0x14] != 0, msg[0x15]));
}

extern "C" void PsOn_01EC(CCreature* c, const u8* msg) {
    s16 frames = *(const s16*)(msg + 0xC);
    c->Knockback(1, *(const f32*)(msg + 4), *(const f32*)(msg + 8), frames);
}

extern "C" void PsOn_01ED(CCreature* c, const u8* msg) {
    s16 frames = *(const s16*)(msg + 0xC);
    c->Knockback(2, *(const f32*)(msg + 4), *(const f32*)(msg + 8), frames);
}

extern "C" void PsOn_01EE(CCreature* c) {
    StopCreatureShake(c);
}

// Jumps out where it stands (never a monster).
extern "C" void PsOn_01EF(CCreature* c) {
    c->ChangeMotion(new (c) MotionStateCCJumpOut(c->mPos, c->mPos));
    if (c->mType & 0x20) {
        while (true) {
        }
    }
}

// Thrown to a point.
extern "C" void PsOn_01F0(CCreature* c, const u8* msg) {
    c->ChangeMotion(new (c) MotionStateCCThrow(c, *(const int*)(msg + 4), *(const Vec2*)(msg + 8),
                                                *(const f32*)(msg + 0x10), -1));
}

extern "C" void PsOn_01F1(CCreature* c, const u8* msg) {
    ArriveByEntrance(c, msg[2]);
}

extern "C" void PsOn_01F2(CCreature* c, const u8* msg) {
    LeaveByExit(c, msg[2]);
}

extern "C" void PsOn_01F3(CCreature* c, const u8* msg) {
    u8 volume = msg[8];
    s16 delay = *(const s16*)(msg + 0xA);
    PlaySoundAt(*(const int*)(msg + 4), c->GetPosition(), volume, delay);
}

#pragma push
#pragma peephole off
extern "C" void PsOn_01F4(CCreature* c, const u8* msg) {
    c->mTeam = ((const s8*)msg)[2];
}
#pragma pop

// An action the host applies at once.
extern "C" void PsOn_01F5(CCreature* c, const u8* msg) {
    ActionTarget target;
    ActionTargetReader reader((void*)(msg + 0xC), *(const u32*)(msg + 8));
    reader.Next(&target);
    ActionParam param;
    param.a = msg[2];
    param.b = *(const int*)(msg + 4);
    target.Apply(c, 0, &param);
}

// Hidden and shown again.
extern "C" void PsOn_01F6(CCreature* c) {
    c->mActive49 = 0;
    c->mVanished = 1;
    c->mModel->SetVisible(0);
}

extern "C" void PsOn_01F7(CCreature* c) {
    c->mActive49 = 0;
    c->mVanished = 0;
    c->mModel->SetVisible(1);
}

// Back to normal (flags, size, animation and expression).
extern "C" void PsOn_01F8(CCreature* c, const u8* msg) {
    c->mFlags22 &= ~4;
    c->mFlags21 &= ~0x80;
    c->mModel->UpdateBind(0);
    c->mBaseSpeed = *(const f32*)(msg + 4);
    c->mAnimOverride = 0xFF;
    c->StopMotionEffect();
    ClearCreatureExpression(c);
}

extern "C" void PsOn_01F9(CCreature* c, const u8* msg) {
    SetHpShown(c, *(const s16*)(msg + 2), 0);
}

// A level raised or lowered within 1..max.
extern "C" u8 SetBaseValue__FPvii(u8* level, u8 max, int delta) {
    int value = *level + delta;
    if (delta < 0) {
        if (value < 1) {
            value = 1;
        }
    } else if (value > max) {
        value = max;
    }
    *level = value;
    return *level;
}
