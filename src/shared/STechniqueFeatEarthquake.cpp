// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"

f32 CreatureDistance(CCreature* from, CCreature* to); // fn_3_86054 (placeholder)

// Unreferenced in this unit; kept as in the original (as in
// MotionStateCCFeatEarthquake).
static const u32 sEarthquakeUnk[4] = {0, 0, 6, 0};

class STechniqueFeatEarthquake : public STechnique {
public:
    STechniqueFeatEarthquake(TechniqueParam& param);
    virtual void ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg);
    virtual void Execute(SCreature* owner, s16* time);
    virtual int V20(SCreature* owner, SCreature* target, bool flag);
    Phenomenon* MakePhenomenon(SCreature* owner, SCreature* target);
};

STechniqueFeatEarthquake::STechniqueFeatEarthquake(TechniqueParam& param) : STechnique(param) {}

void STechniqueFeatEarthquake::Execute(SCreature* owner, s16* time) {
    Broadcast(owner);
    *time = VariantB(0x6C, owner->mModelId);
}

void STechniqueFeatEarthquake::ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg) {
    owner->OnTechniqueTarget(target);
    Phenomenon* phenomenon = MakePhenomenon(owner, target);
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    target->ReceiveTechnique(owner, mId, phenomenon, &result);
    msg->Add(&result);
    delete phenomenon;
}

Phenomenon* STechniqueFeatEarthquake::MakePhenomenon(SCreature* owner, SCreature* target) {
    f32 radius = owner->Base()->mRadius;
    f32 dist = CreatureDistance(owner->Base(), target->Base()) - radius;
    int damage = 180.0f + -4.8f * (dist - 5.0f);
    int capped = damage < 180 ? damage : 180;
    int amount = capped > 60 ? capped : 60;
    s16 power = VariantB(0x6C, owner->mModelId);
    return new PhenomenonDamageNormal(0, amount, power);
}

int STechniqueFeatEarthquake::V20(SCreature* owner, SCreature* target, bool flag) {
    Phenomenon* phenomenon = MakePhenomenon(owner, target);
    int result = target->WouldReceive(owner, mId, phenomenon, flag ? 1 : 0);
    delete phenomenon;
    return result;
}
