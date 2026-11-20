// The player controlled from this console (client): input, menus, action
// states and techniques. Placeholder names.
// NONMATCHING: draft, in progress.
#include "game/StateCCP.h"
#include "game/StateCMonster.h"
#include "game/MenuTechnique.h"
#include "game/Camera.h"
#include "game/NetMsg.h"

extern "C" {
void fn_3_29248(CControllablePlayer* player); // (CMyPlayer.cpp)
void fn_3_292A8(CControllablePlayer* player); // (CMyPlayer.cpp)
int fn_80022728(s8 x, s8 y);                  // the stick's direction (main.dol)
int fn_80022944(f32* angle, PlayerPad* pad);  // the direction pressed (main.dol)
void fn_800088D0(Vec2* pos, const f32* angle, f32 distance); // moves pos along angle (main.dol)
f32 fn_8000874C(const Vec2* a, const Vec2* b); // the distance (main.dol)
u8 fn_8001A830(void* rng, u8 lo, u8 hi);      // a random number (main.dol)
extern u8 lbl_801ACAA4[];                     // the game's random generator
CCreature* fn_3_BDB8(Camera* camera, CCreature* self, const Vec2* at, int level); // the creature in the way
u8 fn_3_875F4(CCreature* creature, CCreature* other);
void fn_3_1DE74(CControllablePlayer* player, const Vec2* to); // (placeholder)
void fn_3_21004(CCreature* creature);         // (CCreature.cpp)
CCreature* fn_3_22EC0(CCreature* creature, int a); // the creature holding it
extern const char* const lbl_3_rodata_26B08;
}
f32 GetDirAngle(s8 dir);
f32 ReachDistance(CCreature* a, CCreature* b);
f32 CreatureDistance(CCreature* a, CCreature* b);
u8 CanControlCamera(CCreature* creature);
u8 IsActionBlocked(int value);
bool BindsMonster(CCreature* obj, CMonster* monster);
bool PreBindsMonster(CCreature* obj, CMonster* monster);
extern "C" {
u8 fn_3_8550C(CCreature* creature, CCreature* other); // (placeholder)
void fn_3_83E94();
void fn_3_182DC(CameraFollow* follow, f32 distance); // (placeholder)
extern int __float_max[];
}
// Walks the objects of a kind (ObjectIters00B71C.cpp).
struct KindRange {
    KindRange(void* table, int from, int count, int kind);
    void Next();

    CCreature** mBegin;
    CCreature** mEnd;
    CCreature** mCur;
    int mKind;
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
class RemoteBindCCrIteratorPl : public BindCCrIteratorPl {
public:
    RemoteBindCCrIteratorPl(CControllablePlayer* player);
};
RemoteBindCCrIteratorPl RemoteBinders(CControllablePlayer* player);
u8 IsAngleNear(f32 a, f32 b, f32 range);
extern CCreature* gLocalPlayer;
extern CCreature* gSubPlayer;
struct CreatureRef2 {
    void Refresh();
    CCreature* mCreature;
};

// Gains between two levels (CCreature.cpp).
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

extern const char* gMsgMonsterEscaped;
extern "C" {
void fn_3_1D67C(CControllablePlayer* player); // (placeholder)
u8 fn_3_10C7C(int status);                    // whether the status blocks menus (placeholder)
void* fn_80013694(unsigned long size);        // Menu's operator new (main.dol)
void fn_3_6B458(void* menu, CControllablePlayer* player, void* stack, const void* callback, const int* a, CControllablePlayer* user);
void fn_3_6B01C(void* menu, CControllablePlayer* player, void* stack, const void* callback, CControllablePlayer* user);
int fn_3_1CEE4(void* user);
int fn_3_1CF0C(void* user);
extern const char* const lbl_3_rodata_26E3C; // "escape" (placeholder)
extern const char* const lbl_3_rodata_26E40; // "struggle" (placeholder)
}
// An entry of a ring menu (as Menu.h's MenuItemRing, which this unit can't include).
class Menu;
class MenuItemRing {
public:
    MenuItemRing() : m0(0) {}

    /* 0x0 */ int m0;
    /* 0x4 */ // vtable

