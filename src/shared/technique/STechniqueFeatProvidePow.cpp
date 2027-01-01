// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"

// Gives some of the owner's power to the target.
class STechniqueFeatProvidePow : public STechniqueFeatProvide {
public:
    STechniqueFeatProvidePow(TechniqueParam& param) : STechniqueFeatProvide(param) {}
    virtual Phenomenon* MakeTake(int amount);
    virtual Phenomenon* MakeGive(int amount);
    virtual int Amount(SCreature* owner, SCreature* target);
    virtual int Have(SCreature* owner);
};

Phenomenon* STechniqueFeatProvidePow::MakeTake(int amount) {
    return new PhenomenonDamagePow(amount, 0);
}

Phenomenon* STechniqueFeatProvidePow::MakeGive(int amount) {
    return new PhenomenonHealPow(amount);
}

int STechniqueFeatProvidePow::Amount(SCreature* owner, SCreature* target) {
    int n = (s16)target->Base()->GetMaxPower() / 2;
    int room = (s16)target->Base()->GetMaxPower() - target->Base()->mPower;
    if (room < n) {
        n = room;
    }
    int have = owner->Base()->mPower;
    if (n < have) {
        have = n;
    }
    return have;
}

int STechniqueFeatProvidePow::Have(SCreature* owner) {
    return owner->Base()->mPower;
}
