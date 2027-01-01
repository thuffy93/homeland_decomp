// A technique (feat or spell) on the host. Placeholder names.
#include "game/HostRodata.h"
#include "game/STechnique.h"
#include "game/TargetFilter.h"
#include "game/StateCC.h"

// Extra test applied to each candidate (= TargetPredicate).
class TargetFilter::ConditionObj {
public:
    virtual bool Test(CCreature* creature) = 0;
};

int TechniqueFilterKind(int id); // alone 0x1CEB8: the TargetFilter kind (placeholder)

// Per lightning spell: how many it strikes and how hard (filled by the
// static initializer). Placeholder names.
struct LightningInfo {
    LightningInfo(u8 targets, u16 base, u16 mind, u16 range, f32 condition, const AttackInfo& info)
        : mTargets(targets), mBase(base), mMind(mind), mRange(range), mCondition(condition), mInfo(info) {}

    /* 0x00 */ u8 mTargets;
    /* 0x02 */ u16 mBase;
    /* 0x04 */ u16 mMind;
    /* 0x06 */ u16 mRange;
    /* 0x08 */ f32 mCondition;
    /* 0x0C */ AttackInfo mInfo;
};

struct LightningEntry {
    LightningEntry(u8 id, LightningInfo info) : mId(id), mInfo(info) {}

    /* 0x00 */ u8 mId;
    /* 0x04 */ LightningInfo mInfo;
};

static LightningEntry sLightning[7] = {
    LightningEntry(0xBA, LightningInfo(2, 0x1E, 0x3C, 0x0F, 0.02f, AttackInfo(0xF0, 8, 0, 0, 0, 0))),
    LightningEntry(0xBB, LightningInfo(2, 0x42, 0x78, 0x18, 0.04f, AttackInfo(0x14A, 4, 0x1FE, 8, 0x2B2, 4))),
    LightningEntry(0xBC, LightningInfo(3, 0x5A, 0x8F, 0x1E, 0.06f, AttackInfo(0x14A, 8, 0x1FE, 4, 0x2B2, 4))),
    LightningEntry(0xBD, LightningInfo(4, 0x73, 0xB6, 0x1E, 0.08f, AttackInfo(0x14A, 8, 0x1FE, 4, 0x2B2, 4))),
    LightningEntry(0xBE, LightningInfo(5, 0x8A, 0xE9, 0x1E, 0.1f, AttackInfo(0x14A, 8, 0x1FE, 4, 0x2B2, 4))),
    LightningEntry(0xF2, LightningInfo(2, 0x50, 0x8C, 0x0F, 0.03f, AttackInfo(0x14A, 8, 0x1FE, 4, 0, 0))),
    LightningEntry(0xF3, LightningInfo(3, 0x78, 0xF0, 0x1E, 0.07f, AttackInfo(0x14A, 8, 0x1FE, 8, 0, 0))),
};

const LightningInfo* GetLightningInfo(int id);

// A TargetFilter list, passed by value.
struct CreatureList {
    CCreature* m[TargetFilter::kMax];
};

// Lets through the creatures the owner isn't bound to (placeholder).
class TargetFilter::ConditionObjNotBind : public TargetFilter::ConditionObj {
public:
    ConditionObjNotBind(SCreature* owner) { mOwner = owner; }
    virtual bool Test(CCreature* creature);

    SCreature* mOwner;
};

static inline u16 CountList(CCreature** list) {
    u16 n = 0;
    for (int i = 0; i < TargetFilter::kMax; i++) {
        if (list[i]) {
            n++;
        }
    }
    return n;
}

static inline u8 MinU8(u8 a, u8 b) {
    return a < b ? a : b;
}

// Walks the non-empty entries of a TargetFilter list.
struct FilterListIter {
    FilterListIter(CCreature** list) : mList(list), mCur(list) {
        if (!*mCur) {
            Next();
        }
    }
    bool More() { return mCur < mList + TargetFilter::kMax; }
    void Next() {
        do {
            if (*++mCur) {
                break;
            }
        } while (mCur < mList + TargetFilter::kMax);
    }

    CCreature** mList;
    CCreature** mCur;
};

// The lightning spells: strike up to mTargets creatures, first the ones
// TargetFilter kind 0x13 finds, then others not bound to the owner.
class STechniqueSpellLightning : public STechnique {
public:
    STechniqueSpellLightning(int id, int kind);
    // Execute is declared first (the key function), which puts the
    // ConditionObj vtable right after ConditionObjNotBind's in .data.
    virtual void Execute(SCreature* owner, s16* time);
    virtual void ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg);
    virtual int V20(SCreature* owner, SCreature* target, bool flag);
    void ApplyRandom(SCreature* owner, CreatureList list, int count, TechniqueMsg* msg);
    int Damage(SCreature* owner, u8 middle);
    int Rate(SCreature* owner, bool flag);
    const LightningInfo* Info() { return GetLightningInfo(mId); }

    /* 0x10 */ u8 mTargets;
    /* 0x11 */ u8 mRated;
    /* 0x14 */ int mAmount;
};

