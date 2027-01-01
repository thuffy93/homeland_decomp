// A host creature's conditions (SCreature+0x16C): Condition plus the frames
// each slot's condition still lasts, and the messages that show them.
// Placeholder names.
#include "game/SCreature.h"
#include "game/HostMsg.h"
#include "game/main/mpsStream.h"

extern "C" double floor(double);
extern "C" double ceil(double);

SCreature* ResolveFirst(SCreature* c); // alone 0x206C0 (Creature_2.cpp; placeholder)
void GiftPrepare(SCreature* owner);    // alone 0xF526C (placeholder)
s16 VariantB(int id, int kind);        // Variants114DA4.cpp
extern "C" void StreamReadRaw(mpsStream* s, void* out, u32 size); // reads bytes

static inline f32 FloorF(f32 x) {
    return floor(x);
}

static inline f32 CeilF(f32 x) {
    return ceil(x);
}

static inline f32 RoundF(f32 x) {
    return x >= 0.0f ? FloorF(0.5f + x) : CeilF(x - 0.5f);
}

// The frames a condition ticks by per call of TickCB53C (by condition).
static s16 sTickFrames[0x1C] = {
    0x96, 0x96, 0x5A, 0x12C, 0x69, 0x69, 0x69, 0, 0, 0x69, 0x69, 0, 0, 0x72,
    0x72, 0x72, 0, 0, 0, 0, 0, 0, 0, 0x69, 0xB4, 0, 0, 0,
};

SCondition::SCondition(SCreature* owner) {
    mOwner = owner;
    ResetTimes();
}

void SCondition::ResetTimes() {
    for (int i = 0; i < 0x11; i++) {
        mTimes[i] = 0;
    }
    mField = 0;
}

void SCondition::ClearAll() {
    GiftPrepare(mOwner);
    for (int i = 0; i < 0x11; i++) {
        if (mSlots[i] != CONDITION_NONE) {
            Clear(mSlots[i]);
        }
    }
}

void SCondition::Update() {
    s16 frames = mOwner->mZone->mFrames;
    if (!mOwner->HasCB4BC()) {
        for (int i = 0; i < 0x11; i++) {
            CountDown(i, frames);
        }
    } else if (mSlots[5] == 8) {
        CountDown(5, frames);
    }
}

u8 SCreature::HasCB4BC() {
    if (ResolveFirst(this)->CanGuard()) {
        return 1;
    }
    if ((mType & 0x20) && V70()) {
        return 1;
    }
    return 0;
}

void SCondition::TickCB53C() {
    if (mOwner->mHp > 0) {
        for (int i = 0; i < 0x11; i++) {
            CountDown(i, sTickFrames[mSlots[i]]);
        }
    }
}

void SCondition::Tick(s16* time) {
    if (mSlots[7] != CONDITION_NONE) {
        TickLasting(time);
    } else {
        *time = 0;
    }
}

void SCondition::CountDown(int slot, s16 frames) {
    if (mTimes[slot] > 0 && mTimes[slot] != 0x7FFF) {
        mTimes[slot] -= frames;
        if (mTimes[slot] <= 0) {
            u8 id = mSlots[slot];
            Clear(id);
            ShowEnd(id);
        }
    }
}

void SCondition::TickLasting(void* p) {
    int kind;
    s16 damage;
#ifdef MODULE_ALONE
    // (alone allocates the message values in this order)
    u16 id;
    u8 dead;
    s16 hp;
#endif
    s16* out = (s16*)p;
    if (mOwner->mHp <= 0) {
        return;
    }
    kind = mSlots[7];
    switch (kind) {
    case 0xB:
        damage = 3;
        break;
    case 0xC:
        damage = 0x14;
        break;
    }
    damage = RoundF(damage * mOwner->GetResistRate(0xB));
    u8 result = 0;
    if (damage > 0) {
        *out = VariantB(0xA9, mOwner->mModelId) + 10;
        mOwner->Damage(0, damage, *out, &result, 1);
    } else {
        *out = 0;
    }
    mOwner->mZone->Touch();
    SCreature* owner = mOwner;
#ifdef MODULE_ALONE
    dead = result;
    hp = owner->mHp;
    id = owner->mId;
#else
    u8 dead = result;
    s16 hp = owner->mHp;
    u16 id = owner->mId;
#endif
    if (BeginHostMsg(0x1CA)) {
        HostWriteU16(id);
        HostWriteU8(kind);
        HostWriteS16(hp);
        HostWriteS16(damage);
        HostWriteU8(dead);
        EndHostMsg();
    }
}

