// A golem egg: summons the item's golem (a sub player) next to the target.
// Placeholder names.
#include "game/SCreature.h"
#include "game/STechnique.h"

bool SToolGolemEgg::Use(SCreature* user, int* arg, u16 target, s16* time) {
    m10 = 0xFFFF;
    SCreature* to = user->mZone->Find(target);
    user->Base()->AddPower(-(s16)V20());
    PhenomenonSummonSubPlayer* phenomenon = new PhenomenonSummonSubPlayer(mId);
    TechniqueMsg msg;
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    to->Receive(phenomenon, &result, user);
    msg.Add(&result);
    delete phenomenon;
    SendResult(user, target, &msg, 0);
    *time = VariantB(UseMotion(user == to), user->mModelId);
    bool ok = result.mSuccess == 1;
    return ok;
}

SToolGolemEgg::~SToolGolemEgg() {}

u8 SToolGolemEgg::Finish(SCreature* user, int arg) {
    return 0;
}

Phenomenon* SToolGolemEgg::MakePhenomenon(SCreature* user, SCreature* target) {
    return 0;
}
