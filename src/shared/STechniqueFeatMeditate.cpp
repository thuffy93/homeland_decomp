// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"
#include "game/HostMsg.h"

class STechniqueFeatMeditate : public STechnique {
public:
    STechniqueFeatMeditate(TechniqueParam& param);
    virtual u8 CanUse(SCreature* owner, int arg);
    virtual void Execute(SCreature* owner, s16* time);
};

STechniqueFeatMeditate::STechniqueFeatMeditate(TechniqueParam& param) : STechnique(param) {}

u8 STechniqueFeatMeditate::CanUse(SCreature* owner, int arg) {
    if (owner->CanGuard()) {
        return 0;
    }
    return CanUseImpl(owner, arg, 0);
}

void STechniqueFeatMeditate::Execute(SCreature* owner, s16* time) {
    owner->mMeditating = 1;
    owner->mPowerTimer = -0x3C;
    owner->mZone->Touch();
    u16 id = owner->mId;
    if (BeginHostMsg(0x1C2)) {
        HostWriteU16(id);
        EndHostMsg();
    }
    *time = VariantB(9, owner->mModelId);
}
