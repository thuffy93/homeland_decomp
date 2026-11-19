// A monster on the client (alone and client): its action states (moving,
// about to bind, binding, escaping), the players binding it, and the host
// messages about it. Names are placeholders.
// NONMATCHING (client; alone not wired up yet): 36/39 functions match.
// - VB0: the message address loads early.
// - OnMonsterAttack: &target->mPos is formed later.
// - ToCreature: an extra blr after the hang loop.
#include "game/StateCMonster.h"
#include "game/StateCC.h"
#include "game/StateCCP.h"
#include "game/Effect.h"
#include "game/Camera.h"
#include "game/main/mpsStream.h"
#include "game/ManualMsgRecver.h"

extern "C" {
u8 fn_3_34140(CCreature* obj, CMonster* monster); // obj binds the monster (CPlayer.cpp)
u8 fn_3_33F3C(CCreature* obj, CMonster* monster); // obj is about to bind it
void fn_3_33FD8(CCreature* obj, CMonster* monster);
void fn_3_34B20(CCreature* obj, CMonster* monster);
u8 fn_3_35270(CCreature* obj, CMonster* monster);
void fn_800087E0(f32* angle, const Vec2* from, const Vec2* to);
extern const char* lbl_3_rodata_268C0; // shown when it escapes
}
extern const char* gCitizenNames[0x26C];
CCreature* FindCreature(u16 id);
CControllablePlayer* ControllerOf(CCreature* creature);
f32 CreatureDistance(CCreature* a, CCreature* b);

// An NPC's appearance (AppearanceCNpc.cpp); opaque here, since the
// Appearance declaration in CCreature.h carries the player's layout.
class AppearanceCNpc {
public:
    AppearanceCNpc(CCreature* owner);
    static void* operator new(unsigned long size);

    u8 unk0[0xBCA0];
};

// A walk over a range of the object table (unk_00BF88).
struct ObjectRange {
    ObjectRange(void* table, int from, int count);
    void Next();

    /* 0x0 */ CCreature** mBegin;
    /* 0x4 */ CCreature** mEnd;
    /* 0x8 */ CCreature** mCur;
};

// The action targets in a buffer of a given size (unk_087CEC.cpp).
class ActionTargetReader {
public:
    ActionTargetReader(void* buf, u32 size);
    u8 Next(ActionTarget* target);

    /* 0x00 */ MemReader mReader;
    /* 0x10 */ u32 mSize;
};

// The monster states (StateCMonster*.cpp).
class StateCMonsterMove : public ActionStateCMonster {
public:
    virtual void Update(CMonster* owner);
    virtual int GetId();
};

class StateCMonsterPreBind : public ActionStateCMonster {
public:
    virtual void Update(CMonster* owner);
    virtual int GetId();
};

class StateCMonsterBind : public ActionStateCMonster {
public:
    virtual void Update(CMonster* owner);
    virtual void Enter(CMonster* owner);
    virtual void Exit(CMonster* owner);
    virtual int GetId();
};

class StateCMonsterBindEscape : public ActionStateCMonster {
public:
    StateCMonsterBindEscape(CMonster* owner, const Vec2* to);
    virtual void Update(CMonster* owner);
    virtual int GetId();
};

// A creature vanishes (MotionStateCCVanish.cpp).
class MotionStateCCVanish : public MotionStateCCreature {
public:
    MotionStateCCVanish();
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();

    /* 0x4 */ s16 mFrame;
};

static const ActionParam sHitParam = {6, 0};

void* ActionStateCMonster::operator new(unsigned long size, CMonster* owner) {
    if (size > 4) {
        while (true) {
        }
    }
    if (owner->mStates.mState != (TState<CMonster>*)owner->mStates.mBuffers[0]) {
        return owner->mStates.mBuffers[0];
    }
    return owner->mStates.mBuffers[1];
}

CMonster::CMonster(int id, int a, int b, int c, int d, int e, f32 f) : CCreature(id, 0x4020, a, b, c, d, e, 0) {
    m30 = f;
    mModel = (Appearance*)new AppearanceCNpc(this);
    InitModel(unk2, 0);
    mStates.mOwner = this;
    mStates.mState = 0;
    mStates.Change(new (this) StateCMonsterMove);
    mLabel.SetText(GetName());
    m3CC = 0;
}

