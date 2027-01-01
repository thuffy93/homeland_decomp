// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"
#include "game/StateCC.h"

// Lowers the target's STR, AGI or INT (0x52-0x54) by half the owner's force
// for a while.
class STechniqueFeatVomitGel : public STechnique {
public:
    STechniqueFeatVomitGel(int id, int kind, u16 target);
    virtual void ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg);
    virtual void Execute(SCreature* owner, s16* time);
    int WouldAffect(SCreature* owner, SCreature* target, u8 flag);
    Phenomenon* MakePhenomenon(SCreature* owner);
};

STechniqueFeatVomitGel::STechniqueFeatVomitGel(int id, int kind, u16 target) : STechnique(id, kind, target) {}

void STechniqueFeatVomitGel::Execute(SCreature* owner, s16* time) {
    Broadcast(owner);
    *time = VariantB(0x25, owner->mModelId);
}

void STechniqueFeatVomitGel::ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg) {
    Phenomenon* phenomenon = MakePhenomenon(owner);
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    target->Receive(phenomenon, &result, owner);
    delete phenomenon;
    msg->Add(&result);
}

Phenomenon* STechniqueFeatVomitGel::MakePhenomenon(SCreature* owner) {
    int amount = (int)(0.5f * (u8)owner->Base()->GetForce());
    Phenomenon* phenomenon;
    switch (mId) {
    case 0x52:
        phenomenon = new PhenomenonTemporarySubStr(amount, 0x1C2);
        break;
    case 0x53:
        phenomenon = new PhenomenonTemporarySubAgi(amount, 0x1C2);
        break;
    case 0x54:
        phenomenon = new PhenomenonTemporarySubInt(amount, 0x1C2);
        break;
    default:
        HANG();
    }
    if (!phenomenon) {
        HANG();
    }
    return phenomenon;
}

int STechniqueFeatVomitGel::WouldAffect(SCreature* owner, SCreature* target, u8 flag) {
    Phenomenon* phenomenon = MakePhenomenon(owner);
    return WouldReceiveOnce(target, owner, mId, phenomenon, flag);
}

// The AI's rating of this technique (placeholder).
int RateVomitGel(SCreature* owner, int id, SCreature* target, u8 flag) {
    if (id < 1 || id >= 0xFB) {
        HANG();
    }
    STechniqueFeatVomitGel technique(id, gTechniqueInfo[id].mClass, 0xFFFF);
    return technique.WouldAffect(owner, target, flag);
}