    virtual const char* GetLabel(void* user) = 0;
    virtual void Update(void* user, Menu* menu) {}
    virtual int IsEnabled(void* user) { return 1; }
    virtual int Run(void* user, Menu* menu) = 0;
    virtual const char* GetHelp(void* user) { return 0; }
};
class CControllablePlayer::BmiRingAttack : public MenuItemRing {
public:
    BmiRingAttack();
    virtual const char* GetLabel(void* user);
    virtual int IsEnabled(void* user);
    virtual int Run(void* user, Menu* menu);
    virtual const char* GetHelp(void* user);
};
class CControllablePlayer::BmiRingDefense : public MenuItemRing {
public:
    BmiRingDefense();
    virtual const char* GetLabel(void* user);
    virtual int IsEnabled(void* user);
    virtual int Run(void* user, Menu* menu);
};
class CControllablePlayer::BmiRingEscape : public MenuItemRing {
public:
    BmiRingEscape();
    virtual const char* GetLabel(void* user);
    virtual int IsEnabled(void* user);
    virtual int Run(void* user, Menu* menu);
};
extern "C" {
extern const char* const lbl_3_rodata_26E34; // "attack" (placeholder)
extern const char* const lbl_3_rodata_26E38; // "defend" (placeholder)
void fn_8001B56C(int value, char* out);      // formats a number (main.dol)
double pow(double x, double y);
int sprintf(char* buf, const char* format, ...);
}

// A menu callback and its argument.
struct MenuCallback {
    int (*mFunc)(void* user);
    int mArg;
};

class StateCCPHPZero : public ActionStateCCP {
public:
    virtual void Update(CControllablePlayer* owner);
    virtual void Enter(CControllablePlayer* owner);
    virtual void Exit(CControllablePlayer* owner);
    virtual int GetId();
};
class StateCCPBindMenu : public ActionStateCCP {
public:
    virtual void Update(CControllablePlayer* owner);
    virtual void Enter(CControllablePlayer* owner);
    virtual void Exit(CControllablePlayer* owner);
    virtual int GetId();

