// A technique (feat or spell) on the host. Placeholder names.
// Hit is a const method: that lets the technique ID load be scheduled
// ahead of the result stores.
#include "game/STechnique.h"
#include "game/StateCC.h"

#include "shared/technique/STechniqueDirectAttack.inc"

#include "game/TargetFilter.h"

// Whether the owner can strike from afar now (STechnique.cpp; placeholder).
u8 CanStrikeFar(SCreature* owner);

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

static inline CCreature* ListAt(CCreature** list, u16 i) {
    if (i >= TargetFilter::kMax) {
        HANG();
    }
    return list[i];
}

// A slash at the target and then, turning one way, at each creature around
// the owner (at most 29 more).
class STechniqueFeatSlashAround : public STechnique {
public:
    STechniqueFeatSlashAround(int id, u16 target);
    virtual u8 CanUse(SCreature* owner, int arg);
    virtual void OnStart(SCreature* owner);
    virtual void Execute(SCreature* owner, s16* time);
    // mode 2: hits; 0/1: rates (into *total; 1: the V20 flag).
    void Slash(SCreature* owner, TechniqueMsg* msg, s16* time, int mode, int* total);
    void Hit(SCreature* owner, SCreature* target, int index, TechniqueMsg* msg, s16* time) const;
    PhenomenonDamage* MakeDamage(SCreature* owner, int id, int index);
    int Rate(SCreature* owner, bool flag);
    u16 Target() const { return mTarget; }
    int RateOne(SCreature* owner, SCreature* target, int index, bool flag);

    /* 0x10 */ u8 mError;
};

u8 CanSlashAround(SCreature* owner);

STechniqueFeatSlashAround::STechniqueFeatSlashAround(int id, u16 target) : STechnique(id, -1, target) {
    if (mTarget == 0xFFFF) {
        HANG();
    }
}

u8 STechniqueFeatSlashAround::CanUse(SCreature* owner, int arg) {
    if (!CanSlashAround(owner)) {
        mError = 0x10;
        return 0;
    }
    return CanUseImpl(owner, arg, 0);
}

// Monsters of kinds 1-0x20 (but 0xF and 0x10) can always.
u8 CanSlashAround(SCreature* owner) {
    int kind = owner->mModelId;
    if (kind < 1 || kind > 0x20) {
        return 1;
    }
    if (kind == 0xF || kind == 0x10) {
        return 1;
    }
    return CanStrikeFar(owner);
}

void STechniqueFeatSlashAround::OnStart(SCreature* owner) {
    SendTechniqueError(owner, mError);
}

void STechniqueFeatSlashAround::Execute(SCreature* owner, s16* time) {
    TechniqueMsg msg;
    Slash(owner, &msg, time, 2, 0);
    if (IsPowerAttack(mId)) {
        if (owner->Base()->mPower >= (s16)AttackCost(owner->mRank, (u8)owner->mLevel)) {
            ((CCreature*)owner)->AddPower(-(s16)AttackCost(owner->mRank, (u8)owner->mLevel));
        }
    }
    Send(owner, &msg);
    *time = VariantB(0x6A, owner->mModelId);
}

void STechniqueFeatSlashAround::Slash(SCreature* owner, TechniqueMsg* msg, s16* time, int mode, int* total) {
    CCreature* list[TargetFilter::kMax];
    TargetFilter::Clear(list);
    TargetFilter* filter = TargetFilter::Create(3, (CCreature*)owner, 3);
    if (!filter) {
        HANG();
    }
    filter->Collect(list, 0);
    delete filter;
    int sum = 0;
    s8 done[TargetFilter::kMax];
    f32 angles[TargetFilter::kMax];
    FilterListIter it(list);
    u32 count = 0;
    for (; it.More(); it.Next(), count++) {
        done[count] = 0;
        f32 a;
        AngleBetween(&a, (CCreature*)owner, *it.mCur);
        angles[count] = a;
    }
    SCreature* target = owner->mZone->Find(Target());
    f32 start;
    AngleBetween(&start, (CCreature*)owner, (CCreature*)target);
    f32 cur = start;
    u32 n = 0;
    if (mode == 2) {
        Hit(owner, target, n++, msg, time);
    } else {
        sum = RateOne(owner, target, n++, mode == 1);
    }
    for (u32 i = 0; i < count; i++) {
        if ((CCreature*)target == ListAt(list, i)) {
            done[i] = 1;
        }
    }
    while (n < (count > 29 ? 29 : count)) {
        f32 best = 12.566371f;
        u32 next = 0xFFFFFFFF;
        for (u32 i = 0; i < count; i++) {
            if (!done[i]) {
                f32 d = angles[i] - cur;
                while (d < 0.0f) {
                    d += 6.2831855f;
                }
                while (d > 6.2831855f) {
                    d -= 6.2831855f;
                }
                if (best > d) {
                    next = i;
                    best = d;
                }
            }
        }
        if (next == 0xFFFFFFFF) {
            HANG();
        }
        if (mode == 2) {
            Hit(owner, (SCreature*)ListAt(list, next), n, msg, time);
        } else {
            sum += RateOne(owner, (SCreature*)ListAt(list, next), n, mode == 1);
        }
        cur = angles[next];
        done[next] = 1;
        n++;
    }
    if (mode != 2) {
        *total = sum;
    }
}

void STechniqueFeatSlashAround::Hit(SCreature* owner, SCreature* target, int index, TechniqueMsg* msg, s16* time) const {
    owner->OnTechniqueTarget(target);
    PhenomenonDamage* phenomenon = ((STechniqueFeatSlashAround*)this)->MakeDamage(owner, mId, index);
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    target->ReceiveTechnique(owner, mId, phenomenon, &result);
    delete phenomenon;
    msg->Add(&result);
    s16 motion = VariantA(0x6A, owner->mModelId);
    if (ResultHit(&result)) {
        s16 stun;
        target->OnAttacked(owner, motion, &stun, ResultDamage(&result));
        *time = MaxS16(motion, stun);
    } else {
        *time = motion;
    }
}

PhenomenonDamage* STechniqueFeatSlashAround::MakeDamage(SCreature* owner, int id, int index) {
    PhenomenonDamage* phenomenon = owner->MakeAttack(VariantB(0x6A, owner->mModelId), 1, 0, 0);
    phenomenon->mAmount = ClampDamage(0.9f * phenomenon->mAmount);
    return phenomenon;
}

int STechniqueFeatSlashAround::Rate(SCreature* owner, bool flag) {
    int total;
    Slash(owner, 0, 0, flag ? 1 : 0, &total);
    return total;
}

int STechniqueFeatSlashAround::RateOne(SCreature* owner, SCreature* target, int index, bool flag) {
    PhenomenonDamage* p = MakeDamage(owner, mId, index);
    int result = target->WouldReceive(owner, mId, p, flag ? 1 : 0);
    delete p;
    return result;
}

// The AI's rating of the feat (TechniqueRates145B70.cpp).
int RateSlashAround(SCreature* owner, SCreature* target, bool flag) {
    if (!CanSlashAround(owner)) {
        return 0;
    }
    if (!target) {
        HANG();
    }
    STechniqueFeatSlashAround technique(0x29, target->mId);
    return technique.Rate(owner, flag);
}
