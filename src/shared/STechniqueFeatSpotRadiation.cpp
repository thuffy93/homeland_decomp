// A technique (feat or spell) on the host. Placeholder names.
// NONMATCHING: ApplyAround (96.6%): the loop's virtual ApplyTo call loads the
// vtable one instruction earlier in the original (scheduling).
// Batch 57 tried: this->ApplyTo, a self pointer, a target copy, the
// first ApplyTo before the iterator (much worse).
#include "game/STechnique.h"
#include "game/TargetFilter.h"

// A TargetFilter list, copied as one.
struct CreatureList {
    CCreature* mList[TargetFilter::kMax];
};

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

// Radiation around the target: damage to the target and the creatures near
// it.
class STechniqueFeatSpotRadiation : public STechnique {
public:
    STechniqueFeatSpotRadiation(int id, int kind, u16 target);
    virtual void ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg);
    virtual void OnStart(SCreature* owner);
    virtual void Execute(SCreature* owner, s16* time);
    virtual int V20(SCreature* owner, SCreature* target, bool flag);
    void ApplyAround(SCreature* owner, TechniqueMsg* msg, u8 max);
    Phenomenon* MakeDamage(SCreature* owner, int id);
    int Variant();

    /* 0x10 */ u8 mError;
};

STechniqueFeatSpotRadiation::STechniqueFeatSpotRadiation(int id, int kind, u16 target) : STechnique(id, kind, target) {}

void STechniqueFeatSpotRadiation::OnStart(SCreature* owner) {
    SendTechniqueError(owner, mError);
}

void STechniqueFeatSpotRadiation::Execute(SCreature* owner, s16* time) {
    TechniqueMsg msg;
    ApplyAround(owner, &msg, 0x1E);
    Send(owner, &msg);
    *time = VariantB(0x7C, owner->unk2);
}

void STechniqueFeatSpotRadiation::ApplyAround(SCreature* owner, TechniqueMsg* msg, u8 max) {
    SCreature* target = owner->mZone->Find(mTarget);
    CCreature* list[TargetFilter::kMax];
    TargetFilter::Clear(list);
    TargetFilter* filter = TargetFilter::Create(10, (CCreature*)target, 3);
    filter->Collect(list, 0);
    if (filter->Unk08()) {
        CCreature* near[TargetFilter::kMax];
        TargetFilter::Clear(near);
        filter->Collect(list, 0);
        filter->FromListInRange(near, list, 14.0f);
        *(CreatureList*)list = *(CreatureList*)near;
    }
    if (!filter) {
        HANG();
    }
    delete filter;
    FilterListIter it(list);
    ApplyTo(owner, target, msg);
    for (u8 count = 0; it.More(); it.Next(), count++) {
        if (count >= max) {
            break;
        }
        ApplyTo(owner, (SCreature*)*it.mCur, msg);
    }
}

void STechniqueFeatSpotRadiation::ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg) {
    owner->OnTechniqueTarget(target);
    Phenomenon* phenomenon = MakeDamage(owner, mId);
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    target->Receive(phenomenon, &result, owner);
    msg->Add(&result);
    delete phenomenon;
}

Phenomenon* STechniqueFeatSpotRadiation::MakeDamage(SCreature* owner, int id) {
    s16 time = VariantB(Variant(), owner->unk2);
    return new PhenomenonDamageNormal(0, 0.9f * (s16)owner->Base()->GetAttack(1), time);
}

int STechniqueFeatSpotRadiation::Variant() {
    return 0x61;
}

int STechniqueFeatSpotRadiation::V20(SCreature* owner, SCreature* target, bool flag) {
    Phenomenon* phenomenon = MakeDamage(owner, mId);
    int result = target->WouldReceive(owner, mId, phenomenon, flag ? 1 : 0);
    delete phenomenon;
    return result;
}
