// A player (client): the common base of the local and remote players, with
// the creatures binding it. Placeholder names.
// RemovePreBinder/RemoveNearBinder take a const BindIter& (their callers
// pass the iterator itself, no copy); EndPreBind/EndBind get the player
// as an unused binder argument (like StartBind; r4 at both calls).
// PsOn_020D (exact): the two bytes at EffectSpec+0x10/0x11 are s8.
// PsOn_0204/0205 take a CPlayer and downcast at each access to the technique lists, once the
// type is checked: with a CControllablePlayer* parameter the lists' addresses are folded.
#include "game/MaxPlayers.h"
#ifdef MODULE_ALONE
#include "alone/CPlayer.h"
#endif
#include "game/StateCCP.h"
#include "game/StateCMonster.h"
#include "game/Camera.h"
#include "game/main/CellArray.h"
#include "game/main/mpsStream.h"
#include "game/StateCC.h"
#include "game/Item.h"
#include "game/Effect.h"
#include "game/ManualMsgRecver.h"

extern const char* gCitizenNames[0x26C];
extern CellArray gObjectTable;
extern "C" {
}
int CountPlayers();               // (CMyPlayer.cpp)
extern "C" {
u8 IsFieldSpotFree(CameraField* field, f32 radius, const Vec3* to, void* at, int flags); // whether the ground is free
void Vec2ToXZ(Vec3* out, const Vec2* in); // (x, 0, y) (main.dol)
}
extern "C" const char* const gMsgHeldOutHand; // "held out a hand"
extern "C" const char* const gMsgLostConsciousness; // "lost consciousness"
extern "C" const u32 gFloatTextDamageColor;         // the red of damage numbers
extern const char* gMsgMonsterEscaped;
extern "C" {
void LearnTechniques(CControllablePlayer* player, int a, const void* b, u8 c); // (CControllablePlayer.cpp)
u8 IsInChainOf__FP9CCreatureP9CCreature(CCreature* creature, CCreature* other);   // (placeholder)
void* ToNetPlayer(CCreature* player);                    // the remote player (CNetPlayer.cpp)
void NetPlayerEquip(void* player, int item, int a);         // equips (CNetPlayer.cpp)
void NetPlayerUnequip(void* player, int item, int a);         // unequips (CNetPlayer.cpp)
void PutOnItem(CMyPlayer* player, CItem* item, int a); // equips (CMyPlayer_2.cpp)
void TakeOffItem(CMyPlayer* player, CItem* item, int a); // unequips (CMyPlayer_2.cpp)
unsigned long strlen(const char* s);
extern const char* const gMsgCannotGo;
extern const char* const gMsgInheritedTraitCount;
extern const char* const gMsgEquippedShort;
extern const char* const gMsgEquippedLong;
extern const char* const gMsgUnequipped;
extern const char* const gMsgGainedTraitFire;
extern const char* const gMsgGainedTraitCold;
extern const char* const gMsgGainedTraitWind;
extern const char* const gMsgGainedTraitLightning;
extern const char* const gMsgGainedTraitNoSleep;
extern const char* const gMsgGainedTraitNoPoison;
extern const char* const gMsgInheritedTraitFire;
extern const char* const gMsgInheritedTraitCold;
extern const char* const gMsgInheritedTraitWind;
extern const char* const gMsgInheritedTraitLightning;
extern const char* const gMsgInheritedTraitNoSleep;
extern const char* const gMsgInheritedTraitNoPoison;
extern const char* const gMsgInheritedTraitStatsUp;
extern const char* const gMsgInheritedTraitFeedback;
extern const char* const gMsgInheritedTraitSeeInvisible;
extern const char* const gMsgInheritedTraitFire16;
extern const char* const gMsgInheritedTraitLightning17;
extern const char* const gMsgInheritedTraitPoisonResist;
}
// A flag and a value (FlagAndValue.cpp).
struct FlagAndValue {
    u8 IsSet();
    void SetChecked(u16 value);
    u16 Get();
    void Set(u16 value);

    /* 0x0 */ s8 mFlag;
    /* 0x2 */ u16 mValue;
};

CItem* FindItem(u16 id); // (placeholder)
f32 GetDirAngle(s8 dir);
extern "C" {
void SetExpShown(CCreature* creature, int value, s16 frames); // (CCreature.cpp)
void SetHpShown(CCreature* creature, s16 value, s16 frames); // (CCreature.cpp)
void SetPowerShown(CCreature* creature, s16 value, s16 frames); // (CCreature.cpp)
extern const char* const gMsgThinking;
}
class ActionTargetReader {
public:
    ActionTargetReader(void* buf, u32 size);
    u8 Next(ActionTarget* target);

    /* 0x00 */ MemReader mReader;
    /* 0x10 */ u32 mSize;
};
// Warps a player (MotionStateCCPWarp.cpp).
class MotionStateCCPWarp : public MotionStateCCreature {
public:
    MotionStateCCPWarp(const Vec3& to) : mTo(to) {}
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);

    /* 0x04 */ Vec3 mTo;
    /* 0x10 */ u8 unk10[8];
};

// An angle read from a message.
struct Angle {
    f32 mValue;
};
// The facing slots of a chain message (their constructor is in CCreature.cpp).
struct AngleSlot {
    AngleSlot();
    f32 mValue;
};

