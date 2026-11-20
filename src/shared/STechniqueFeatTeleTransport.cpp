// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"

class STechniqueFeatTeleTransport : public STechnique {
public:
    STechniqueFeatTeleTransport(TechniqueParam& param);
    virtual void ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg);
    virtual void Execute(SCreature* owner, s16* time);
    void SetArgs(int a, int b, SCreature* player);

    /* 0x10 */ int mA;
    /* 0x14 */ int mB;
    /* 0x18 */ SCreature* mPlayer;
};

STechniqueFeatTeleTransport::STechniqueFeatTeleTransport(TechniqueParam& param)
    : STechnique(0x20, 4, param.mTarget) {}

void STechniqueFeatTeleTransport::Execute(SCreature* owner, s16* time) {
    Broadcast(owner);
    *time = VariantB(0x1A, owner->unk2);
}

void STechniqueFeatTeleTransport::ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg) {
    Phenomenon* phenomenon;
    SAccountPlayer* player = ToAccountPlayer(mPlayer);
    int a = mA;
    phenomenon = new PhenomenonTeleTransport(a, mB, player);
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    owner->OnTechniqueTarget(owner);
    owner->Receive(phenomenon, &result, owner);
    if (result.mSuccess != 1) {
        owner->Base()->AddPower((s16)V1C(owner));
    }
    msg->Add(&result);
    delete phenomenon;
}

void STechniqueFeatTeleTransport::SetArgs(int a, int b, SCreature* player) {
    mA = a;
    mB = b;
    mPlayer = player;
}