static inline const char* CitizenName(int index) {
    if (index == 0) {
        while (true) {
        }
    }
    if (index >= 0x26C) {
        while (true) {
        }
    }
    return gCitizenNames[index];
}

const char* CMonster::GetName() {
    if (((CreatureStatus*)V4C())->mState == 0x11 && m24 != 0) {
        return CitizenName(m24);
    }
    return CitizenName(unk2);
}

template <>
void TState<CMonster>::Enter(CMonster* owner) {}

template <>
void TState<CMonster>::Exit(CMonster* owner) {}

void CMonster::V90() {
    if (mStates.mState) {
        mStates.mState->Exit(mStates.mOwner);
    }
    mStates.mState = 0;
    CCreature::V90();
}

int ActionStateCMonster::GetId() {
    return 0;
}

ActionStateCMonster* CMonster::ActionStateCMonsterHandler::Get() {
    return (ActionStateCMonster*)mState;
}

void CCreature::OnLanded() {
    CMonster* self = (CMonster*)this;
    if (V6C()) {
        self->mStates.Change(new (self) StateCMonsterBind);
    } else {
        self->mStates.Change(new (self) StateCMonsterMove);
    }
}

u8 CMonster::VA0() {
    CCreature* obj;
    u8 count = 0;
    ObjectRange range = ObjectRange(&gCamera, 0, 0x23);
    while (range.mCur < range.mEnd) {
        obj = *range.mCur;
        range.Next();
        if (fn_3_34140(obj, this)) {
            count++;
        }
    }
    return count;
}

u8 CMonster::CountPreBinders() {
    CCreature* obj;
    u8 count = 0;
    ObjectRange range = ObjectRange(&gCamera, 0, 0x23);
    while (range.mCur < range.mEnd) {
        obj = *range.mCur;
        range.Next();
        if (fn_3_33F3C(obj, this)) {
            count++;
        }
    }
    return count;
}

void CMonster::StartPreBind(void* by, const Vec2* to, const f32* angle, u8 slow) {
    if (!by) {
        while (true) {
        }
    }
    if (VA0() + CountPreBinders() == 1) {
        mMoveTo = *to;
        mMover.Start(this, &mMoveTo, angle, 1, 0, slow ? 0 : 1, 2.0f);
        mStates.Change(new (this) StateCMonsterPreBind);
    }
}

void CMonster::EndPreBind() {
    if (mStates.Get()->GetId() == 2 && !HasPreBinder()) {
        mStates.Change(new (this) StateCMonsterMove);
    }
}

u8 CMonster::HasPreBinder() {
    ObjectRange range = ObjectRange(&gCamera, 0, 0x23);
    while (range.mCur < range.mEnd) {
        CCreature* obj = *range.mCur;
        range.Next();
        if (fn_3_33F3C(obj, this)) {
            return 1;
        }
    }
    return 0;
}

void CMonster::UpdateBinders() {
    ObjectRange range = ObjectRange(&gCamera, 0, 0x23);
    while (range.mCur < range.mEnd) {
        CCreature* obj = *range.mCur;
        range.Next();
        if (fn_3_34140(obj, this)) {
            fn_3_34B20(obj, this);
        } else if (fn_3_33F3C(obj, this)) {
            fn_3_33FD8(obj, this);
        }
    }
}

void CMonster::StartBind() {
    mStates.Change(new (this) StateCMonsterBind);
}

void CMonster::EndBind() {
    if (!V6C()) {
        mStates.Change(new (this) StateCMonsterMove);
    }
}

u8 CMonster::V6C() {
    for (ObjectRange range = ObjectRange(&gCamera, 0, 0x23); range.mCur < range.mEnd; range.Next()) {
        if (fn_3_34140(*range.mCur, this)) {
            return 1;
        }
    }
    return 0;
}

u8 CMonster::IsBoundBy(CCreature* other) {
    if (other->mType & 0x10) {
        return fn_3_34140(other, this);
    }
    return 0;
}

int CMonster::VD0() {
    return 0;
}

void CMonster::VDC() {
    CCreature::VDC();
    if (mStates.mState) {
        mStates.mState->Update(mStates.mOwner);
    }
    UpdateModel();
}

template <>
void TState<CMonster>::Update(CMonster* owner) {}