// Switches the creature's motion; the new one must differ.
static inline void SetMotion(CCreature* c, TState<CCreature>* state) {
    if (state && c->mMotions.mCurrent == state) {
        while (true) {
        }
    }
    c->mMotions.Change(state);
}
const char* AbioName(int id); // a technique's name (CAbio.cpp)
extern "C" void fn_800087E0(f32* angle, const Vec2* from, const Vec2* to);
extern "C" void PlaySoundAtPosition(int sound, const Vec3& pos, u8 volume, s16 a, u8 attenuate);
extern "C" void ReportStuckInFieldObject(CCreature* creature, int a); // (CCreature.cpp)
extern "C" {
void ShowSystemMessage(void* log, const char* text, int a); // adds a line to the message log (main.dol)
extern void* gSystemMessageFrame;                            // the message log
u8 IsCreatureInWayAt(CCreature* creature, Camera* camera, const Vec2* pos, int level);
void ClearCreatureMotionQueue(void* motion);    // (placeholder)
void ResetSentControl(CCreature* creature); // (CCreature.cpp)
void ApplyFollowCamera(CameraFollow* f); // the camera takes up its followed point (CameraFollow.cpp)
int sprintf(char* buf, const char* format, ...);
extern const char* const gMsgLearnedTechnique; // "learned %s" (placeholder)
extern const char* const gMsgCouldNotJoinHands;
extern const char* const gMsgHandCannotReach;
extern const char* const gMsgCannotJoinHandsWell;
extern const char* const gMsgHandsAreFull;
extern const char* const gMsgLeaderCannotOfferHand;
extern const char* const gMsgNoHandPartner;
extern const char* const gMsgAlreadyHoldingHands;
extern const char* const gMsgGolemJoinsOnlyOwner;
extern const char* const gMsgCannotCarryInHands7;
extern const char* const gMsgCannotCarryThat;
extern const char* const gMsgCannotCarryInHands9;
extern const char* const gMsgCannotJoinWhileCarrying;
extern const char* const gMsgCannotJoinNow;
extern const char* const gMsgHandsNotPossible;
extern const char* const gMsgNoBondFormed;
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


// Walks the creatures binding a player (BindCCrIteratorPl.cpp).
class BindCCrIterator {
public:
    virtual u8 Done() = 0;
    virtual void Next() = 0;
    virtual CCreature* GetObject() const = 0;
};
class BindCCrIteratorPl : public BindCCrIterator {
public:
    virtual u8 Done();
    virtual void Next();
    virtual CCreature* GetObject() const;

    /* 0x4 */ CControllablePlayer* mPlayer;
    /* 0x8 */ s8 mIndex;
    /* 0xC */ int mKind;
};
class NearBindCCrIteratorPl : public BindCCrIteratorPl {
public:
    NearBindCCrIteratorPl(CControllablePlayer* player);
};
class RemoteBindCCrIteratorPl : public BindCCrIteratorPl {
public:
    RemoteBindCCrIteratorPl(CControllablePlayer* player);
};

extern "C" {
CCreature* ObjArrayFindById(CellArray* table, u16 id); // the object with an ID (main.dol)
u8 RandomRangeU8(void* rng, u8 lo, u8 hi);          // a random number in [lo, hi] (main.dol)
extern u8 gRandom[];                         // the game's random generator
}

BindIter RemovePreBinder(CPlayer* player, const BindIter& it); // fn_3_34894 (placeholder)
BindIter RemoveNearBinder(CPlayer* player, const BindIter& it); // fn_3_34C40 (placeholder)
void PlaySituationTune(); // (unk_083xxx)
extern "C" void DropIdlePreBinders(CPlayer* player);         // (placeholder)
u8 HasBinderKind(const CPlayer* player, int mask);          // fn_3_3464C (placeholder)
void ReleasePreBinders(CPlayer* player);              // fn_3_34E90 (placeholder)
bool BindsMonster(const CPlayer* player, const CMonster* monster);

// The citizen name of a kind (as the server's inline Creature::GetName).
static inline const char* PlayerKindName(int kind) {
    if (kind == 0) {
        while (true) {
        }
    }
    if (kind >= 0x26C) {
        while (true) {
        }
    }
    return gCitizenNames[kind];
}

CPlayer::CPlayer(u16 id, int type, int a, int b, int c, int d, s16 e, s16 f)
    : CCreature(id, type, a, b, c, d, e, f) {
    mBinders.mCount = 0;
    mDevilized = 0;
    mCurse = 0;
    mModel = new AppearanceCPlayer(this);
    if (!mModel) {
        while (true) {
        }
    }
    InitModel(mModelId, 0);
    mLabel.SetText(PlayerKindName(mModelId));
    mWarn = 0;
}

void* CPlayer::operator new(unsigned long size) {
    if (CountPlayers() < MAX_PLAYERS) {
        return gObjectTable.Alloc(size);
    }
    return 0;
}

void CPlayer::VDC() {
    if (((CControllablePlayer*)this)->IsBusy()) {
        DropIdlePreBinders(this);
    }
    if (mWarn) {
        if (--mWarnTimer <= 0) {
            mWarnTimer = 150;
            { FloatText* ft = &mFloatText; ft->ShowColored(gMsgHeldOutHand, gFloatTextColor); }
        }
    }
    CCreature::VDC();
}

void CPlayer::SetStats(u8 a, u8 b, s16 c) {
    ApplyStats();
    if (c == -1) {
        mDelayedMaxHp = GetMaxHp();
        mDelayedMaxPower = GetMaxPower();
    }
}

u8 CPlayer::V58(void* camera_, const Vec2* to) {
    f32 radius = mRadius;
    if (((Camera*)camera_)->GetField() && V5C()) {
        Vec3 at;
        Vec2ToXZ(&at, to);
        if (!IsFieldSpotFree(((Camera*)camera_)->GetField(), radius, &at, mCells, 0x20)) {
            return 0;
        }
    }
    return 1;
}

void CControllablePlayer::CancelInput() {
    if (!V74()) {
        PointerSlot it;
        for (it.Set(this); it.mPtr; ((CreatureRef*)&it)->Refresh()) {
            ((CCreature*)it.Get())->SetModelFlag(0);
        }
    }
}

u8 CControllablePlayer::IsBusy() {
    return HasBinderKind(this, 4);
}

bool PreBindsMonster(const CPlayer* player, const CMonster* monster) {
    BindEntry key = {0, 4};
    key.mId = monster->mBeamNode;
    return FindBinder(player->mBinders, key) >= 0;
}

void UpdatePreBind(CPlayer* player, CMonster* monster) {
    if (!monster) {
        while (true) {
        }
    }
    if (PreBindsMonster(player, monster)) {
        BindEntry key = {0, 4};
        key.mId = monster->mBeamNode;
        BindIter it = FindIter(&player->mBinders, key);
        RemovePreBinder(player, it);
    }
}

bool CPlayer::V64(Creature* other_) {
    CCreature* other = (CCreature*)other_;
    if (other->mType & 0x20) {
        return BindsMonster(this, (CMonster*)other);
    }
    return 0;
}

u8 CPlayer::CanGuard() const {
    return HasBinderKind(this, 1);
}

bool BindsMonster(const CPlayer* player, const CMonster* monster) {
    BindEntry key = {0, 1};
    key.mId = monster->mBeamNode;
    return FindBinder(player->mBinders, key) >= 0;
}

// The number of creatures binding it from near.
u8 CPlayer::VA0() const {
    u8 count = 0;
    for (BindCursor it(&mBinders); !it.IsEnd(); ++it) {
        if ((*it).mKind == 1) {
            count++;
        }
    }
    return count;
}

// A random creature binding the player from near.
// A random index into the binders.
static inline u8 PickBinder(u8 count) { return RandomRangeU8(gRandom, 0, count - 1); }
CCreature* FindBindEscape(CControllablePlayer* player) {
    u8 count = player->VA0();
    if (count) {
        u8 pick = PickBinder(count);
        NearBindCCrIteratorPl it = NearBindCCrIteratorPl(player);
        for (; !it.Done(); it.Next()) {
            if (!pick) {
                return it.GetObject();
            }
            pick--;
        }
        while (true) {
        }
    }
    return 0;
}

// Adds a creature binding the player from afar.
void CPlayer::VE8(CCreature* monster) {
    BindEntry key = {0, 2};
    key.mId = monster->mBeamNode;
    AddBinder(mBinders, key);
}

// Removes a creature binding the player from afar.
void CPlayer::VEC(CCreature* monster) {
    BindEntry key = {0, 2};
    key.mId = monster->mBeamNode;
    BindIter it = FindIter(&mBinders, key);
    mBinders.Erase(it);
}

// The creatures binding the player by any of the kinds in flags.
BinderList CPlayer::VA4(int flags) const {
    BinderList list;
    for (BindCursor it(&mBinders); !it.IsEnd(); ++it) {
        if (flags & (*it).mKind) {
            list.Add(ObjArrayFindById(&gObjectTable, (*it).mId));
        }
    }
    return list;
}

u8 HasBinderKind(const CPlayer* player, int mask) {
    for (BindCursor it(&player->mBinders); !it.IsEnd(); ++it) {
        if (mask & (*it).mKind) {
            return 1;
        }
    }
    return 0;
}

// A monster starts binding the player from near: the player walks to it
// unless busy.
void AddPreBinder(CPlayer* player, CMonster* monster, const Vec2* to, const f32* angle, u8 slow) {
    if (!monster) {
        while (true) {
        }
    }
    if (PreBindsMonster(player, monster)) {
        while (true) {
        }
    }
    u8 move = 0;
    if (!((CControllablePlayer*)player)->IsBusy() && !player->CanGuard()) {
        move = 1;
    }
    BindEntry key = {0, 4};
    key.mId = monster->mBeamNode;
    if (AddBinder(player->mBinders, key)) {
        if (move) {
            player->mMoveTo = *to;
            player->mMover.Start(player, &player->mMoveTo, angle, 1, 0, slow ? 0 : 1, 2.0f);
        }
        player->VE0(monster);
    }
}

BindIter RemovePreBinder(CPlayer* player, const BindIter& it) {
    if ((*it).mKind != 4) {
        while (true) {
        }
    }
    CCreature* c = ObjArrayFindById(&gObjectTable, (*it).mId);
    CMonster* monster = (CMonster*)c;
    BindIter next = player->mBinders.Erase(it);
    monster->EndPreBind(player);
    player->VE4(monster);
    return next;
}

// A monster binds the player.
void CPlayer::VF0(CCreature* other) {
    CPlayer* player = this;
    CMonster* monster = (CMonster*)other;
    if (!monster) {
        while (true) {
        }
    }
    if (BindsMonster(player, monster)) {
        return;
    }
    if (PreBindsMonster(player, monster)) {
        return;
    }
    BindEntry key = {0, 1};
    key.mId = monster->mBeamNode;
    if (AddBinder(player->mBinders, key)) {
        monster->StartBind(player);
    }
    PlaySituationTune();
}

void UpdateBind(CPlayer* player, CMonster* monster) {
    if (!monster) {
        while (true) {
        }
    }
    if (PreBindsMonster(player, monster)) {
        UpdatePreBind(player, monster);
    } else {
        BindEntry key = {0, 1};
        key.mId = monster->mBeamNode;
        RemoveNearBinder(player, FindIter(&player->mBinders, key));
    }
}

BindIter RemoveNearBinder(CPlayer* player, const BindIter& it) {
    if (it.IsEnd()) {
        while (true) {
        }
    }
    if ((*it).mKind != 1) {
        while (true) {
        }
    }
    CMonster* monster = (CMonster*)ObjArrayFindById(&gObjectTable, (*it).mId);
    BindIter next = player->mBinders.Erase(it);
    if (!player->CanGuard()) {
        player->VF8();
        PlaySituationTune();
    }
    monster->EndBind(player);
    return next;
}

void CPlayer::VF4() {
    ReleasePreBinders(this);
    for (BindIter it(&mBinders); !it.IsEnd();) {
        if ((*it).mKind == 1) {
            it = RemoveNearBinder(this, it);
        } else {
            ++it;
        }
    }
    if (CanGuard()) {
        while (true) {
        }
    }
}

void ReleasePreBinders(CPlayer* player) {
    for (BindIter it(&player->mBinders); !it.IsEnd();) {
        if ((*it).mKind == 4) {
            it = RemovePreBinder(player, it);
        } else {
            ++it;
        }
    }
}

// Drops the pre-binders that have stopped walking.
extern "C" void DropIdlePreBinders(CPlayer* player) {
    if (player->mMover.mActive) {
        return;
    }
    for (BindIter it(&player->mBinders); !it.IsEnd(); ++it) {
        if ((*it).mKind == 4) {
            CMonster* monster = (CMonster*)ObjArrayFindById(&gObjectTable, (*it).mId);
            if (!monster) {
                while (true) {
                }
            }
            if (!monster->mMover.mActive) {
                BindEntry key = {0, 4};
                key.mId = monster->mBeamNode;
                player->mBinders.Remove(key);
                player->VF0(monster);
            }
        }
    }
}

void CPlayer::VA8() {
    if (!(mAbsentFlags & 2)) {
        FloatText* t = &mFloatText;
        t->mNextDelay = 7;
        u32 color = gFloatTextDamageColor;
        t->Show(gMsgLostConsciousness, &color);
        PlaySoundAtPosition(0x9D, GetPosition(), 100, 0, 1);
    }
    CCreature::VA8();
}

// Runs from a monster to to.
void CPlayer::VB0(const Vec2* to) {
    f32 angle;
    fn_800087E0(&angle, &mPos, to);
    mMover.Start(this, to, &angle, 1, 0, 0, 1.0f);
    { FloatText* ft = &mFloatText; ft->ShowColored(gMsgMonsterEscaped, gFloatTextColor); }
}

u8 CPlayer::V70() const {
    return HasBinderKind(this, 2);
}

bool HoldsMonster(const CPlayer* player, const CMonster* monster) {
    BindEntry key = {0, 2};
    key.mId = monster->mBeamNode;
    return FindBinder(player->mBinders, key) >= 0;
}

RemoteBindCCrIteratorPl RemoteBinders(CControllablePlayer* player) {
    return RemoteBindCCrIteratorPl(player);
}

// Stops all motion.
void StopMotion(CPlayer* player) {
    if (player->mMotions.mCurrent) {
        player->mMotions.mCurrent->Exit(player->mMotions.mOwner);
    }
    player->mMotions.mCurrent = 0;
    player->mHeight = 0.0f;
    player->mMover.Stop(player);
}

void ResetControl(CPlayer* player, int a) {
    if (!player->V74()) {
        player->SetControl(0, 0, 0, 0);
        PointerSlot it;
        for (it.Set(player); it.mPtr; ((CreatureRef*)&it)->Refresh()) {
            CCreature* c = (CCreature*)it.Get();
            if ((c->mType & 0x10) || ((c->mType & 0x40) && (c->mFlags23 & 0x20))) {
                ReportStuckInFieldObject(c, a);
            }
        }
    }
}

void CPlayer::VBC() {
    if (mModel) {
        delete mModel;
        mModel = 0;
    }
    mModel = new AppearanceCPlayer(this);
    if (!mModel) {
        while (true) {
        }
    }
}

// Changes a part of a player's model while it is disguised (reaction 0x21).
void CCreature::SetPart(int slot, int part) {
    if (mCondition.mSlots[0xB] == 0x21) {
        ((AppearanceCPlayer*)mModel)->SetMotionModel(slot, part);
    }
}

void CPlayer::VFC(const f32* angle) {
    mWarn = 1;
    mWarnTimer = 0;
    if (!(mFlags23 & 0x10)) {
        mFacing = *angle;
    }
    if (!V78()) {
        ((AppearanceCPlayer*)mModel)->Hold(1);
    }
}

// Lets go of a held monster, saying why.
void CPlayer::V100(int reason) {
    CPlayer* player = this;
    player->mWarn = 0;
    ((AppearanceCPlayer*)player->mModel)->Release();
    switch (reason) {
    case 1:
        { FloatText* ft = &player->mFloatText; ft->ShowColored(gMsgCannotJoinHandsWell, gFloatTextColor); }
        break;
    case 2:
        { FloatText* ft = &player->mFloatText; ft->ShowColored(gMsgHandsAreFull, gFloatTextColor); }
        break;
    case 12:
        { FloatText* ft = &player->mFloatText; ft->ShowColored(gMsgLeaderCannotOfferHand, gFloatTextColor); }
        break;
    case 13:
        { FloatText* ft = &player->mFloatText; ft->ShowColored(gMsgNoHandPartner, gFloatTextColor); }
        break;
    case 3:
        { FloatText* ft = &player->mFloatText; ft->ShowColored(gMsgAlreadyHoldingHands, gFloatTextColor); }
        break;
    case 14:
        { FloatText* ft = &player->mFloatText; ft->ShowColored(gMsgCannotJoinNow, gFloatTextColor); }
        break;
    case 15:
        { FloatText* ft = &player->mFloatText; ft->ShowColored(gMsgCannotJoinNow, gFloatTextColor); }
        break;
    case 5:
        { FloatText* ft = &player->mFloatText; ft->ShowColored(gMsgHandsNotPossible, gFloatTextColor); }
        break;
    case 4:
        { FloatText* ft = &player->mFloatText; ft->ShowColored(gMsgCouldNotJoinHands, gFloatTextColor); }
        if (player->mType == 0x4011) {
            ShowSystemMessage(gSystemMessageFrame, gMsgGolemJoinsOnlyOwner, 1);
        }
        break;
    case 6:
        { FloatText* ft = &player->mFloatText; ft->ShowColored(gMsgHandCannotReach, gFloatTextColor); }
        break;
    case 7:
        { FloatText* ft = &player->mFloatText; ft->ShowColored(gMsgHandsAreFull, gFloatTextColor); }
        if (player->mType == 0x4011) {
            ShowSystemMessage(gSystemMessageFrame, gMsgCannotCarryInHands7, 1);
        }
        break;
    case 8:
        { FloatText* ft = &player->mFloatText; ft->ShowColored(gMsgCannotCarryThat, gFloatTextColor); }
        break;
    case 9:
        { FloatText* ft = &player->mFloatText; ft->ShowColored(gMsgHandsAreFull, gFloatTextColor); }
        if (player->mType == 0x4011) {
            ShowSystemMessage(gSystemMessageFrame, gMsgCannotCarryInHands9, 1);
        }
        break;
    case 10:
        { FloatText* ft = &player->mFloatText; ft->ShowColored(gMsgHandsAreFull, gFloatTextColor); }
        if (player->mType == 0x4011) {
            ShowSystemMessage(gSystemMessageFrame, gMsgCannotJoinWhileCarrying, 1);
        }
        break;
    case 11:
        { FloatText* ft = &player->mFloatText; ft->ShowColored(gMsgCouldNotJoinHands, gFloatTextColor); }
        if (player->mType == 0x4011) {
            ShowSystemMessage(gSystemMessageFrame, gMsgNoBondFormed, 1);
        }
        break;
    }
}

int CPlayer::VCC() {
    int level = 0;
    if (IsCreatureInWayAt(this, &gCamera, &mPos, 2)) {
        level = 3;
    } else if (IsCreatureInWayAt(this, &gCamera, &mPos, 1)) {
        level = 2;
    } else if (IsCreatureInWayAt(this, &gCamera, &mPos, 0)) {
        level = 1;
    }
    return level;
}

void CPlayer::V108() {
}

void CPlayer::V10C() {
    ClearCreatureMotionQueue(mMotionQueue);
    mFlags21 &= ~0x10;
    mFlags22 &= ~0x4;
    mFlags21 &= ~0x20;
}

extern "C" {
// Shows an icon over the player (0xFFFF: none).
void ShowPlayerIcon(CCreature* player, u16 id) {
    Balloon* balloon = player->GetBalloon();
    if (id == 0xFFFF) {
        balloon->ClearIcon();
    } else {
        balloon->AddIcon(id);
    }
}

// Shows icons over the player, up to a zero.
void ShowPlayerIcons(CCreature* player, const u16* ids) {
    Balloon* balloon = player->GetBalloon();
    for (int i = 0; ids[i]; i++) {
        if (ids[i] == 0xFFFF) {
            balloon->ClearIcon();
        } else {
            balloon->AddIcon(ids[i]);
        }
    }
}

// The player's position (message 0x203).
struct MsgPosition {
    u8 unk0[4];
    Vec2 mPos;
    f32 mAngle;
};
void PsOn_0203(CPlayer* player, const MsgPosition* msg) {
    player->mPos = msg->mPos;
    if (!(player->mFlags23 & 0x10)) {
        player->mFacing = msg->mAngle;
    }
    if (!(player->mFlags23 & 0x10)) {
        player->mFacing2E8 = player->mFacing;
    }
    ResetSentControl(player);
    if (player->mType == 0x4011) {
        CameraFollow* follow = &gCamera.mFollow;
        f32 ground;
        f32 x = player->mPos.x;
        f32 z = player->mPos.y;
        AppearanceCCreature* model = player->mModel;
        ground = player->GroundHeight();
        Vec3 pos = model->Position();
        f32 y = pos.y - ground;
        if (follow->mCur.mMode != 3) {
            follow->mFollowPos.x = x;
            follow->mFollowPos.y = y;
            follow->mFollowPos.z = z;
        }
        ApplyFollowCamera(follow);
    }
}

// A technique learned or forgotten (message 0x204).
struct MsgTechnique {
    u8 unk0[2];
    s8 mForget;
    u8 mId;
};

// Whether it is the local player's type (0x4011 or 0x4012).
static inline bool IsMyPlayerType(CCreature* c) {
    bool is = false;
    if (c->mType == 0x4011 || c->mType == 0x4012) {
        is = true;
    }
    return is;
}

void PsOn_0204(CPlayer* player, const MsgTechnique* msg) {
    if (!msg->mForget) {
        char buf[0x100];
        sprintf(buf, gMsgLearnedTechnique, AbioName(msg->mId));
        FloatText* t = &player->mFloatText;
        t->mNextDelay = 0;
        u32 color = gFloatTextColor;
        t->Show(buf, &color);
    }
    bool local = IsMyPlayerType(player);
    if (local) {
        u8 id = msg->mId;
        bool ok;
        if (msg->mForget) {
            ok = ((CControllablePlayer*)player)->mTechs.Remove(1, &id);
        } else {
            ok = ((CControllablePlayer*)player)->mTechs.Add(1, &id);
        }
        ((CControllablePlayer*)player)->mTechsShown = ((CControllablePlayer*)player)->mTechs;
        if (!ok) {
            while (true) {
            }
        }
    }
}

// Techniques learned or forgotten (message 0x205).
struct MsgTechniques {
    u8 unk0[2];
    s8 mForget;
    s8 mCount;
    u8 mIds[0x2E];
    s8 mAnnounce;
};
void PsOn_0205(CPlayer* player, const MsgTechniques* msg) {
    if (msg->mAnnounce && !msg->mForget) {
        FloatText* text;
        for (int i = 0; i < msg->mCount; i++) {
            char buf[0x100];
            sprintf(buf, gMsgLearnedTechnique, AbioName(msg->mIds[i]));
            text = &player->mFloatText;
            text->ShowColored(buf, gFloatTextColor);
        }
    }
    bool local = IsMyPlayerType(player);
    if (local) {
        if (msg->mForget) {
            ((CControllablePlayer*)player)->mTechs.Remove(msg->mCount, msg->mIds);
        } else {
            ((CControllablePlayer*)player)->mTechs.Add(msg->mCount, msg->mIds);
        }
        ((CControllablePlayer*)player)->mTechsShown = ((CControllablePlayer*)player)->mTechs;
    }
}

// The player's buffs changed (message 0x211): announces new ones to the
// local player.
struct MsgBuffs {
    u8 unk0[4];
    u32 mBuffs;
    int mTechnique;
    u8 mData[0x13];
    s8 mAnnounce;
};
void PsOn_0211(CControllablePlayer* player, const MsgBuffs* msg) {
    static const char* sItemMsgs[6] = {gMsgGainedTraitFire, gMsgGainedTraitCold, gMsgGainedTraitWind,
                                       gMsgGainedTraitLightning, gMsgGainedTraitNoSleep, gMsgGainedTraitNoPoison};
    static const char* sSkillMsgs[12] = {gMsgInheritedTraitFire, gMsgInheritedTraitCold, gMsgInheritedTraitWind,
                                         gMsgInheritedTraitLightning, gMsgInheritedTraitNoSleep, gMsgInheritedTraitNoPoison,
                                         gMsgInheritedTraitStatsUp, gMsgInheritedTraitFeedback, gMsgInheritedTraitSeeInvisible,
                                         gMsgInheritedTraitFire16, gMsgInheritedTraitLightning17, gMsgInheritedTraitPoisonResist};
    u32 was = player->mBuffs;
    u32 old = was;
    u32 buffs = msg->mBuffs;
    player->mBuffs = buffs;
    if (msg->mAnnounce && player->mType == 0x4011) {
        if ((buffs & 0x3F) && !(was & 0x3F)) {
            for (int i = 0; i < 6; i++) {
                if (buffs & (1 << i)) {
                    ShowSystemMessage(gSystemMessageFrame, sItemMsgs[i], 1);
                    old |= 1 << (i + 7);
                    break;
                }
            }
        }
        int added[12];
        int count = 0;
        for (int i = 0; i < 12; i++) {
            u32 bit = 1 << (i + 7);
            if (!(old & bit) && (msg->mBuffs & bit)) {
                added[count++] = i;
            }
        }
        if (count > 2) {
            char buf[0x80];
            sprintf(buf, gMsgInheritedTraitCount, count);
            ShowSystemMessage(gSystemMessageFrame, buf, 1);
        } else if (count > 0) {
            for (int i = 0; i < count; i++) {
                ShowSystemMessage(gSystemMessageFrame, sSkillMsgs[added[i]], 1);
            }
        }
    }
    bool local = IsMyPlayerType(player);
    if (local) {
        LearnTechniques(player, msg->mTechnique, msg->mData, msg->mAnnounce != 0);
    }
}

// A monster starts binding the player (message 0x206).
struct MsgPreBind {
    u8 unk0[4];
    Vec2 mTo;
    f32 mAngle;
    u16 mMonster;
    Vec2 mMonsterTo;
    f32 mMonsterAngle;
    u8 mFlags;
};
void PsOn_0206(CPlayer* player, const MsgPreBind* msg) {
    CCreature* c = FindCreature(msg->mMonster);
    if (!(c->mType & 0x20)) {
        while (true) {
        }
    }
    CMonster* monster = (CMonster*)c;
    AddPreBinder(player, monster, &msg->mTo, &msg->mAngle, msg->mFlags & 1);
    monster->StartPreBind(player, &msg->mMonsterTo, &msg->mMonsterAngle, (msg->mFlags >> 1) & 1);
}

// A monster starts binding a chain of players (message 0x207).
void PsOn_0207(CPlayer* player, mpsStream* stream) {
    u16 unused;
    u8 flags;
    u16 id;
    Vec2 to;
    f32 angle;
    stream->ReadU16(&unused);
    stream->ReadU8(&flags);
    stream->ReadU16(&id);
    stream->ReadVec2((f32*)&to);
    stream->ReadAngle(&angle);
    Vec2 points[CAMERA_SLOTS];
    AngleSlot angles[CAMERA_SLOTS];
    u32 total;
    stream->ReadU32(&total);
    PointerSlot it;
    it.Set(player);
    u32 count;
    for (count = 0; it.mPtr && count < total; count++) {
        stream->ReadVec2((f32*)&points[count]);
        stream->ReadAngle(&angles[count].mValue);
        ((CreatureRef*)&it)->Refresh();
    }
    CCreature* found = FindCreature(id);
    if (!(found->mType & 0x20)) {
        while (true) {
        }
    }
    CMonster* monster = (CMonster*)found;
    AddPreBinder(player, monster, &points[0], &angles[0].mValue, flags & 1);
    monster->StartPreBind(player, &to, &angle, (flags >> 1) & 1);
    PointerSlot first;
    first.Set(player);
    it.mPtr = first.mPtr;
    ((CreatureRef*)&it)->Refresh();
    for (u32 i = 1; i < count; i++, ((CreatureRef*)&it)->Refresh()) {
        CCreature* c = (CCreature*)it.Get();
        c->mMover.Start(c, &points[i], &angles[i].mValue, 1, 0, 0, 2.0f);
    }
}

// A monster binds the player (message 0x208).
void PsOn_0208(CPlayer* player, const u16* msg) {
    CCreature* monster = FindCreature(msg[1]);
    if (!monster) {
        while (true) {
        }
    }
    if (!(monster->mType & 0x20)) {
        while (true) {
        }
    }
    UpdateBind(player, (CMonster*)monster);
}

// The binders let go (message 0x209).
void PsOn_0209(CPlayer* player) {
    player->VF4();
}

// message 0x20A
void PsOn_020A(CPlayer* player, const u16* msg) {
    CCreature* target = FindCreature(msg[1]);
    if (!IsInChainOf__FP9CCreatureP9CCreature(player, target)) {
        { FloatText* ft = &player->mFloatText; ft->ShowColored(gMsgCannotGo, gFloatTextColor); }
    }
}

// An item equipped or put away (message 0x20B).
struct MsgEquip {
    u8 unk0[2];
    u16 mItem;
    u16 mKind;
    s8 mEquip;
    s8 mAnnounce;
};
void PsOn_020B(CControllablePlayer* player, const MsgEquip* msg) {
    int kind = msg->mKind;
    if (player->mType == 0x4011) {
        CMyPlayer* me = ToMyPlayer(player);
        CItem* item = FindItem(msg->mItem);
        if (msg->mEquip) {
            PutOnItem(me, item, 0);
        } else {
            TakeOffItem(me, item, 0);
        }
    } else if (player->mType == 0x4013) {
        void* other = ToNetPlayer(player);
        if (msg->mEquip) {
            NetPlayerEquip(other, kind, 0);
        } else {
            NetPlayerUnequip(other, kind, 0);
        }
    } else {
        while (true) {
        }
    }
    if (msg->mAnnounce) {
        char buf[0x20];
        if (msg->mEquip) {
            if (strlen(gItemNames[kind]) <= 0x12) {
                sprintf(buf, gMsgEquippedShort, gItemNames[kind]);
            } else {
                sprintf(buf, gMsgEquippedLong, gItemNames[kind]);
            }
            { FloatText* ft = &player->mFloatText; ft->ShowColored(buf, gFloatTextColor); }
            switch (ItemSubtype(kind)) {
            case 0:
                player->mMotions.Change(new ((CCreature*)player) MotionStateCCMES(0x8F));
                break;
            case 1:
                player->mMotions.Change(new ((CCreature*)player) MotionStateCCMES(0x90));
                break;
            case 2:
                player->mMotions.Change(new ((CCreature*)player) MotionStateCCMES(0x91));
                break;
            }
        } else {
            sprintf(buf, gMsgUnequipped, gItemNames[kind]);
            { FloatText* ft = &player->mFloatText; ft->ShowColored(buf, gFloatTextColor); }
            player->mMotions.Change(new ((CCreature*)player) MotionStateCCMES(0x92));
        }
    }
}

// A weapon effect (message 0x20D).
struct MsgEffect {
    u8 unk0[4];
    int mId;
    s16 mStart;
    s16 mDuration;
    f32 mScale;
    u8 mBytes[6];
};
void PsOn_020D(CCreature* player, const MsgEffect* msg) {
    EffectSpec spec = {0, 0, 0, 0.0f, 0, 0, 0, 0, 0, 0};
    spec.mId = msg->mId;
    spec.mStart = msg->mStart;
    spec.mDuration = msg->mDuration;
    spec.mScale = msg->mScale;
    spec.mJoint = msg->mBytes[0];
    spec.mFollowMode = msg->mBytes[1];
    spec.mScaleMode = msg->mBytes[2];
    spec.mVariant = msg->mBytes[3];
    spec.mAdditive = msg->mBytes[4];
    spec.mCheckField = msg->mBytes[5];
    DropIfDead(new (4) EffectCCrWeapon(&spec, player));
}

// message 0x20E
void PsOn_020E(CCreature* player) {
    { FloatText* ft = &player->mFloatText; ft->ShowColored(gMsgThinking, gFloatTextColor); }
}

// Shows or hides the weapon (message 0x20C).
void PsOn_020C(CCreature* player, const u8* msg) {
    ((AppearanceCPlayer*)player->mModel)->SetWeaponShow(msg[2]);
}

// Starts holding a monster (message 0x20F).
void PsOn_020F(CPlayer* player, const u8* msg) {
    player->VFC((const f32*)(msg + 4));
}

// Lets go of a monster (message 0x210).
void PsOn_0210(CPlayer* player, const u8* msg) {
    player->V100(msg[2]);
}

// Warps (message 0x214).
void PsOn_0214(CCreature* player, const u8* msg) {
    player->ChangeMotion(new (player) MotionStateCCPWarp(*(const Vec3*)(msg + 4)));
}

// message 0x215
void PsOn_0215(CCreature* player, const u8* msg) {
    if (player->GetCharge()) {
        *player->GetCharge() = *(const int*)(msg + 4);
    }
}

// Status changes as action targets (message 0x216).
void PsOn_0216(CCreature* player, const u8* msg) {
    ActionTarget target;
    ActionTargetReader reader((void*)(msg + 8), *(const u32*)(msg + 4));
    reader.Next(&target);
    SetExpShown(player, *(int*)&target.mRaw[4], 30);
    SetHpShown(player, *(s16*)&target.mRaw[8], 30);
    SetPowerShown(player, *(s16*)&target.mRaw[0xA], 30);
}

// Flashes (message 0x218).
void PsOn_0218(CCreature* player, const u8* msg) {
    if (((const s8*)msg)[2]) {
        player->mModelId = 0x12;
        ((AppearanceCPlayer*)player->mModel)->StartFlash(1);
        EffectSpec spec = {0x628, 0, 0, 1.0f, 0, 0, 1, 0, 1, 1};
        EffectPtr<EffectCCr> effect;
        effect.Set(new (4) EffectCCr(&spec, player));
        EffectCCr* e = effect.mEffect;
        e->mColor.r = 0x96;
        e->mColor.g = 0x50;
        e->mColor.b = 0xFF;
        e->mColor.a = 0xFF;
    } else {
        player->mModelId = 0x11;
        ((AppearanceCPlayer*)player->mModel)->StartFlash(0);
        EffectSpec spec = {0x628, 0, 0, 1.0f, 0, 0, 1, 0, 1, 1};
        EffectPtr<EffectCCr> effect;
        effect.Set(new (4) EffectCCr(&spec, player));
        EffectCCr* e = effect.mEffect;
        e->mColor.r = 0x96;
        e->mColor.g = 0x50;
        e->mColor.b = 0xFF;
        e->mColor.a = 0xFF;
    }
    player->ApplyStats();
    player->SetHp(*(const s16*)(msg + 4));
}

// A monster throws the player (message 0x212).
struct MsgThrow {
    u8 unk0[4];
    Vec2 mTo;
    f32 mAngle;
    u16 mMonster;
    Vec2 mMonsterTo;
};
void PsOn_0212(CCreature* player, const MsgThrow* msg) {
    player->mMover.Start(player, &msg->mTo, &msg->mAngle, 1, 0, 0, 0.5f);
    CCreature* monster = FindCreature(msg->mMonster);
    if (!monster) {
        while (true) {
        }
    }
    f32 angle = GetDirAngle(0);
    monster->mMover.Start(monster, &msg->mMonsterTo, &angle, 1, 0, 0, 0.5f);
    PlaySoundAtPosition(0xD2, monster->GetPosition(), 100, 0, 1);
    CControllablePlayer* local = IsMyPlayerType(player) ? (CControllablePlayer*)player : 0;
    if (local && local->GetInputMode() == 8) {
        local->ReturnToNormal();
    }
}

// message 0x213
void PsOn_0213(CCreature* player) {
    CControllablePlayer* local = IsMyPlayerType(player) ? (CControllablePlayer*)player : 0;
    if (local && local->GetInputMode() == 8) {
        local->ReturnToNormal();
    }
}

// The charge (message 0x219).
void PsOn_0219(CCreature* player, const u8* msg) {
    if (!player->V88()) {
        while (true) {
        }
    }
    FlagAndValue* charge = player->V88();
    if (((const s8*)msg)[2]) {
        u16 v = *(const u16*)(msg + 4);
        charge->mFlag = 1;
        charge->mValue = v;
    } else {
        u16 v = *(const u16*)(msg + 4);
        charge->mFlag = 0;
        charge->mValue = v;
    }
}

// message 0x21A
void PsOn_021A(CCreature* player) {
    if (!player->V88()) {
        while (true) {
        }
    }
    FlagAndValue* charge = player->V88();
    charge->mFlag = 1;
    charge->mValue = 0;
}

// message 0x21B
void PsOn_021B(CCreature* player, const u16* msg) {
    if (!player->V88()) {
        while (true) {
        }
    }
    player->V88()->Set(msg[1]);
}

// message 0x217
void PsOn_0217() {
}
}

CControllablePlayer* ControllerOf(CCreature* creature) {
    if (!(creature->mType & 0x10)) {
        while (true) {
        }
    }
    return (CControllablePlayer*)creature;
}