    /* 0x4 */ u8 mCameraMode;
};
class StateCCPBindEscape : public ActionStateCCP {
public:
    StateCCPBindEscape(CControllablePlayer* owner, const Vec2* to);
};

class StateCCPNormal : public ActionStateCCP {
public:
    virtual void Update(CControllablePlayer* owner);
    virtual void Enter(CControllablePlayer* owner);
    virtual void Exit(CControllablePlayer* owner);
    virtual int GetId();
};

// Takes the action-state buffer not in use.
void* operator new(u32 size, CControllablePlayer* owner) {
    u8* a = owner->mStates.mBufA;
    u8* b = owner->mStates.BufB();
    if (size > (u32)(b - a)) {
        while (true) {
        }
    }
    if ((u8*)owner->mStates.mState == a) {
        return b;
    }
    return a;
}

CControllablePlayer::CControllablePlayer(int id, int type, int a, int b, int c, int d, int e, s16 f,
                                         const u8* techs)
    : CPlayer(id, type, a, b, c, d, e, f) {
    mMenu = 0;
    m420 = 0.0f;
    m442 = 0;
    mConfusedTimer = 0;
    mControlDelay = 8;
    mWarping = 0;
    mShownHp = mHp;
    mShownPower = mPower;
    mTarget42E = 0xFFFF;
    mPowerStep = 0;
    mHpStep = 0;
    m434 = mFacing;
    m444 = 0;
    mTechs.Add(TechniqueArray::CountIds(techs), techs);
    mTechsShown = mTechs;
    m4B8 = 0;
    m4BC = 0;
    m430 = 0;
    m4C0 = 0;
    fn_3_29248(this);
    ChangeState(this, new (this) StateCCPNormal);
}

void CControllablePlayer::V90() {
    fn_3_292A8(this);
    CCreature::V90();
}

void CControllablePlayer::UpdateShownHp() {
    if (mShownHp < mConditions.mCount) {
        if (mHpStep == 0) {
            mHpStep = (mConditions.mCount - mShownHp) / 30;
            if (mHpStep == 0) {
                mHpStep = 1;
            }
        }
        mShownHp += mHpStep;
        if (mShownHp > mConditions.mCount) {
            mShownHp = mConditions.mCount;
            mHpStep = 0;
        }
    } else if (mShownHp > mConditions.mCount) {
        if (mHpStep == 0) {
            mHpStep = (mShownHp - mConditions.mCount) / 7;
            if (mHpStep == 0) {
                mHpStep = 1;
            }
        }
        mShownHp -= mHpStep;
        if (mShownHp < mConditions.mCount) {
            mShownHp = mConditions.mCount;
            mHpStep = 0;
        }
    } else {
        mHpStep = 0;
    }
    if (mShownHp > mConditionMax) {
        mShownHp = mConditionMax;
        mHpStep = 0;
    }
}

void CControllablePlayer::UpdateShownPower() {
    if (mShownPower < mPower338) {
        if (mPowerStep == 0) {
            mPowerStep = (mPower338 - mShownPower) / 30;
            if (mPowerStep == 0) {
                mPowerStep = 1;
            }
        }
        mShownPower += mPowerStep;
        if (mShownPower > mPower338) {
            mShownPower = mPower338;
            mPowerStep = 0;
        }
    } else if (mShownPower > mPower338) {
        if (mPowerStep == 0) {
            mPowerStep = (mShownPower - mPower338) / 7;
            if (mPowerStep == 0) {
                mPowerStep = 1;
            }
        }
        mShownPower -= mPowerStep;
        if (mShownPower < mPower338) {
            mShownPower = mPower338;
            mPowerStep = 0;
        }
    } else {
        mPowerStep = 0;
    }
    if (mShownPower > mPowerMax33A) {
        mShownPower = mPowerMax33A;
        mPowerStep = 0;
    }
}

// Level changes: learns or forgets the techniques of the levels between.
void CControllablePlayer::SetStats(int a, int b, s16 c) {
    CPlayer::SetStats(a, b, c);
    LevelUpInfo info;
    ((CLevelUpCreature*)this)->GetLevelUp(&info, a, b);
    if ((u8)b > (u8)a) {
        mTechs.Add(info.mTechCount, info.mTechs);
    } else {
        mTechs.Remove(info.mTechCount, info.mTechs);
    }
    if (c != -1) {
        m4B8 = c;
    } else {
        mTechsShown = mTechs;
    }
}

void CControllablePlayer::SetControl(int a, int b, int c, int d) {
    mControlDelay = 7;
    CCreature::SetControl(a, b, c, d);
}

void CControllablePlayer::SetControlLater(int a, int b) {
    if (mControlDelay) {
        mControlDelay--;
    } else {
        SetControl(a, b, 0, 0);
    }
}

// Walks by the pad; returns whether it moved.
u8 CControllablePlayer::CanWalk() {
    u8 walked = 0;
    mWalkMode = 0;
    PlayerPad* pad = &mPad;
    u8 hit = 0;
    s8 last = mWalkFlag;
    mWalkFlag = fn_80022DE0(pad) ? fn_80022728(lbl_8030A138[pad->mPort].mStickX,
                                                ((s8*)&lbl_8030A138[pad->mPort])[3])
                                 : -1;
    if (mMoving || mConditions.mCount <= 0 || V74()) {
        m434 = mFacing;
    } else if (!mTurning && !mWarping) {
        s8 dir = fn_80022944(&m420, &mPad);
        if (mWalkMode == 0) {
            PlayerPad* p = &mPad;
            u8 run = fn_80022DE0(p) ? (lbl_8030A138[p->mPort].mPressed >> 9) & 1 : 0;
            if (run && (mFlags22 & 0x10) && !V78()) {
                run = 0;
            }
            if (run) {
                CreatureRef2 it;
                it.mCreature = this;
                for (; it.mCreature; it.Refresh()) {
                    CCreature* c = it.mCreature;
                    if (c->mActive49 || (c->mFlags22 & 0x20) || c->mType == 0x4012) {
                        run = 0;
                        break;
                    }
                }
            }
            if (run) {
                mWalkMode = 3;
            }
        }
        if (((CreatureStatus*)V4C())->mConfused == 1) {
            if (dir != -1) {
                if (--mConfusedTimer <= 0) {
                    mConfusedTimer = 30;
                    dir = fn_8001A830(lbl_801ACAA4, 0, 15);
                } else {
                    dir = last;
                }
                mWalkFlag = dir;
            } else {
                mConfusedTimer = 0;
            }
        }
        if (dir == -1) {
            SetControlLater(0, mWalkMode);
            CancelInput();
        } else {
            f32 facing = GetDirAngle(dir);
            m434 = facing;
            if (!(mFlags23 & 0x10)) {
                mFacing = facing;
            }
            u8 bound = 0;
            if (V74() || V78()) {
                bound = 1;
            }
            if (!bound && !IsAngleNear(facing, mFacing2E8, 1.2217306f)) {
                mTurning = 1;
                SetControl(0, 0, 0, 0);
            } else {
                SetModelFlag(1);
                Vec2 to = mPos;
                f32 speed = WalkSpeed(mWalkMode);
                u8 level = VCC();
                if (mBlocked <= 3 || mBlockedFacing == mFacing) {
                    f32 turn;
                    f32 distance;
                    if (V54(&gCamera, speed, &facing, &turn, &distance, 1, level)) {
                        mWalkFlag = (int)(0.19634955f + 16.0f * turn / 6.2831855f) % 16;
                        fn_800088D0(&to, &turn, distance);
                        mBlocked = 0;
                        walked = 1;
                    } else if (V54(&gCamera, speed, &facing, &turn, &distance, 1, 3)) {
                        mBlocked = 0;
                        to = mPos;
                        fn_800088D0(&to, &facing, speed);
                        Vec2 at = to;
                        CCreature* other = fn_3_BDB8(&gCamera, this, &at, level);
                        if (other && !other->mMoving) {
                            hit = 1;
                            if (mTarget42E == other->mBeamNode) {
                                if (mPushTimer < 0xFF) {
                                    mPushTimer++;
                                }
                                if (mBumpTimer < 0xFF) {
                                    mBumpTimer++;
                                }
                                if (!(other->mFlags22 & 2) &&
                                    (mPushTimer >= 90 ||
                                     (mPushTimer >= 45 && ((other->mType & 0x10) || fn_3_875F4(this, other))))) {
                                    to = mPos;
                                    fn_800088D0(&to, &turn, distance);
                                    walked = 1;
                                } else if (mBumpTimer >= (u32)BumpDelay(other)) {
                                    if (mBumps < 99) {
                                        mBumps++;
                                    }
                                    mBumpTimer = 0;
                                    if (mType == 0x4011) {
                                        u16 otherId = other->mId;
                                        f32 angle = facing;
                                        u16 id = mId;
                                        if (NetMsgBegin(0x13C)) {
                                            NetMsgWriteU16(id);
                                            NetMsgWriteFloatPtr(&angle);
                                            NetMsgWriteU16(otherId);
                                            NetMsgEnd();
                                        }
                                    } else {
                                        other->mFloatText.ShowColored(lbl_3_rodata_26B08, gFloatTextColor);
                                    }
                                }
                            } else {
                                mTarget42E = other->mBeamNode;
                                mPushTimer = 0;
                                mBumpTimer = 0;
                                mBumps = 0;
                            }
                        } else {
                            mBlocked++;
                            mBlockedFacing = mFacing;
                        }
                    } else {
                        mBlocked++;
                        mBlockedFacing = mFacing;
                    }
                }
                f32 near = AreaDistance(&mPos);
                if (walked && near >= 14.0f && AreaDistance(&to) > near) {
                    walked = 0;
                }
                if (walked) {
                    WalkTo(&to, mWalkMode);
                } else {
                    fn_3_21004(this);
                    SetControlLater(0, mWalkMode);
                }
            }
        }
    }
    if (!hit) {
        mTarget42E = 0xFFFF;
    }
    return walked;
}

void CControllablePlayer::WalkTo(const Vec2* to, int mode) {
    fn_3_1DE74(this, to);
    SetModelFlag(1);
    SetControlLater(1, mode);
}

// The distance from the other local player (0 if none).
f32 CControllablePlayer::AreaDistance(const Vec2* pos) {
    CCreature* other = mType == 0x4011 ? gSubPlayer : gLocalPlayer;
    if (other) {
        return fn_8000874C(pos, &other->mPos);
    }
    return 0.0f;
}

// How long it pushes against another creature before it complains.
s16 CControllablePlayer::BumpDelay(CCreature* other) {
    if (mBumps >= 1) {
        return 60;
    }
    CCreature* remote = other->mType == 0x4013 ? other : 0;
    if (other->mType == 0x4012) {
        return 6;
    }
    if (fn_3_22EC0(this, 1) == other && !other->V78()) {
        return 6;
    }
    if (remote && *((s8*)remote + 0x413)) {
        return 6;
    }
    return 15;
}

u8 CControllablePlayer::CanAct() {
    u8 can = 0;
    if (mHp > 0 && !V74() && mWarpCount == 0 && GetInputMode() != 3 && GetInputMode() != 7) {
        can = 1;
    }
    return can;
}

void CControllablePlayer::VE0(CCreature* monster) {
}

void CControllablePlayer::VE4(CCreature* monster) {
    if (!V6C()) {
        IsBusy();
    }
}

// Starts binding the nearest monster that can be reached.
void CControllablePlayer::SeekBinder() {
    if (m442) {
        m442--;
        return;
    }
    if ((u8)VA0() == 8) {
        return;
    }
    KindRange range = KindRange(&gCamera, 35, 30, 0x4020);
    CCreature* best = 0;
    f32 bestDistance = *(f32*)__float_max;
    while (range.mCur < range.mEnd) {
        CCreature* monster = *range.mCur;
        if (!fn_3_8550C(this, monster) && monster->mHp > 0 && monster->mWarpCount == 0 &&
            !BindsMonster(this, (CMonster*)monster) && !PreBindsMonster(this, (CMonster*)monster) &&
            CanReach(monster)) {
            f32 distance = ReachDistance(this, monster);
            if (monster->V6C()) {
                distance -= 0.5f;
            }
            if ((V6C() || IsBusy()) && (monster->V6C() || ((CMonster*)monster)->HasPreBinder())) {
            } else if (distance < bestDistance) {
                best = monster;
                bestDistance = distance;
            }
        }
        range.Next();
    }
    if (!best) {
        return;
    }
    if (V74()) {
        while (true) {
        }
    }
    if (V78()) {
        SetControl(m386 != 0, 0, 0, 0);
    }
    Vec2 pos = mPos;
    u16 monsterId = best->mId;
    u16 id = mId;
    if (NetMsgBegin(0x143)) {
        NetMsgWriteU16(id);
        NetMsgWriteU16(monsterId);
        NetMsgWriteVec2(&pos);
        NetMsgEnd();
    }
    m442 = 30;
}

// Whether a monster is close enough to bind.
static inline bool CanBind(CCreature* c) {
    bool can = false;
    if (!IsActionBlocked(c->V4C()) && c->mHp != 0) {
        can = true;
    }
    bool free = false;
    if (can && !c->V6C()) {
        free = true;
    }
    bool loose = false;
    if (free) {
        bool held = false;
        if (c->V74() || c->V78()) {
            held = true;
        }
        if (!held) {
            loose = true;
        }
    }
    bool big = false;
    if (loose) {
        bool giant = false;
        if (c->unk2 == 0x10E || c->unk2 == 0x10F) {
            giant = true;
        }
        if (!giant) {
            big = true;
        }
    }
    return big;
}

u8 CControllablePlayer::CanReach(CCreature* monster) {
    if (V74()) {
        while (true) {
        }
    }
    if (CanBind(monster)) {
        for (CCreature* c = this; c; c = fn_3_22EC0(c, 1)) {
            if (ReachDistance(c, monster) <= 3.0f) {
                return 1;
            }
        }
        return 0;
    }
    f32 distance = ReachDistance(this, monster);
    if (CanBind(this)) {
        if (distance <= 3.0f) {
            return 1;
        }
    } else if (distance <= 2.0f) {
        return 1;
    }
    return 0;
}

// A monster binds the player.
void CControllablePlayer::VF0(CCreature* monster) {
    CPlayer::VF0(monster);
    if ((u8)VA0() != 1) {
        return;
    }
    CancelInput();
    if (GetInputMode() == 7) {
        while (true) {
        }
    }
    switch (GetInputMode()) {
    case 8:
    case 11:
        break;
    default:
        if (m444) {
            ChangeState(this, new (this) StateCCPWaitMessage);
        } else {
            ReturnToNormal();
        }
        break;
    }
    if (mType == 0x4011) {
        u8 zoom = 1;
        RemoteBindCCrIteratorPl it = RemoteBinders(this);
        for (; !it.Done(); it.Next()) {
            if (CreatureDistance(this, it.GetObject()) >= 8.0f) {
                zoom = 0;
            }
        }
        bool giant = false;
        if (monster->unk2 == 0x10E || monster->unk2 == 0x10F) {
            giant = true;
        }
        if (giant) {
            zoom = 0;
        }
        if (zoom && CanControlCamera(this)) {
            fn_3_182DC(&gCamera.mFollow, monster->mRadius + mRadius);
        }
    }
    fn_3_83E94();
}

// The last near binder let go.
void CControllablePlayer::VF8() {
    if (GetInputMode() != 3 && GetInputMode() != 4 && GetInputMode() != 11) {
        ReturnToNormal();
    }
    if (mType == 0x4011 && CanControlCamera(this)) {
        CMyPlayer* me = (CMyPlayer*)gLocalPlayer;
        bool menu = false;
        if (me->unk72D && me->unk730 >= 4) {
            menu = true;
        }
        if (!menu) {
            gCamera.mFollow.ResetDistance();
        }
    }
    fn_3_83E94();
}

// Asks to break free of a binder.
void BreakBind(CControllablePlayer* player, void* escape) {
    u16 escapeId = ((CCreature*)escape)->mId;
    u16 id = player->mId;
    if (NetMsgBegin(0x145)) {
        NetMsgWriteU16(id);
        NetMsgWriteU16(escapeId);
        NetMsgEnd();
    }
    ChangeState(player, new (player) StateCCPWaitMessage);
}

// Runs from the binders to to.
void CControllablePlayer::VB0(const Vec2* to) {
    ChangeState(this, new (this) StateCCPBindEscape(this, to));
    mFloatText.ShowColored(gMsgMonsterEscaped, gFloatTextColor);
}

void CControllablePlayer::VA8() {
    CPlayer::VA8();
    if (!V74()) {
        SetControl(0, 0, 0, 0);
    }
    if (GetInputMode() != 7) {
        ChangeState(this, new (this) StateCCPHPZero);
    }
}

void CControllablePlayer::VAC() {
    CCreature::VAC();
    if (GetInputMode() != 7) {
        ReturnToNormal();
    }
}

void CControllablePlayer::ReturnToNormal() {
    if (mActive49) {
        if (GetInputMode() != 5) {
            ChangeState(this, new (this) StateCCPHPZero);
        }
    } else if (V6C()) {
        ChangeState(this, new (this) StateCCPBindMenu);
    } else {
        ChangeState(this, new (this) StateCCPNormal);
    }
}

// The current action state's ID (0 if none).
int CControllablePlayer::GetInputMode() {
    ActionStateCCP* state = (ActionStateCCP*)mStates.Get();
    if (state) {
        return state->GetId();
    }
    return 0;
}

TState<CControllablePlayer>* CControllablePlayer::ActionStateCCPHandler::Get() {
    return mState;
}

void ChangeState(CControllablePlayer* owner, ActionStateCCP* state) {
    if (state && owner->mStates.mState == state) {
        while (true) {
        }
    }
    if (owner->mStates.mState) {
        owner->mStates.mState->Exit(owner->mStates.mOwner);
    }
    owner->mStates.mState = state;
    if (owner->mStates.mState) {
        owner->mStates.mState->Enter(owner->mStates.mOwner);
    }
}

void CControllablePlayer::SetInputMode(u8 mode) {
    mPad.mPort = mode;
    *(int*)&mPad.unk1[3] = 0;
}

void CControllablePlayer::VDC() {
    fn_3_1D67C(this);
    if (CanAct()) {
        SeekBinder();
    }
    if (mStates.mState) {
        mStates.mState->Update(mStates.mOwner);
    }
    CPlayer::VDC();
    UpdateModel();
}

// Struggles against the binders (message 0x146).
void StruggleBind(CControllablePlayer* player) {
    u16 id = player->mId;
    if (NetMsgBegin(0x146)) {
        NetMsgWriteU16(id);
        NetMsgEnd();
    }
    ChangeState(player, new (player) StateCCPWaitMessage);
}

// The shortcut menu entries.
int CControllablePlayer::ActionMenuItemStatus::Run(void* user) {
    ((CControllablePlayer*)user)->V11C();
    return 0;
}

void CControllablePlayer::ActionMenuItemStatus::DrawButton(const MenuPoint& pos) {
}

bool CControllablePlayer::ActionMenuItemTechnique::IsUsable(void* user) {
    CControllablePlayer* player = (CControllablePlayer*)user;
    if (player->mReaction.mKind == 0x10) {
        return 1;
    }
    return !fn_3_10C7C(player->V4C());
}

int CControllablePlayer::ActionMenuItemTechnique::Run(void* user) {
    ((CControllablePlayer*)user)->V120();
    return 0;
}

void CControllablePlayer::ActionMenuItemTechnique::DrawButton(const MenuPoint& pos) {
}

int CControllablePlayer::BindMenuItemAttack::Run(void* user) {
    CControllablePlayer* player = (CControllablePlayer*)user;
    MenuCallback callback = {fn_3_1CEE4, 0};
    void* menu = fn_80013694(0x2C);
    if (menu) {
        int a = 4;
        fn_3_6B458(menu, player, player->mMenu, &callback, &a, player);
    }
    return 0;
}

bool CControllablePlayer::BindMenuItemAttack::IsUsable(void* user) {
    CControllablePlayer* player = (CControllablePlayer*)user;
    u8 usable = 0;
    CreatureStatus* status = (CreatureStatus*)&player->mReaction;
    if (!fn_3_10C7C((int)status) && ((u8*)status)[2] != 3) {
        usable = 1;
    }
    return usable;
}

int CControllablePlayer::BindMenuItemDefense::Run(void* user) {
    StruggleBind((CControllablePlayer*)user);
    return 1;
}

bool CControllablePlayer::BindMenuItemDefense::IsUsable(void* user) {
    CControllablePlayer* player = (CControllablePlayer*)user;
    CreatureStatus* status = (CreatureStatus*)&player->mReaction;
    if (fn_3_10C7C((int)status) || ((u8*)status)[2] == 3) {
        return 0;
    }
    u8 usable = 0;
    if (!player->V74() && !player->V78()) {
        usable = 1;
    }
    return usable;
}

int CControllablePlayer::BindMenuItemEscape::Run(void* user) {
    CControllablePlayer* player = (CControllablePlayer*)user;
    if (((u8*)&player->mReaction)[2] == 3) {
        u16 id = player->mId;
        if (NetMsgBegin(0x147)) {
            NetMsgWriteU16(id);
            NetMsgWriteU8(1);
            NetMsgEnd();
        }
        ChangeState(player, new (player) StateCCPWaitMessage);
        return 1;
    }
    MenuCallback callback = {fn_3_1CF0C, 0};
    void* menu = fn_80013694(0x34);
    if (menu) {
        fn_3_6B01C(menu, player, player->mMenu, &callback, player);
    }
    return 0;
}

bool CControllablePlayer::BindMenuItemEscape::IsUsable(void* user) {
    CControllablePlayer* player = (CControllablePlayer*)user;
    if (((u8*)&player->mReaction)[2] == 3) {
        mLabel = lbl_3_rodata_26E40;
        return 1;
    }
    mLabel = lbl_3_rodata_26E3C;
    u8 usable = 0;
    u8 held = 0;
    if (player->V74() || player->V78()) {
        held = 1;
    }
    if (!held && !fn_3_10C7C(player->V4C())) {
        usable = 1;
    }
    return usable;
}

CControllablePlayer::BmiRingAttack::BmiRingAttack() {
}

const char* CControllablePlayer::BmiRingAttack::GetLabel(void* user) {
    return lbl_3_rodata_26E34;
}

int CControllablePlayer::BmiRingAttack::IsEnabled(void* user) {
    CControllablePlayer* player = (CControllablePlayer*)user;
    u8 usable = 0;
    CreatureStatus* status = (CreatureStatus*)&player->mReaction;
    if (!fn_3_10C7C((int)status) && ((u8*)status)[2] != 3) {
        usable = 1;
    }
    return usable;
}

int CControllablePlayer::BmiRingAttack::Run(void* user, Menu* menu) {
    CControllablePlayer* player = (CControllablePlayer*)user;
    MenuCallback callback = {fn_3_1CEE4, 0};
    void* m = fn_80013694(0x2C);
    if (m) {
        int a = 4;
        fn_3_6B458(m, player, ((void**)menu)[1], &callback, &a, player);
    }
    return 0;
}

// The power the attack costs, if the player has it.
const char* CControllablePlayer::BmiRingAttack::GetHelp(void* user) {
    static char sHelp[0x80];
    static char sCost[0x20];
    CCreature* player = (CCreature*)user;
    int strength = player->m20;
    u8 level = player->mLevel;
    s16 cost;
    if (strength == 0) {
        cost = 0;
    } else {
        int base;
        if (level >= 1 && level < 4) {
            base = 14;
        } else {
            base = 13.5 * (level - 1) - 23.5;
        }
        f32 p = pow((f32)((strength - 1) / 33.0), 0.26f);
        int c = base * (1.0 + strength / 12.0f) / (3.0 + 37.0 * (1.0 - p));
        cost = 1;
        if (c >= 1) {
            cost = c;
        }
    }
    if (cost > 0 && player->mPower >= cost) {
        fn_8001B56C(cost, sCost);
        sprintf(sHelp, "\x82\xC4\x82\xC2\x82\xC8\x82\xAC\x82\xCC\x82\xBF\x82\xA9\x82\xE7\x82\xC5 "
                       "\x82\xC2\x82\xE6\x82\xA2\x82\xB1\x82\xA4\x82\xB0\x82\xAB\x81\x46 %s\x83\x70\x83\x45",
                sCost);
        return sHelp;
    }
    return 0;
}

CControllablePlayer::BmiRingDefense::BmiRingDefense() {
}

const char* CControllablePlayer::BmiRingDefense::GetLabel(void* user) {
    return lbl_3_rodata_26E38;
}

int CControllablePlayer::BmiRingDefense::IsEnabled(void* user) {
    CControllablePlayer* player = (CControllablePlayer*)user;
    CreatureStatus* status = (CreatureStatus*)&player->mReaction;
    if (fn_3_10C7C((int)status) || ((u8*)status)[2] == 3) {
        return 0;
    }
    u8 usable = 0;
    if (!player->V74() && !player->V78()) {
        usable = 1;
    }
    return usable;
}

int CControllablePlayer::BmiRingDefense::Run(void* user, Menu* menu) {
    StruggleBind((CControllablePlayer*)user);
    return 1;
}

CControllablePlayer::BmiRingEscape::BmiRingEscape() {
}

const char* CControllablePlayer::BmiRingEscape::GetLabel(void* user) {
    if (((u8*)&((CControllablePlayer*)user)->mReaction)[2] == 3) {
        return lbl_3_rodata_26E40;
    }
    return lbl_3_rodata_26E3C;
}

int CControllablePlayer::BmiRingEscape::IsEnabled(void* user) {
    CControllablePlayer* player = (CControllablePlayer*)user;
    if (((u8*)&player->mReaction)[2] == 3) {
        return 1;
    }
    u8 usable = 0;
    u8 held = 0;
    if (player->V74() || player->V78()) {
        held = 1;
    }
    if (!held && !fn_3_10C7C(player->V4C())) {
        usable = 1;
    }
    return usable;
}

int CControllablePlayer::BmiRingEscape::Run(void* user, Menu* menu) {
    CControllablePlayer* player = (CControllablePlayer*)user;
    if (((u8*)&player->mReaction)[2] == 3) {
        u16 id = player->mId;
        if (NetMsgBegin(0x147)) {
            NetMsgWriteU16(id);
            NetMsgWriteU8(1);
            NetMsgEnd();
        }
        ChangeState(player, new (player) StateCCPWaitMessage);
        return 1;
    }
    MenuCallback callback = {fn_3_1CF0C, 0};
    void* m = fn_80013694(0x34);
    if (m) {
        fn_3_6B01C(m, player, ((void**)menu)[1], &callback, player);
    }
    return 0;
}