int SCondition::AddTemporary(int id, s16 time, int amount) {
    switch (id) {
    case 0:
        return Add00(time);
    case 1:
        return Add01(time);
    case 2:
        return Add02(time);
    case 3:
        return Add03(time);
    case 4:
        return Add04(time);
    case 5:
        return Add05(time);
    case 6:
        return Add06(time);
    case 7:
        return Add07(time);
    case 8:
        return Add08(time);
    case 9:
        return AddSeal(time);
    case 0xA:
        return Add0A(time);
    case 0xB:
        return Add0B(time);
    case 0xC:
        return Add0C(time);
    case 0xD:
        return AddParam(0xD, time, amount);
    case 0xE:
        return AddParam(0xE, time, amount);
    case 0xF:
        return AddParam(0xF, time, amount);
    case 0x10:
        return Add10(time);
    case 0x11:
        return Add11(time);
    case 0x12:
        return Add12(time);
    case 0x17:
        return Add17(time);
    case 0x18:
        return Add18(time);
    case 0x19:
        return Add19(time);
    default:
        Set(Find(id), id);
        return 0;
    }
}

void SCondition::Clear(int id) {
    int slot = Find(id);
    if (slot == 0x12) {
        HANG();
    }
    if (slot == 0x13) {
        HANG();
    }
    mTimes[slot] = 0;
    Remove(slot);
}

int SCondition::Add00(s16 time) {
    if (mSlots[0] != CONDITION_NONE) {
        return 2;
    }
    return Start(0, time);
}

int SCondition::Add01(s16 time) {
    if (mSlots[1] != CONDITION_NONE) {
        return 2;
    }
    return Start(1, time);
}

int SCondition::Add02(s16 time) {
    if (mSlots[2] != CONDITION_NONE) {
        return 2;
    }
    return Start(2, time);
}

int SCondition::Add03(s16 time) {
    if (mSlots[2] == 4) {
        return 2;
    }
    return Start(3, time);
}

int SCondition::Add04(s16 time) {
    if (mOwner->mResistFlags & 0x810) {
        return 1;
    }
    if (mSlots[2] == 4) {
        return 2;
    }
    return Start(4, time);
}

int SCondition::Add05(s16 time) {
    return Start(5, time);
}

int SCondition::Add17(s16 time) {
    if (mSlots[0xD] == 0x17) {
        return 2;
    }
    return Start(0x17, time);
}

int SCondition::Add06(s16 time) {
    if (mSlots[4] == 6) {
        return 2;
    }
    return Start(6, time);
}

int SCondition::Add07(s16 time) {
    return Start(7, time);
}

int SCondition::Add08(s16 time) {
    return Start(8, time);
}

int SCondition::AddSeal(s16 time) {
    if (mSlots[6] == 0xA) {
        return 2;
    }
    return Start(9, time);
}

int SCondition::Add0A(s16 time) {
    if (mSlots[6] == 0xA) {
        return 2;
    }
    return Start(0xA, time);
}

int SCondition::Add0B(s16 time) {
    if (mOwner->mResistFlags & 0x1020) {
        return 1;
    }
    if (mSlots[7] != CONDITION_NONE) {
        return 2;
    }
    return Start(0xB, time);
}

int SCondition::Add0C(s16 time) {
    if (mOwner->mResistFlags & 0x1020) {
        return 1;
    }
    if (mSlots[7] == 0xC) {
        return 2;
    }
    return Start(0xC, time);
}