STechniqueSpellLightning::STechniqueSpellLightning(int id, int kind) : STechnique(id, kind, 0xFFFF) {
    mTargets = GetLightningInfo(id)->mTargets;
    if (mTargets > 0x1E) {
        mTargets = 0x1E;
        HANG();
    }
}

void STechniqueSpellLightning::Execute(SCreature* owner, s16* time) {
    mAmount = Damage(owner, 0);
    CreatureList list;
    TargetFilter::Clear(list.m);
    TargetFilter* filter = TargetFilter::Create(0x13, (CCreature*)owner, 3);
    if (!filter) {
        HANG();
    }
    filter->Collect(list.m, 0);
    delete filter;
    u32 count = MinU8(mTargets, CountList(list.m));
    TechniqueMsg msg;
    ApplyRandom(owner, list, count, &msg);
    if (mTargets > count) {
        int rest = mTargets - count;
        TargetFilter* other = TargetFilter::Create(TechniqueFilterKind(mKind), (CCreature*)owner, 3);
        if (!other) {
            HANG();
        }
        TargetFilter::ConditionObjNotBind notBind(owner);
        other->Collect(list.m, (TargetPredicate*)&notBind);
        delete other;
        ApplyRandom(owner, list, rest, &msg);
    }
    Send(owner, &msg);
    *time = VariantB(0x78, owner->mModelId);
}

void STechniqueSpellLightning::ApplyRandom(SCreature* owner, CreatureList list, int count, TechniqueMsg* msg) {
    CCreature* picked[TargetFilter::kMax];
    TargetFilter::Clear(picked);
    TargetFilter::PickRandom(picked, list.m, count);
    for (FilterListIter it(picked); it.More(); it.Next()) {
        ApplyTo(owner, (SCreature*)*it.mCur, msg);
    }
}

void STechniqueSpellLightning::ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg) {
    owner->OnTechniqueTarget(target);
    const LightningInfo* info = GetLightningInfo(mId);
    u16 netId = owner->mModelId;
    PhenomenonLightning phenomenon(2, mAmount, VariantB(0x78, netId), info->mCondition * (u8)owner->Base()->GetAgility(), info->mInfo);
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    target->ReceiveTechnique(owner, mId, &phenomenon, &result);
    msg->Add(&result);
}

int STechniqueSpellLightning::Damage(SCreature* owner, u8 middle) {
    const LightningInfo* info = GetLightningInfo(mId);
    return SpellDamage(info->mBase, owner->Base()->GetMind(), info->mMind, info->mRange, middle);
}

const LightningInfo* GetLightningInfo(int id) {
    for (int i = 0; i < 7; i++) {
        LightningEntry* e = &sLightning[i];
        if (id == e->mId) {
            return &e->mInfo;
        }
    }
    HANG();
}

int STechniqueSpellLightning::Rate(SCreature* owner, bool flag) {
    mRated = 0;
    mAmount = Damage(owner, 1);
    int rate = RateImpl(owner, flag);
    if (mRated == 0) {
        return 0;
    }
    return rate / mRated * MinU8(mRated, GetLightningInfo(mId)->mTargets);
}

int STechniqueSpellLightning::V20(SCreature* owner, SCreature* target, bool flag) {
    mRated++;
    const LightningInfo* info = GetLightningInfo(mId);
    u16 netId = owner->mModelId;
    PhenomenonLightning phenomenon(2, mAmount, VariantB(0x78, netId), (u8)owner->Base()->GetAgility(), info->mInfo);
    return target->WouldReceive(owner, mId, &phenomenon, flag ? 1 : 0);
}

// The AI's rating of this technique (TechniqueRates145B70.cpp; placeholder).
int RateSpellLightning(SCreature* owner, int id, SCreature* target, bool flag) {
    if (id < 1 || id >= 0xFB) {
        HANG();
    }
    STechniqueSpellLightning technique(id, gTechniqueInfo[id].mClass);
    return technique.Rate(owner, flag);
}

// The original's 0x20 frame, unused saved r31 and spilled argument are
// optimization level 0 with scheduling off.
#pragma push
#pragma optimization_level 0
#pragma scheduling off
bool TargetFilter::ConditionObjNotBind::Test(CCreature* creature) {
    return !mOwner->V64((SCreature*)creature);
}
#pragma pop
