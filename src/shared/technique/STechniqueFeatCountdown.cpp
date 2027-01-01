// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"
#include "game/StateCC.h"

void* CreatureCallC7BAC(CCreature* creature); // the creature's AI state (placeholder)
int BrainKind(void* brain);                   // alone 0xC7B7C (8: a monster's; placeholder)

// Hits the target for half the owner's attack and starts the owner's
// countdown (a monster's).
class STechniqueFeatCountdown : public STechnique {
public:
    STechniqueFeatCountdown(int id, int kind, u16 target);
    virtual void ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg);
    virtual void Execute(SCreature* owner, s16* time);
    virtual int V20(SCreature* owner, SCreature* target, bool flag);
    Phenomenon* MakePhenomenon(SCreature* owner);
    int Rate(SCreature* owner, bool flag);
};

STechniqueFeatCountdown::STechniqueFeatCountdown(int id, int kind, u16 target) : STechnique(id, kind, target) {}

void STechniqueFeatCountdown::Execute(SCreature* owner, s16* time) {
    void* brain = CreatureCallC7BAC(owner->Base());
    if (BrainKind(brain) != 8) {
        HANG();
    }
#ifdef MODULE_SERVER
    *((u8*)brain + 0x4AC) = 1;
#else
    *((u8*)brain + 0x4A8) = 1;
#endif
    Broadcast(owner);
    *time = VariantB(0x28, owner->mModelId);
}

void STechniqueFeatCountdown::ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg) {
    owner->OnTechniqueTarget(target);
    Phenomenon* phenomenon = MakePhenomenon(owner);
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    target->ReceiveTechnique(owner, mId, phenomenon, &result);
    delete phenomenon;
    msg->Add(&result);
}

Phenomenon* STechniqueFeatCountdown::MakePhenomenon(SCreature* owner) {
    return new PhenomenonDamageNormal(0, (int)(0.5f * (s16)owner->Base()->GetAttack(1)), VariantB(0x28, owner->mModelId));
}

int STechniqueFeatCountdown::V20(SCreature* owner, SCreature* target, bool flag) {
    Phenomenon* phenomenon = MakePhenomenon(owner);
    int result = target->WouldReceive(owner, mId, phenomenon, flag ? 1 : 0);
    delete phenomenon;
    return result;
}

int STechniqueFeatCountdown::Rate(SCreature* owner, bool flag) {
    return RateImpl(owner, flag);
}

// The AI's rating of this technique (placeholder).
int RateCountdown(SCreature* owner, bool flag) {
    STechniqueFeatCountdown technique(0x55, gTechniqueInfo[0x55].mClass, 0xFFFF);
    return technique.Rate(owner, flag);
}