int SCondition::Add10(s16 time) {
    if (mSlots[0xB] != CONDITION_NONE) {
        return 2;
    }
    return Start(0x10, time);
}

int SCondition::Add11(s16 time) {
    if (mSlots[0xB] != CONDITION_NONE) {
        return 2;
    }
    return Start(0x11, time);
}

int SCondition::Add12(s16 time) {
    if (mSlots[0xB] != CONDITION_NONE) {
        return 2;
    }
    return Start(0x12, time);
}

int SCondition::Add18(s16 time) {
    return Start(0x18, time);
}

int SCondition::Add19(s16 time) {
    return Start(0x19, time);
}

void SCondition::SetField(int id, s8 a, s8 b) {
    if (a > b) {
        HANG();
    }
    if (mSlots[Find(id)] != id) {
        mField = a;
    } else {
        mField += a;
        mField = mField < b ? mField : b;
    }
    Start(id, 0x7FFF);
}

u8 SCondition::TryPanic() {
    if (mSlots[0xC] != CONDITION_NONE) {
        mField--;
        if (mField == 0) {
            Remove(0xC);
            return 1;
        }
    }
    return 0;
}

int SCondition::Start(int id, s16 time) {
    int slot = Find(id);
    mTimes[slot] = time;
    Set(slot, id);
    return 0;
}

static s8 AddClamped(s8* value, int amount);

int SCondition::AddParam(int param, s16 time, int amount) {
    int slot = Find(param);
    s8 v = mParams[param - 13];
    if (v * amount > 0) {
        int cur = v > 0 ? v : -v;
        if (__abs(amount) > cur) {
            mParams[param - 13] = amount;
        }
        if (time > mTimes[slot]) {
            mTimes[slot] = time;
        }
    } else if (v * amount == 0) {
        if (amount != 0) {
            mParams[param - 13] = amount;
        }
        if (time > mTimes[slot]) {
            mTimes[slot] = time;
        }
    } else {
        AddClamped(&mParams[param - 13], amount);
        mTimes[slot] = time;
    }
    Set(slot, param);
    return 0;
}

void SCondition::Show(s8 id) const {
    mOwner->mZone->Touch();
    u16 owner = mOwner->mId;
    if (BeginHostMsg(0x1C6)) {
        HostWriteU16(owner);
        HostWriteU8(id);
        EndHostMsg();
    }
}

void SCondition::ShowEnd(int id) const {
    mOwner->mZone->Touch();
    u16 owner = mOwner->mId;
    if (BeginHostMsg(0x1C8)) {
        HostWriteU16(owner);
        HostWriteU8(id);
        EndHostMsg();
    }
}

void SCondition::ShowCC1C0() {
    mOwner->mZone->Touch();
    u16 owner = mOwner->mId;
    if (BeginHostMsg(0x1C9)) {
        HostWriteU16(owner);
        EndHostMsg();
    }
}

void SCondition::Save(mpsStream* stream) {
    stream->WriteData(mTimes, 0x22);
    stream->WriteData(mLetters, 0x10);
    stream->WriteData(mParams, 3);
    stream->WriteS8(mField);
    stream->WriteU32(GetMask());
}

void SCondition::Load(mpsStream* stream) {
    stream->ReadU16s((u16*)mTimes, 0x11);
    stream->ReadU16s(mLetters, 8);
    StreamReadRaw(stream, mParams, 3);
    stream->ReadS8(&mField);
    u32 mask;
    stream->ReadU32(&mask);
    SetMask(mask);
}

void SCondition::OnAdd(int id) {
    if (id < 0 || id >= CONDITION_COUNT) {
        HANG();
    }
    mOwner->VEC(id);
}

void SCondition::OnRemove(int id) {
    if (id < 0 || id >= CONDITION_COUNT) {
        HANG();
    }
    mOwner->VF0(id);
}

static s8 AddClamped(s8* value, int amount) {
    int v = *value + amount;
    if (amount < 0) {
        if (v < -0x80) {
            v = -0x80;
        }
    } else if (v > 0x7F) {
        v = 0x7F;
    }
    *value = v;
    return *value;
}
