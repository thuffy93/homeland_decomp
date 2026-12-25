// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"
#include "game/StateCC.h"
#include "game/TargetFilter.h"

int TechniqueFilterKind(int id); // alone 0x1CEB8: the TargetFilter kind (placeholder)

// Walks the non-empty entries of a TargetFilter list (started by Init).
struct ListIter {
    void Init(CCreature** list) {
        mList = list;
        mCur = list;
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

// Rocks (0x8C) or fire (0x8D) on the creatures around the owner.
class STechniqueFeatRockstoneWidely : public STechnique {
public:
    STechniqueFeatRockstoneWidely(int id, int kind);
    virtual void ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg);
    virtual void OnStart(SCreature* owner);
    virtual void Execute(SCreature* owner, s16* time);
    virtual int V20(SCreature* owner, SCreature* target, bool flag);
    void ApplyAll(SCreature* owner, TechniqueMsg* msg, u8 max);
    void ApplyAround(SCreature* owner, TechniqueMsg* msg, u8 max);
    Phenomenon* MakePhenomenon(SCreature* owner, int id);
    int Variant();
    u8 MaxTargets();
    int Rate(SCreature* owner, bool flag);

    /* 0x10 */ u8 mError;
    /* 0x11 */ u8 mRated; // targets rated by V20
};

STechniqueFeatRockstoneWidely::STechniqueFeatRockstoneWidely(int id, int kind) : STechnique(id, kind, 0xFFFF) {}

void STechniqueFeatRockstoneWidely::OnStart(SCreature* owner) {
    SendTechniqueError(owner, mError);
}

void STechniqueFeatRockstoneWidely::Execute(SCreature* owner, s16* time) {
    TechniqueMsg msg;
    ApplyAll(owner, &msg, 0x1E);
    Send(owner, &msg);
    *time = VariantB(Variant(), owner->mModelId);
}

void STechniqueFeatRockstoneWidely::ApplyAll(SCreature* owner, TechniqueMsg* msg, u8 max) {
    if ((gTechniqueClass[mKind].mFlags & 3) != 1u) {
        ApplyAround(owner, msg, max);
    }
}

void STechniqueFeatRockstoneWidely::ApplyAround(SCreature* owner, TechniqueMsg* msg, u8 max) {
    CCreature* list[TargetFilter::kMax];
    TargetFilter::Clear(list);
    TargetFilter* filter = TargetFilter::Create(TechniqueFilterKind(mKind), (CCreature*)owner, 3);
    if (!filter) {
        HANG();
    }
    filter->Collect(list, 0);
    delete filter;
    CCreature* picked[TargetFilter::kMax];
    ListIter it;
    switch (mKind) {
    case 0x17:
    case 0x18:
        TargetFilter::Clear(picked);
        TargetFilter::PickRandom(picked, list, MaxTargets());
        it.Init(picked);
        break;
    default:
        it.Init(list);
        break;
    }
    for (u8 count = 0; it.More(); it.Next(), count++) {
        if (count >= max) {
            break;
        }
        ApplyTo(owner, (SCreature*)*it.mCur, msg);
    }
}

void STechniqueFeatRockstoneWidely::ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg) {
    owner->OnTechniqueTarget(target);
    Phenomenon* phenomenon = MakePhenomenon(owner, mId);
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    target->Receive(phenomenon, &result, owner);
    msg->Add(&result);
    delete phenomenon;
}

Phenomenon* STechniqueFeatRockstoneWidely::MakePhenomenon(SCreature* owner, int id) {
    s16 time = VariantB(Variant(), owner->mModelId);
    Phenomenon* phenomenon = 0;
    switch (id) {
    case 0x8C:
        phenomenon = new PhenomenonDamageNormal(0, 0.9f * (s16)owner->Base()->GetAttack(1), time);
        break;
    case 0x8D:
        phenomenon = new PhenomenonFire(0, 0.9f * (s16)owner->Base()->GetAttack(1), time);
        break;
    }
    return phenomenon;
}

int STechniqueFeatRockstoneWidely::Variant() {
    int variant = 0xE1;
    switch (mId) {
    case 0x8C:
        variant = 0x67;
        break;
    case 0x8D:
        variant = 0x68;
        break;
    }
    return variant;
}

u8 STechniqueFeatRockstoneWidely::MaxTargets() {
    switch (mId) {
    case 0x8C:
        return 10;
    case 0x8D:
        return 10;
    }
    return 1;
}

int STechniqueFeatRockstoneWidely::V20(SCreature* owner, SCreature* target, bool flag) {
    mRated++;
    Phenomenon* p = MakePhenomenon(owner, mId);
    int result = target->WouldReceive(owner, mId, p, flag ? 1 : 0);
    delete p;
    return result;
}

static inline u8 MinU8(u8 a, u8 b) {
    return a < b ? a : b;
}

int STechniqueFeatRockstoneWidely::Rate(SCreature* owner, bool flag) {
    mRated = 0;
    int rate = RateImpl(owner, flag);
    if (mRated == 0) {
        return 0;
    }
    return rate / mRated * MinU8(mRated, MaxTargets());
}

// The AI's rating of these feats (TechniqueRates145B70.cpp).
int RateRockstoneWidely(SCreature* owner, int id, SCreature* target, bool flag) {
    if (id < 1 || id >= 0xFB) {
        HANG();
    }
    STechniqueFeatRockstoneWidely technique(id, gTechniqueInfo[id].mClass);
    return technique.Rate(owner, flag);
}
