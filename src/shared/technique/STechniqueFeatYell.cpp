// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"

// The yells: a condition on the target, or a strength boost for the owner.
STECHNIQUE_CLASS(STechniqueFeatYell);

STechniqueFeatYell::STechniqueFeatYell(int id, int kind, u16 target) : STechnique(id, kind, target) {}

void STechniqueFeatYell::Execute(SCreature* owner, s16* time) {
    Broadcast(owner);
    *time = VariantB(0x30, owner->mModelId);
}

void STechniqueFeatYell::ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg) {
    Phenomenon* phenomenon;
    switch (mId) {
    case 0x5E:
        phenomenon = new PhenomenonCondition(0, 0, (u8)owner->Base()->GetForce() + 10, AttackInfo(300, 1, 450, 3, 600, 2));
        break;
    case 0x5F:
        phenomenon = new PhenomenonCondition(3, 0, (u8)owner->Base()->GetForce() + 10, AttackInfo(60, 3, 150, 2, 240, 1));
        break;
    case 0x60:
        phenomenon = new PhenomenonTemporaryAddStr(0.5f * owner->Base()->GetBaseForce(), ((u8)owner->Base()->GetForce() * 10 / 0xFF + 12) * 30);
        target = owner;
        break;
    default:
        HANG();
    }
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    target->Receive(phenomenon, &result, owner);
    msg->Add(&result);
    delete phenomenon;
}
