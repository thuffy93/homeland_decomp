// A creature on the host (alone and server). Placeholder names.
// NONMATCHING: a draft; most functions are not written yet. The layout is in
// game/SCreature.h.
#include "game/StateS.h"
#include "game/StateCC.h"

extern "C" {
void* fn_8001983C(void* array, u16 id);                  // a net object by ID (main.dol)
void fn_8001B72C(s8* dst, const char* src, u32 size);    // bounded string copy (main.dol)
}

extern CellArray gNetObjects; // the net objects (creatures and items)

class StateSCreatureAttack : public StateSCreatureDoAction {
public:
    StateSCreatureAttack(SCreature* owner, u16 target);
    virtual int GetId();
    virtual bool IsBlocked(SCreature* owner);
    virtual void Act(SCreature* owner);
};

class StateSCreatureEvent : public ActionStateSCreature {
public:
    void Cancel();
};
StateSCreatureEvent* CreatureEvent(SCreature* creature); // the current event state (alone 0xB1D30)
void CreatureEventBegin(SCreature* creature, int a);      // alone 0xAD0E8 (placeholder)
void CreatureStopMove(SCreature* creature);               // alone 0xAF63C (placeholder)
extern "C" void* memcpy(void* dst, const void* src, u32 n);

#ifdef MODULE_SERVER
#define CREATURE_POOL_FIRST 0x23
#else
#define CREATURE_POOL_FIRST 0x12
#endif

void* SCreature::operator new(u32 size) {
    return gNetObjects.AllocFrom(size, CREATURE_POOL_FIRST);
}

void SCreature::operator delete(void* p) {
    CellArray* pool = &gNetObjects;
    pool->Free(pool->IndexOf(p));
}

void SCreature::EndHpZero() {
    if (mType == 0x8011 || mType == 0x8014) {
        HANG();
    }
    mFlags48 |= 8;
}

void SCreature::SetPowerTo(int power) {
    Base()->SetPower(power);
}

void SCreature::GainPower(s16 amount) {
    if (amount < 0) {
        HANG();
    }
    if (amount > 999) {
        HANG();
    }
    SetPowerTo((s16)(mPower + amount));
}

void SCreature::LosePower(s16 amount) {
    if (amount < 0) {
        HANG();
    }
    if (amount > 999) {
        HANG();
    }
    SetPowerTo((s16)(mPower - amount));
}

SCreature* SCreature::GetLinked(int a) const {
    if (!mZone) {
        HANG();
    }
    return mZone->Find(((SCreature*)this)->LinkId(a));
}

SCreature* SCreature::LinkedAt(int a) {
    return (SCreature*)fn_8001983C(&gNetObjects, LinkId(a));
}

SCreature* SCreature::LinkRoot() {
    SCreature* c = this;
    SCreature* next;
    while ((next = c->LinkedAt(0)) != 0) {
        c = next;
    }
    return c;
}

u8 SCreature::HasQueuedAction() const {
    SZone* zone = mZone;
    if (zone == 0) {
        return 0;
    }
    return zone->Actions()->Has(mId);
}

void SCreature::EndTarget(u16 target) {
    if (!mZone) {
        HANG();
    }
    IdPair pair = {mId, target};
    mZone->Actions()->Remove(&pair);
}

void SCreature::Attack(u16 target) {
    SetAction(new (this) StateSCreatureAttack(this, target));
}

void SCreature::Guard() {
    SetAction(new (this) StateSCreatureGuardStart(this));
}

void SCreature::UseTechniqueById(int id, int a, int b) {
    if (id < 1 || id >= 0xFB) {
        HANG();
    }
    UseTechniqueAs(id, gTechniqueInfo[id].mClass, a, b);
}

void SCreature::ClearActive() {
    mActive49 = 0;
    unk4B[0] = 1;
}

void SCreature::ReviveFull() {
    OnRevive(3);
}

void SCreature::LeaveZone() {
    OnEscaped();
    EndHpZero();
}

void SCreature::ClearZoneJump() {
    mZoneJump.mId = 0xFFFF;
}

void SCreature::SetNoWarp(s16 time, void (*done)(SCreature*)) {
    if (mNoWarp > 0) {
        CreatureEventBegin(this, 1);
    }
    mNoWarp = time;
    mNoWarpDone = done;
}

void SCreature::ResetTrail() {
    for (int i = 0; i < 3; i++) {
        mTrail[i] = mPos;
    }
}

void SCreature::LockFacing(f32* angle) {
    mFlags23 &= ~0x10;
    if (!(mFlags23 & 0x10)) {
        mFacing = *angle;
    }
    mFlags23 |= 0x10;
}

void SCreature::StartMove(MoveAlgorithm* move) {
    SetMove(move);
    CreatureStopMove(this);
}

void CreatureStopMove(SCreature* creature) {
    memcpy(creature->mMoveSaved, creature->mMove, 0x60);
}

void SCreature::EnterZone(SZone* zone, const Vec2& pos) {
    mZone = zone;
    mPos = pos;
    ResetTrail();
}

void SCreature::ClearZone() {
    mZone = 0;
}

void SCreature::ClearSlot(int i) {
    m3FC[i] = 0;
}

void SCreature::ClearM474() {
    m474 = 0xFFFF;
}

void SCreature::ClearM478() {
    m478 = 0;
}

void SCreature::CancelEvent() {
    if ((mActionStates.mCurrent ? mActionStates.mCurrent->GetId() : 0) == 2) {
        CreatureEvent(this)->Cancel();
    }
}

void SCreature::SetPending1(const char* text) {
    fn_8001B72C(mPending1, text, 0x21);
}

s8* SCreature::Pending1() {
    return mPending1;
}

void SCreature::ClearB101C() {
    mPending1[0] = 0;
}

void SCreature::SetPending2(const char* text) {
    fn_8001B72C(mPending2, text, 0x21);
}

s8* SCreature::Pending2() {
    return mPending2;
}

void SCreature::ClearB1058() {
    mPending2[0] = 0;
}

ZoneJump* SCreature::GetZoneJump() {
    return &mZoneJump;
}

void* MoveAlgorithm::operator new(u32 size, SCreature* owner) {
    if (size > 0x60) {
        HANG();
    }
    if ((u8*)owner->mMove != owner->mMoveBufA) {
        return owner->mMoveBufA;
    }
    return owner->mMoveBufB;
}
