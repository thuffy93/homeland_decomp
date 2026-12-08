// A technique (feat or spell) on the host. Placeholder names.
// Hit is a const method (the technique ID load is scheduled early).
// NONMATCHING: MakeWind (98.7%):
// the range and the condition-weights pointer swap registers, and the
// original reads the creature kind for VariantB inside the new expression
// (after the null check, before GetAgility); a local comes closest.
#include "game/HostRodata.h"
#include "game/STechnique.h"
#include "game/StateCC.h"
#include "game/TargetFilter.h"

extern "C" double pow(double x, double y);
extern "C" double floor(double);
extern "C" double ceil(double);

static inline f32 FloorF(f32 x) {
    return floor(x);
}

static inline f32 CeilF(f32 x) {
    return ceil(x);
}

static inline f32 RoundF(f32 x) {
    return x >= 0.0f ? FloorF(0.5f + x) : CeilF(x - 0.5f);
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

static inline CCreature* ListAt(CCreature** list, u16 i) {
    if (i >= TargetFilter::kMax) {
        HANG();
    }
    return list[i];
}

// The blast spells (0xC1-0xC3, 0xF4): wind at the target and then, turning
// one way, at each creature around the caster, each weaker than the last.
class STechniqueSpellBlast : public STechnique {
public:
    STechniqueSpellBlast(int id, u16 target);
    virtual void Execute(SCreature* owner, s16* time);
    // mode 2: hits; 0/1: rates (into *total; 1: the V20 flag).
    void Blast(SCreature* owner, TechniqueMsg* msg, int mode, int* total);
    void Hit(SCreature* owner, SCreature* target, u32 index, TechniqueMsg* msg) const;
    PhenomenonDamage* MakeWind(SCreature* owner, int id, u32 index, u8 middle);
    int Rate(SCreature* owner, bool flag);
    int RateOne(SCreature* owner, SCreature* target, u32 index, bool flag);
    u16 Target() const { return mTarget; }
};

STechniqueSpellBlast::STechniqueSpellBlast(int id, u16 target) : STechnique(id, -1, target) {
    if (!((u32)(id - 0xC1) <= 2 || id == 0xF4)) {
        HANG();
    }
    if (mTarget == 0xFFFF) {
        HANG();
    }
}

void STechniqueSpellBlast::Execute(SCreature* owner, s16* time) {
    TechniqueMsg msg;
    Blast(owner, &msg, 2, 0);
    Send(owner, &msg);
    *time = VariantB(0x79, owner->unk2);
}

void STechniqueSpellBlast::Blast(SCreature* owner, TechniqueMsg* msg, int mode, int* total) {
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
        Hit(owner, target, n++, msg);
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
            Hit(owner, (SCreature*)ListAt(list, next), n, msg);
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

void STechniqueSpellBlast::Hit(SCreature* owner, SCreature* target, u32 index, TechniqueMsg* msg) const {
    owner->OnTechniqueTarget(target);
    PhenomenonDamage* phenomenon = ((STechniqueSpellBlast*)this)->MakeWind(owner, mId, index, 0);
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    target->ReceiveTechnique(owner, mId, phenomenon, &result);
    delete phenomenon;
    msg->Add(&result);
}

PhenomenonDamage* STechniqueSpellBlast::MakeWind(SCreature* owner, int id, u32 index, u8 middle) {
    AttackInfo info;
    f32 agility;
    f32 falloff;
    f32 base;
    f32 scale;
    u16 range;
    switch (id) {
    case 0xC1:
        base = 55.0f;
        scale = 75.0f;
        range = 10;
        agility = 0.02f;
        info = AttackInfo(0xF0, 1, 0, 0, 0, 0);
        break;
    case 0xC2:
        base = 100.0f;
        scale = 120.0f;
        range = 10;
        agility = 0.04f;
        info = AttackInfo(0xF0, 5, 0x14A, 1, 0, 0);
        break;
    case 0xC3:
        base = 155.0f;
        scale = 200.0f;
        range = 10;
        agility = 0.06f;
        info = AttackInfo(0xF0, 3, 0x14A, 1, 0, 0);
        break;
    case 0xF4:
        base = 70.0f;
        scale = 110.0f;
        range = 15;
        agility = 0.05f;
        info = AttackInfo(0xF0, 5, 0x14A, 1, 0, 0);
        break;
    }
    falloff = pow(0.8f, (f32)index);
    f32 damage = SpellDamage(base, (u8)owner->Base()->GetMind(), scale, range, middle);
    damage *= falloff;
    int amount = RoundF(damage);
    amount = amount & ~(amount >> 31);
    u16 who = owner->unk2;
    return new PhenomenonWind(2, amount, VariantB(0x79, who), 1, agility * (u8)owner->Base()->GetAgility(), info);
}

int STechniqueSpellBlast::Rate(SCreature* owner, bool flag) {
    int total;
    Blast(owner, 0, flag ? 1 : 0, &total);
    return total;
}

int STechniqueSpellBlast::RateOne(SCreature* owner, SCreature* target, u32 index, bool flag) {
    PhenomenonDamage* p = MakeWind(owner, mId, index, 1);
    int result = target->WouldReceive(owner, mId, p, flag ? 1 : 0);
    delete p;
    return result;
}

// The AI's rating of these spells (TechniqueRates145B70.cpp).
int RateBlast(SCreature* owner, int id, SCreature* target, bool flag) {
    if (!target) {
        HANG();
    }
    STechniqueSpellBlast technique(id, target->mId);
    return technique.Rate(owner, flag);
}
