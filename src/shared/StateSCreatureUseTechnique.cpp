// Using a technique (a feat or spell): the technique object is built in
// place inside the state. Placeholder names.
#include "game/StateS.h"
#include "game/STechnique.h"
#include "game/HostMsg.h"

// Builds technique `id` in `buf` (STechnique.cpp's factory; placeholder).
STechnique* CreateTechnique(int id, int kind, u16 target, int arg, void* buf, int size);

s8* SpellSlot(SCreature* owner, int id);     // alone 0xAB3B8 (placeholder)
void EndTechnique(SCreature* owner);          // alone 0xAC8D0 (placeholder)
u8 IsTechniqueBlocked(SCondition* c, u32 mask); // alone 0x1101C (placeholder)
extern const u32 gTechniqueMasks[];           // alone .rodata 0xA86C (placeholder)

// A sub-player returning to its master (STechniqueFeatSubPlayerReturn.cpp).
class STechniqueFeatSubPlayerReturn : public STechnique {
public:
    void Cancel(SCreature* owner);
};

#ifdef MODULE_SERVER
#define TECHNIQUE_BUF 0x5C
#else
#define TECHNIQUE_BUF 0x38
#endif

class StateSCreatureUseTechnique : public StateSCreatureDoAction {
public:
    StateSCreatureUseTechnique(SCreature* owner, int id, int kind, u16 target, int arg);
    virtual void Exit(SCreature* owner);
    virtual int GetId();
    virtual bool IsBlocked(SCreature* owner);
    virtual void Fail(SCreature* owner);
    virtual void Act(SCreature* owner);
    virtual void Finish(SCreature* owner);

    STechnique* Technique() { return (STechnique*)mTechnique; }

    /* 0x1C */ u8 mTechnique[TECHNIQUE_BUF];
};

static inline u8 IsSpell(int id) {
    u8 spell = 0;
    if (id >= 0xB0 && id <= 0xF0) {
        spell = 1;
    }
    return spell;
}

StateSCreatureUseTechnique::StateSCreatureUseTechnique(SCreature* owner, int id, int kind, u16 target, int arg) {
    mKey.mActorId = owner->mId;
    mKey.mTargetId = target;
    mKey.mKind = 1;
    mKey.mArg = id;
    CreateTechnique(id, kind, target, arg, mTechnique, TECHNIQUE_BUF);
}

bool StateSCreatureUseTechnique::IsBlocked(SCreature* owner) {
    return Technique()->CanUse(owner, (int)&mMsgMode) == 0;
}

void StateSCreatureUseTechnique::Fail(SCreature* owner) {
    Technique()->OnStart(owner);
    StateSCreatureDoAction::Fail(owner);
}

// The two copies are written differently (register allocation; it also
// differs between the modules).
static inline void SendSpellBlocked(SCreature* owner, int id, u8 reason) {
    owner->mZone->Touch();
#ifdef MODULE_SERVER
    u16 actor;
    s16 power = owner->mPower;
    actor = owner->mId;
#else
    s16 power = owner->mPower;
    u16 actor = owner->mId;
#endif

    if (BeginHostMsg(0x1C0)) {
        HostWriteU16(actor);
        HostWriteS16(power);
        HostWriteU8(id);
        HostWriteU8(reason);
        EndHostMsg();
    }
}

static inline void SendSpellBlocked2(SCreature* owner, int id, u8 reason) {
    owner->mZone->Touch();
    u16 actor;
    s16 power = owner->mPower;
    actor = owner->mId;

    if (BeginHostMsg(0x1C0)) {
        HostWriteU16(actor);
        HostWriteS16(power);
        HostWriteU8(id);
        HostWriteU8(reason);
        EndHostMsg();
    }
}

void StateSCreatureUseTechnique::Act(SCreature* owner) {
    int id = Technique()->mId;
    ((CCreature*)owner)->AddPower(-(s16)Technique()->V1C(owner));
    if (owner->mParams.mStatus[6] == 0xA && IsSpell(id)) {
        mTimer = VariantB(0x89, owner->unk2);
        SendSpellBlocked(owner, id, 4);
        return;
    }
    if (IsSpell(id)) {
        owner->Run1(SpellSlot(owner, id));
    }
    if (owner->mParams.mStatus[6] == 9 && IsSpell(id) && IsTechniqueBlocked(&owner->mParams, gTechniqueMasks[id])) {
        mTimer = VariantB(0x89, owner->unk2);
        SendSpellBlocked2(owner, id, 5);
        return;
    }
    FaceTarget(owner);
    u16 time = 0xFFFF;
    Technique()->Execute(owner, (s16*)&time);
    mTimer = time;
    Technique()->Started(owner);
}

void StateSCreatureUseTechnique::Finish(SCreature* owner) {
    Technique()->V18(owner);
    owner->Act(mKey.mTargetId, &mKey.mKind);
    EndTechnique(owner);
}

void StateSCreatureUseTechnique::Exit(SCreature* owner) {
    StateSCreatureDoAction::Exit(owner);
    if (Technique()->mId == 3) {
        ((STechniqueFeatSubPlayerReturn*)Technique())->Cancel(owner);
    }
}

int StateSCreatureUseTechnique::GetId() {
    return 8;
}
