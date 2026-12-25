// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"

// The experience given at each level (CAbio.cpp).
extern int gProvideExpAmount[];

// Gives some of the owner's experience to the target.
class STechniqueFeatProvideExp : public STechnique {
public:
    STechniqueFeatProvideExp(u16 target, int level);
    virtual void Execute(SCreature* owner, s16* time);

    /* 0x10 */ int mLevel;
};

STechniqueFeatProvideExp::STechniqueFeatProvideExp(u16 target, int level) : STechnique(0x11, -1, target) {
    mLevel = level;
}

void STechniqueFeatProvideExp::Execute(SCreature* owner, s16* time) {
    int before;
    int exp;
    SCreature* target;
    exp = gProvideExpAmount[mLevel];
    TechniqueMsg msg;
    target = owner->mZone->Find(mTarget);
    owner->OnTechniqueTarget(target);
    before = owner->mExp;
    PhenomenonAddExp give(-exp);
    PhenomenonResult giveResult;
    giveResult.mFlags = 0;
    giveResult.mDamageResult = 0;
    owner->Receive(&give, &giveResult, owner);
    PhenomenonAddExp take(-(owner->mExp - before));
    PhenomenonResult takeResult;
    takeResult.mFlags = 0;
    takeResult.mDamageResult = 0;
    target->Receive(&take, &takeResult, owner);
    msg.Add(&takeResult);
    msg.Add(&giveResult);
    Send(owner, &msg);
    *time = VariantB(8, owner->mModelId);
}
