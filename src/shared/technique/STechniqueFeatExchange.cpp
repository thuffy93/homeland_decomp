// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"

// Swaps the places of the owner and the target.
class STechniqueFeatExchange : public STechnique {
public:
    STechniqueFeatExchange(int id, int kind, u16 target);
    virtual void ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg);
    virtual void Execute(SCreature* owner, s16* time);
    virtual void V18(SCreature* owner);
};

STechniqueFeatExchange::STechniqueFeatExchange(int id, int kind, u16 target) : STechnique(id, kind, target) {}

void STechniqueFeatExchange::Execute(SCreature* owner, s16* time) {
    Broadcast(owner);
    *time = VariantB(0x13, owner->mModelId);
}

static void OnExchangeEnd(SCreature* creature);

// Whether the creature can't be moved (placeholder).
static inline bool Busy(SCreature* c) { return c->V74() || c->V78(); }

void STechniqueFeatExchange::ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg) {
    owner->OnTechniqueTarget(target);
    if (mId != 0x46) {
        HANG();
    }
    int frames = VariantA(0x13, owner->mModelId);
    s16 wait = frames + 0x14;
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    Phenomenon* toTarget = 0;
    Phenomenon* toOwner = 0;
    int ownerSize = owner->V114();
    int targetSize = target->V114();
    bool targetBusy = Busy(target);
    if (!targetBusy && ((ownerSize == 0 && targetSize == 0) || (ownerSize == 1 && targetSize == 1 && target->V64(owner)))) {
        bool ownerBusy = Busy(owner);
        if (!ownerBusy) {
            toTarget = new PhenomenonTransfer(owner->mPos, owner->mFacing);
            toOwner = new PhenomenonTransfer(target->mPos, target->mFacing);
        } else {
            toOwner = new PhenomenonTransfer();
        }
    } else {
        toTarget = new PhenomenonTransfer();
    }
    if (toTarget) {
        target->Receive(toTarget, &result, owner);
        if (result.mDamageFlags == 0) {
            target->SetNoWarp(wait, OnExchangeEnd);
        }
        msg->Add(&result);
    }
    if (toOwner) {
        owner->Receive(toOwner, &result, owner);
        if (result.mDamageFlags == 0) {
            owner->SetNoWarp(wait, 0);
        }
        msg->Add(&result);
    }
    if (toTarget) {
        delete toTarget;
    }
    if (toOwner) {
        delete toOwner;
    }
}

void STechniqueFeatExchange::V18(SCreature* owner) {}

// When the exchange ends.
static void OnExchangeEnd(SCreature* creature) {}
