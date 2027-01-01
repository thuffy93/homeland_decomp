// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"

#include "shared/technique/STechniqueDirectAttack.inc"

STechniqueFeatDirectAttack::STechniqueFeatDirectAttack(TechniqueParam& param) : STechnique(param) {}

void STechniqueFeatDirectAttack::Execute(SCreature* owner, s16* time) {
    s16 motion;
    s16 attackTime;
    s16 stun;
    TechniqueMsg msg;
    SCreature* target = owner->mZone->Find(mTarget);
    owner->OnTechniqueTarget(target);
    PhenomenonDamage* phenomenon = MakeAttack(owner, &motion, &attackTime);
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    target->Receive(phenomenon, &result, owner);
    msg.Add(&result);
    delete phenomenon;
    if (IsPowerAttack(mId)) {
        if (owner->Base()->mPower >= (s16)AttackCost(owner->mRank, (u8)owner->mLevel)) {
            ((CCreature*)owner)->AddPower(-(s16)AttackCost(owner->mRank, (u8)owner->mLevel));
        }
    }
    Send(owner, &msg);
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

PhenomenonDamage* STechniqueFeatDirectAttack::MakeAttack(SCreature* owner, s16* motion, s16* time) {
    owner->AttackTimes(motion, time);
    return owner->MakeAttack(*time, 0, 0, 1);
}

int STechniqueFeatDirectAttack::Rate(SCreature* owner, bool flag) {
    s16 motion;
    s16 time;
    SCreature* target = owner->mZone->Find(mTarget);
    PhenomenonDamage* phenomenon = MakeAttack(owner, &motion, &time);
    return WouldReceiveOnce(target, owner, mId, phenomenon, flag);
}
