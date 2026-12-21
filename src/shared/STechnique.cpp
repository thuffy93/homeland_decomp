// The host techniques' base (STechnique) and the factory that builds a
// technique by ID in a caller's buffer. Placeholder names. The factories
// and their table are generated (build/scratch/stgen.py) into
// STechniqueFactory.inc.
//
// NONMATCHING (alone and server alike): Started (95.6%: the loop's offset
// starts as `mr` from the index).
// Batch 57 tried: `int i` at function top, `int i = 0;` before the
// loop (in and outside the if); decomp-permuter on a faithful harness (15 min)
// found nothing. Batch 58: autowrap.py (member reads and call arguments
// through inlines) and an inline Zero() start, a `start` local, s32/u64
// indices found nothing.
#include "game/STechnique.h"
#include "game/SCreature.h"
#include "game/StateS.h"
#include "game/StateCC.h"
#include "game/TargetFilter.h"
#include "game/ManualMsgSender.h"
#include "game/HostMsg.h"
#include "game/main/mpsStream.h"

// Unreferenced in this unit; kept as in the original.
static const u32 sSTechniqueUnk[2] = {0, 0};

extern "C" void* PlacementAlloc(u32 size, void* buf, u32 cap); // placement allocation with a size check (main.dol)

// Builds an object in a technique buffer.
inline void* operator new(u32 size, void* buf, int cap) {
    return PlacementAlloc(size, buf, cap);
}

// The host's chunked sender (SManualMsgSender.cpp; the object is in
// unk_0A3084.cpp).
class SManualMsgSender : public ManualMsgSender {
public:
    virtual u8 BeginMsg(u16 id);
    virtual void EndMsg();
    virtual void WriteU16(u16 value);
    virtual void WriteU32(u32 value);
    virtual void WriteData(void* data, u32 size);
};
extern SManualMsgSender gSManualMsgSender;

int TechniqueFilterKind(int id); // alone 0x1CEB8: the TargetFilter kind (placeholder)
u8 TechniqueC14C(int technique); // alone 0xC14C (placeholder)
#ifdef MODULE_SERVER
int TechniqueCost(SCreature* creature, int technique); // (SAbio.cpp; s16 there)
#else
int TechniqueCost(CCreature* creature, int technique); // (CAbio.cpp; s16 there)
#endif
void SendTechniqueAs(SCreature* owner, int id, TechniqueMsg* msg);
#ifdef MODULE_SERVER
#define CanStrikeFarAt fn_4_E6874
#else
#define CanStrikeFarAt fn_2_2080C
#endif
extern "C" u8 CanStrikeFarAt(CCreature* c); // Creature_2.cpp (placeholder)

// Walks the non-empty entries of a TargetFilter list.
struct FilterListIter {
    FilterListIter(CCreature** list) : mList(list), mCur(list) {
        if (!*mCur) {
            Next();
        }
    }
    bool More() { return mCur < mList + TargetFilter::kMax; }
    void Next() {
        do {
            if (*++mCur) {
                break;
            }
        } while (mCur < mList + TargetFilter::kMax);
    }

    CCreature** mList;
    CCreature** mCur;
};

static inline int ActionId(SCreature* c) {
    return c->mActionStates.Cur() ? c->mActionStates.Cur()->GetId() : 0;
}

STechnique::STechnique(int id, int kind, u16 target) {
    mId = id;
    if (kind >= 0x1F) {
        HANG();
    }
    mKind = kind;
    mTarget = target;
}

#include "shared/STechniqueFactory.inc"

STechnique* CreateTechnique(int id, int kind, u16 target, int arg, void* buf, int size) {
    if (id <= 0 || id >= 0xFB) {
        HANG();
    }
    TechniqueFactory create = sFactories[id];
    if (create) {
        return create(id, kind, target, arg, buf, size);
    }
    return 0;
}

static inline bool IsSpell(int id) {
    bool spell = 0;
    if (id >= 0xB0 && id <= 0xF0) {
        spell = 1;
    }
    return spell;
}

