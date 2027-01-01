// The golem egg ace: creates a capsule golem in front of the target.
// Placeholder names.
#include "game/SCreature.h"
#include "game/STechnique.h"

bool SToolGolemEggAce::Use(SCreature* user, int* arg, u16 target, s16* time) {
    m10 = 0xFFFF;
    SCreature* to = user->mZone->Find(target);
    user->Base()->AddPower(-(s16)V20());
    PhenomenonCreateGolemAce phenomenon;
    TechniqueMsg msg;
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    to->Receive(&phenomenon, &result, user);
    msg.Add(&result);
    SendResult(user, target, &msg, 0);
    *time = VariantB(UseMotion(user == to), user->mModelId);
    bool ok = result.mSuccess == 0;
    return ok;
}

SToolGolemEggAce::~SToolGolemEggAce() {}

u8 SToolGolemEggAce::Finish(SCreature* user, int arg) {
    return 0;
}

Phenomenon* SToolGolemEggAce::MakePhenomenon(SCreature* user, SCreature* target) {
    return 0;
}
