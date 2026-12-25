// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"
#include "game/StateCC.h"
#include "game/SItem.h"

SItem* PlayerEquipped(SAccountPlayer* player, int slot); // fn_2_AAD48

// A monster's list at +0x480 (placeholder).
struct MonsterList480 {
    void Clear(); // alone 0xCA85C
};

// Whether the result is a hit, and its damage (as in
// STechniqueDirectAttack.inc).
static inline u8 ResultHit(PhenomenonResult* r) {
    if (r->mFlags & 1) {
        return 0;
    }
    if (r->mFlags & 4) {
        return 0;
    }
    switch (r->mType) {
    case 0x28:
        return (r->mBlowDamageFlags[0] >> 1) & 1;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        return (r->mDamageFlags >> 1) & 1;
    }
    return 0;
}

static inline int ResultDamage(PhenomenonResult* r) {
    if (r->mFlags & 1) {
        return 0;
    }
    if (r->mFlags & 4) {
        return 0;
    }
    switch (r->mType) {
    case 0x28:
        return *(s16*)&r->mDamage;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        return r->mDamage;
    }
    return 0;
}

// A punch that knocks the target back.
class STechniqueFeatBlowPunch : public STechnique {
public:
    STechniqueFeatBlowPunch(TechniqueParam& param);
    virtual void Execute(SCreature* owner, s16* time);
    Phenomenon* MakeAttack(SCreature* owner, s16* motion, s16* time);
    void OnBlow(SCreature* owner, SCreature* target, PhenomenonResult* result);
    int Rate(SCreature* owner, bool flag);
};

STechniqueFeatBlowPunch::STechniqueFeatBlowPunch(TechniqueParam& param) : STechnique(param) {}

void STechniqueFeatBlowPunch::Execute(SCreature* owner, s16* time) {
    s16 motion;
    s16 attackTime;
    s16 stun;
    TechniqueMsg msg;
    SCreature* target = owner->mZone->Find(mTarget);
    owner->OnTechniqueTarget(target);
    Phenomenon* phenomenon = MakeAttack(owner, &motion, &attackTime);
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    target->Receive(phenomenon, &result, owner);
    msg.Add(&result);
    delete phenomenon;
    Send(owner, &msg);
    OnBlow(owner, target, &result);
    SItem* weapon = PlayerEquipped((SAccountPlayer*)owner, 0);
    if (weapon) {
        weapon->OnHit(owner, target, &result);
    }
    if (ResultHit(&result)) {
        target->OnAttacked(owner, motion, &stun, ResultDamage(&result));
        *time = MaxS16(attackTime, stun);
    } else {
        *time = attackTime;
    }
}

Phenomenon* STechniqueFeatBlowPunch::MakeAttack(SCreature* owner, s16* motion, s16* time) {
    *motion = VariantA(0x3B, owner->mModelId);
    *time = VariantB(0x3B, owner->mModelId);
    int attack = owner->Base()->GetAttack(1);
    PhenomenonStrokeBlow* phenomenon = new PhenomenonStrokeBlow(attack, *time, 20.0f);
    phenomenon->mCritical = CriticalChance(owner->Base());
    return phenomenon;
}

static void OnBlowEnd(SCreature* creature);

void STechniqueFeatBlowPunch::OnBlow(SCreature* owner, SCreature* target, PhenomenonResult* result) {
    bool moved = false;
    if (!(result->mFlags & 1) && (((BlowResult*)result)->mFlags & BlowResult::kMoved)) {
        moved = true;
    }
    if (moved) {
        int frames = VariantA(0x3B, owner->mModelId);
        int wait = frames + ((BlowResult*)result)->mSteps;
        if (target->mHp > 0) {
            SMonster* monster = AsMonster(target);
            if (monster) {
                ((MonsterList480*)((u8*)monster + 0x480))->Clear();
            }
            target->SetNoWarp(wait, OnBlowEnd);
        }
    }
}

// When the knock-back ends.
static void OnBlowEnd(SCreature* creature) {
    creature->OnEscaped();
}

int STechniqueFeatBlowPunch::Rate(SCreature* owner, bool flag) {
    s16 motion;
    s16 time;
    SCreature* target = owner->mZone->Find(mTarget);
    Phenomenon* phenomenon = MakeAttack(owner, &motion, &time);
    return WouldReceiveOnce(target, owner, mId, phenomenon, flag);
}

// The AI's rating of this technique (TechniqueRates145B70.cpp; placeholder).
int RateBlowPunch(SCreature* owner, int id, SCreature* target, bool flag) {
    if (!target) {
        HANG();
    }
    TechniqueParam param;
    param.mId = id;
    if (id < 1 || id >= 0xFB) {
        HANG();
    }
    param.mKind = gTechniqueInfo[id].mClass;
    param.mTarget = target->mId;
    STechniqueFeatBlowPunch technique(param);
    return technique.Rate(owner, flag);
}
