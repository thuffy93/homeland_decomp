// A technique (feat or spell) on the host. Placeholder names.
// NONMATCHING: Absorb (alone 99.43%, server 99.34%): the spell loop's
// index/count/id registers rotate (ours i r7, count r5, id r6; original r6,
// r7, r5). Batch 59: ClassFlags returning int (narrowed into the u16 local)
// gives the original's lhz + clrlwi. Tried for the loop: i declared up front
// (before or after count), the list declared first, i++ instead of Next, the
// id in a local, the loop as an inline, autowrap.py (and pairs).
#include "game/STechnique.h"
#include "game/StateS.h"
#include "game/StateCC.h"
#include "game/HostMsg.h"

// The absorb feats: 0x7D-0x7F copy a status from the target; 0x80 takes a
// random spell from a random watching player and casts it.
class STechniqueFeatAbsorb : public STechnique {
public:
    STechniqueFeatAbsorb(int id, int kind, u16 target);
    virtual void ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg);
    virtual void Execute(SCreature* owner, s16* time);
    void Absorb(SCreature* owner);

    /* 0x10 */ u8 mStarted; // the spell was taken (second call: just report)
};

// The use-technique state the owner is in (StateSCreatureUseTechnique.cpp).
class StateSCreatureUseTechnique : public StateSCreatureDoAction {
public:
    /* 0x1C */ u8 mTechnique[TECHNIQUE_BUF];
};

// The player's techniques (SPlayer+0x490; StateCCP.h's TechniqueArray).
struct STechniqueList {
    u8& At(int i) {
        if (i < 0 || i >= mCount) {
            HANG();
        }
        return mIds[i];
    }
    int Next(int i) {
        if (i >= mCount) {
            HANG();
        }
        return i + 1;
    }

    /* 0x00 */ u8 mIds[0x30];
    /* 0x30 */ int mCount;
};

static inline int ClassFlags(int kind) {
    return gTechniqueClass[kind].mFlags;
}

static inline s8 InfoFlag(u8 id) {
    return gTechniqueInfo[id].unk0[0];
}

static inline u8 IsSpell(const u8& id) {
    u8 spell = 0;
    if ((int)id >= 0xB0 && (int)id <= 0xF0) {
        spell = 1;
    }
    return spell;
}

STechniqueFeatAbsorb::STechniqueFeatAbsorb(int id, int kind, u16 target) : STechnique(id, kind, target) {
    mStarted = 0;
}

void STechniqueFeatAbsorb::Execute(SCreature* owner, s16* time) {
    *time = VariantB(0x32, owner->unk2);
    if (mId == 0x80) {
        ActionStateSCreature* state = (ActionStateSCreature*)owner->mActionStates.mCurrent;
        if ((state ? state->GetId() : 0) != 8) {
            HANG();
        }
        Absorb(owner);
    } else {
        Broadcast(owner);
    }
}

void STechniqueFeatAbsorb::ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg) {
    Phenomenon* phenomenon;
    switch (mId) {
    case 0x7D:
        phenomenon = new PhenomenonCopyStatus(0);
        break;
    case 0x7E:
        phenomenon = new PhenomenonCopyStatus(1);
        break;
    case 0x7F:
        phenomenon = new PhenomenonCopyStatus(2);
        break;
    default:
        HANG();
    }
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    target->Receive(phenomenon, &result, owner);
    msg->Add(&result);
    delete phenomenon;
}

// Tells the clients whose spell the owner took (1) or tries to take (0).
static inline void SendAbsorbed(u16 id, u16 from, s8 taken) {
    if (BeginHostMsg(0x1C5)) {
        HostWriteU16(id);
        HostWriteU16(from);
        HostWriteS8(taken);
        EndHostMsg();
    }
}

static inline SCreature* PickOne(SCreatureList& list) {
    s8 pick = RandomRangeS8(&lbl_801ACAA4, 1, list.mCount);
    if (pick < 1) {
        HANG();
    }
    int i = pick - 1;
    if (i >= list.mCount) {
        HANG();
    }
    return ((SCreature**)&list.mCount)[i + 1];
}

void STechniqueFeatAbsorb::Absorb(SCreature* owner) {
    if (mStarted) {
        u16 id;
        u16 target;
        owner->mZone->Touch();
        target = mTarget;
        id = owner->mId;
        SendAbsorbed(id, target, 0);
        return;
    }
    mStarted = 1;
    SCreatureList watchers = owner->GetWatchers(1);
    SPlayer* player = WorldKeyB(PickOne(watchers));
    u8 spells[0x30];
    int count = 0;
    STechniqueList* list = (STechniqueList*)player->m490;
    for (int i = 0; i < list->mCount; i = list->Next(i)) {
        if (IsSpell(list->At(i)) && InfoFlag(list->At(i)) == 0) {
            spells[count++] = list->At(i);
        }
    }
    StateSCreatureUseTechnique* state = (StateSCreatureUseTechnique*)owner->mActionStates.mCurrent;
    state->mPhase = 0;
    state->mWait = VariantB(0x32, owner->unk2);
    owner->mZone->Touch();
    SendAbsorbed(owner->mId, player->mId, 1);
    if (count > 0) {
        int spell = spells[RandomRangeS8(&lbl_801ACAA4, 0, count - 1)];
        u16 target = mTarget;
        if (spell < 1 || spell >= 0xFB) {
            HANG();
        }
        int kind = gTechniqueInfo[spell].mClass;
        u16 flags = ClassFlags(kind);
        if ((u32)(kind - 1) <= 1 || (flags & 0x50)) {
            target = owner->mId;
        } else if ((flags & 3) != 1) {
            target = 0xFFFF;
        }
        CreateTechnique(spell, kind, target, 0, state->mTechnique, TECHNIQUE_BUF);
    }
}
