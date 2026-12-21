// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"
#include "game/HostMsg.h"

// Pretends to affect something: the clients are shown a random effect.
class STechniqueFeatFakeAffect : public STechnique {
public:
    STechniqueFeatFakeAffect(int id, int kind, u16 target);
    virtual void Execute(SCreature* owner, s16* time);
};

STechniqueFeatFakeAffect::STechniqueFeatFakeAffect(int id, int kind, u16 target) : STechnique(id, kind, target) {}

// The effect read through an inline and the id masked: their temporaries
// give the server owner one more neighbour, which it needs for r31.
static inline u8 RandomEffect() {
    return RandomRangeU8(&lbl_801ACAA4, 0, 0xD);
}

void STechniqueFeatFakeAffect::Execute(SCreature* owner, s16* time) {
    u16 id;
    u8 effect = RandomEffect();
    if (effect >= 10) {
        effect = 9;
    }
    owner->mZone->Touch();
    id = owner->mId & 0xFFFF;
    if (BeginHostMsg(0x1C4)) {
        HostWriteU16(id);
        HostWriteU8(effect);
        EndHostMsg();
    }
    if (effect == 9) {
        owner->OnEscaped();
        *time = 0x5A;
        if (owner->mNoWarp <= 0) {
            owner->SetNoWarp(*(u16*)time, 0);
        }
    } else {
        *time = VariantB(2, owner->unk2);
    }
}