u8 STechnique::CanUseImpl(SCreature* owner, int arg, u8 flag) {
    if (!(flag & 1) && owner->V4C()->IsActionLocked()) {
        return 0;
    }
    if (((u8*)owner->GetStatus())[2] == 3 && !IsSpell(mId)) {
        return 0;
    }
    if (!(flag & 2) && owner->mParams.mSlots[0xB] != 0x21 && !IsSpell(mId)) {
        return 0;
    }
    s16 power = (s16)(int)owner->mPower;
    if (power < (s16)V1C(owner)) {
        *(int*)arg = 0;
        return 0;
    }
    if (mTarget != 0xFFFF) {
        SCreature* target = owner->mZone->Find(mTarget);
        if (!target) {
            return 0;
        }
        if (!(flag & 4) && !owner->mZone->FindObject(Target())) {
            return 0;
        }
        if (!(flag & 8) && ActionId(target) == 2) {
            return 0;
        }
    }
    SAccountPlayer* player = AsAccountPlayer(owner);
    if (player && player->mBusy >= 0) {
        return 0;
    }
    if (owner->mZone->PlayerAverage() - 0x400 < 0x303) {
        return 0;
    }
    return 1;
}

void STechnique::OnStart(SCreature* owner) {}

void STechnique::Broadcast(SCreature* owner) {
    TechniqueMsg msg;
    ApplyToTargets(owner, &msg, 0x1E);
    Send(owner, &msg);
}

void STechnique::ApplyToTargets(SCreature* owner, TechniqueMsg* msg, u8 max) {
    if ((gTechniqueClass[mKind].mFlags & 3U) == 1) {
        SCreature* target = owner->mZone->Find(mTarget);
        if (target && ActionId(target) != 2) {
            ApplyTo(owner, target, msg);
        }
        return;
    }
    CCreature* list[TargetFilter::kMax];
    TargetFilter::Clear(list);
    TargetFilter* filter = TargetFilter::Create(TechniqueFilterKind(mKind), (CCreature*)owner, 3);
    if (!filter) {
        HANG();
    }
    filter->Collect(list, 0);
    delete filter;
    u8 count = 0;
    for (FilterListIter it(list); it.More(); it.Next(), count++) {
        if (count >= max) {
            break;
        }
        ApplyTo(owner, (SCreature*)*it.mCur, msg);
    }
}

void STechnique::ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg) {}

void STechnique::Send(SCreature* owner, TechniqueMsg* msg) {
    SendTechniqueAs(owner, mId, msg);
}

void SendTechniqueAs(SCreature* owner, int id, TechniqueMsg* msg) {
    owner->mZone->Touch();
    mpsStream* s = (mpsStream*)gSManualMsgSender.Begin(0x1BF);
    s->WriteS16(owner->mId);
    s->WriteS16(owner->mPower);
    s->WriteU8(id);
    s->WriteU32(msg->mWriter.Size());
    s->WriteData(msg->mWriter.Begin(), msg->mWriter.Size());
    gSManualMsgSender.Send();
}

void SendTechniqueError(SCreature* owner, int reason) {
    if (reason && owner->V150()) {
        HostSendEscaped(ToAccountPlayer(owner));
        u16 id = owner->mId;
        if (BeginHostMsg(0x264)) {
            HostWriteU16(id);
            HostWriteU8((u8)reason);
            EndHostMsg();
        }
    }
}

int STechnique::V1C(SCreature* owner) {
#ifdef MODULE_SERVER
    return TechniqueCost(owner, mId);
#else
    return TechniqueCost(owner->Base(), mId);
#endif
}

u8 CanStrikeFar(SCreature* owner) {
    if (((u8*)owner->GetStatus())[0xB] != 0x21) {
        return 0;
    }
    return CanStrikeFarAt(owner->Base()) != 0;
}

void STechnique::Started(SCreature* owner) {
    if (TechniqueC14C(mId)) {
        SCreatureIdList* list = &owner->mTargeted;
        for (int i = 0; i < list->mCount; i++) {
            SZone* zone = owner->mZone;
            SCreature* c = zone->Find(list->At(i));
            if (!c) {
                HANG();
            }
            c->EndPhenomenon();
            if (i >= list->mCount) {
                HANG();
            }
        }
    }
}

int STechnique::RateImpl(SCreature* owner, bool flag) {
    int rate = 0;
    if ((gTechniqueClass[mKind].mFlags & 3U) == 1) {
        SCreature* target = owner->mZone->Find(mTarget);
        rate = V20(owner, target, flag);
    } else {
        CCreature* list[TargetFilter::kMax];
        TargetFilter::Clear(list);
        TargetFilter* filter = TargetFilter::Create(TechniqueFilterKind(mKind), (CCreature*)owner, 3);
        if (!filter) {
            HANG();
        }
        filter->Collect(list, 0);
        delete filter;
        for (FilterListIter it(list); it.More(); it.Next()) {
            rate += V20(owner, (SCreature*)*it.mCur, flag);
        }
    }
    return rate;
}

int STechnique::V20(SCreature* owner, SCreature* target, bool flag) {
    return 0;
}