BinderList CMonster::VA4(int flags) {
    BinderList list;
    for (ObjectRange range = ObjectRange(&gCamera, 0, 0x23); range.mCur < range.mEnd; range.Next()) {
        if ((flags & 1) && fn_3_34140(*range.mCur, this)) {
            list.Add(*range.mCur);
        }
        if ((flags & 2) && fn_3_35270(*range.mCur, this)) {
            list.Add(*range.mCur);
        }
    }
    return list;
}

void CMonster::VA8() {
    CCreature::VA8();
}

void CMonster::VB0(const Vec2* to) {
    mStates.Change(new (this) StateCMonsterBindEscape(this, to));
    mFloatText.ShowColored(lbl_3_rodata_268C0, gFloatTextColor);
}

u8 CMonster::V70() {
    for (ObjectRange range = ObjectRange(&gCamera, 0, 0x23); range.mCur < range.mEnd; range.Next()) {
        if (fn_3_35270(*range.mCur, this)) {
            return 1;
        }
    }
    return 0;
}

void CMonster::VBC() {
    if (mModel) {
        delete mModel;
        mModel = 0;
    }
    mModel = (Appearance*)new AppearanceCNpc(this);
    if (!mModel) {
        while (true) {
        }
    }
}

// The host's messages about a monster (CSocketPS.cpp's table).
struct MonsterMsg {
    /* 0x0 */ u16 unk0;
    /* 0x2 */ u16 mId;
};

static inline bool PosDiffers(const Vec2& a, const Vec2* pb) {
    const Vec2& b = *pb;
    bool differs = false;
    if (a.x != b.x || a.y != b.y) {
        differs = true;
    }
    return differs;
}

// Turns the monster toward the target, unless its facing is locked.
static inline void FaceTo(CCreature* creature, const Vec2* to) {
    bool differs = false;
    if (creature->mPos.x != to->x || creature->mPos.y != to->y) {
        differs = true;
    }
    if (differs) {
        f32 angle;
        fn_800087E0(&angle, &creature->mPos, to);
        if (!(creature->mFlags23 & 0x10)) {
            creature->mFacing = angle;
        }
    }
}

static inline void FaceToward(CCreature* creature, CCreature* target) {
    if (target) {
        FaceTo(creature, &target->mPos);
    }
}

void OnMonsterAttack(CMonster* monster, const MonsterMsg* msg) {
    CCreature* target = FindCreature(msg->mId);
    if (!target) {
        return;
    }
    FaceToward(monster, target);
    MotionStateCCMES* motion = new (monster) MotionStateCCMES(0);
    if (motion && monster->mMotions.mCurrent == motion) {
        while (true) {
        }
    }
    monster->mMotions.Change(motion);
}

void OnMonsterBinders(CMonster* monster, const MonsterMsg* msg) {
    monster->UpdateBinders();
}

void OnMonsterBindStart(CMonster* monster, const MonsterMsg* msg) {
    ControllerOf(FindCreature(msg->mId))->VE8(monster);
}

void OnMonsterBindEnd(CMonster* monster, const MonsterMsg* msg) {
    ControllerOf(FindCreature(msg->mId))->VEC(monster);
}

void OnMonsterHit(CMonster* monster, mpsStream* stream) {
    u16 id;
    u32 size;
    stream->ReadU16(&id);
    stream->ReadU32(&size);
    ActionTarget target;
    ActionTargetReader reader(stream->mCur, size);
    while (reader.Next(&target)) {
        CCreature* creature = FindCreature(target.mId);
        if (!creature) {
            while (true) {
            }
        }
        int frames = CreatureDistance(monster, creature);
        target.Apply(monster, (s16)frames < 60 ? frames : 60, &sHitParam);
    }
    if (!(monster->mFlags23 & 2)) {
        EffectSpec spec = {0x5F5, 0, 0, 1.0f, 4, 1, 1, 3, 0x101, 0};
        EffectCCr* effect = new (4) EffectCCr(&spec, monster);
        if (effect && !effect->mAlive) {
            delete effect;
        }
    }
}

void OnMonsterVanish(CMonster* monster, const MonsterMsg* msg) {
    monster->mActive49 = 0;
    monster->m4B = 1;
    monster->ChangeMotion(new (monster) MotionStateCCVanish);
}

CCreature* ToCreature(void* obj) {
    if (((CCreature*)obj)->mType & 0x20) {
        return (CCreature*)obj;
    }
    while (true) {
    }
}

void CMonsterUnused() {}
