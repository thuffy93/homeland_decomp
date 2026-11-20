// SItem: the base of the items held by host creatures. Placeholder names.
// NONMATCHING: FinishSpecial (99.1%): the original zero-extends mNetId
// again before the shift (clrlslwi 16,2); no source form found yet.
#include "game/SCreature.h"
#include "game/STechnique.h"
#include "game/StateS.h"
#include "game/StateCC.h"
#include "game/TargetFilter.h"
#include "game/ManualMsgSender.h"
#include "game/main/mpsStream.h"

extern "C" u16 fn_800197F8(CellArray* pool, void* p); // the cell's ID (main.dol), placeholder

extern CellArray gIdObjects;              // the item pool (SItemManager.cpp)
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

void SetItemKnown(int id);       // SItemManager.cpp
int ItemPowerCost(int id);       // alone 0x1984 (Item.cpp; placeholder)
int TechniqueFilterKind(int id); // alone 0x1CEB8: the TargetFilter kind (placeholder)

// A script value (as in the script VM sources).
struct ScriptValue {
    ScriptValue() : mRaw(-1) {}
    int mRaw;
    static ScriptValue Make(int raw);
};
int ScriptRawOf(void* p);

static inline ScriptValue IntValue(int n) {
    return ScriptValue::Make((n << 2) | 1);
}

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

static inline int StateIdOf(SCreature* c) {
    return c->mActionStates.mCurrent ? c->mActionStates.mCurrent->GetId() : 0;
}

SItem::SItem(u8 kind, int id) : Item(id) {
    mNetId = fn_800197F8(&gIdObjects, this);
    *(s8*)&mKind = kind;
    mState = 0;
}

SItem::~SItem() {
    SetItemKnown(mId);
}

void* SItem::operator new(u32 size) {
    return gIdObjects.Alloc(size);
}

void SItem::operator delete(void* p) {
    CellArray* pool = &gIdObjects;
    pool->Free(pool->IndexOf(p));
}

bool SItem::Use(SCreature* user, int* arg, u16 target, s16* time) {
    HANG();
}

void SItem::UseAndSend(SCreature* user, int* arg, u16 target, int a) {
    TechniqueMsg msg;
    ApplyToTargets(user, arg, target, &msg);
    SendResult(user, target, &msg, a);
}

void SItem::ApplyToTargets(SCreature* user, int* arg, u16 target, TechniqueMsg* msg) {
    if (*arg == 0) {
        return;
    }
    if ((u32)(gTechniqueClass[*arg].mFlags & 3) == 1) {
        SCreature* t = user->mZone->Find(target);
        ApplyTo(user, t, msg);
        return;
    }
    CCreature* list[TargetFilter::kMax];
    TargetFilter::Clear(list);
    TargetFilter* filter = TargetFilter::Create(TechniqueFilterKind(*arg), (CCreature*)user, 3);
    if (!filter) {
        HANG();
    }
    filter->Collect(list, 0);
    delete filter;
    u8 count = 0;
    FilterListIter it(list);
    while (it.More()) {
        if (count >= 30) {
            break;
        }
        ApplyTo(user, (SCreature*)*it.mCur, msg);
        it.Next();
        count++;
    }
}

void SItem::ApplyTo(SCreature* user, SCreature* target, TechniqueMsg* msg) {
    user->OnTechniqueTarget(target);
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    Phenomenon* p = MakePhenomenon(user, target);
    if (p) {
        target->Receive(p, &result, user);
        delete p;
        msg->Add(&result);
    }
}

void SItem::SendResult(SCreature* user, u16 target, TechniqueMsg* msg, int a) {
    SendItemResult(user, a, target, (u16)mNetId, mId, msg);
}

Phenomenon* SItem::MakePhenomenon(SCreature* user, SCreature* target) {
    return 0;
}

u8 SItem::CanUseImpl(SCreature* user, u16 target, int* msg) {
    if ((int)mId == 0x79 || (int)mId == 0x78) {
        SCreature* t = user->mZone->Find(target);
        if (!t || StateIdOf(t) == 2) {
            return 0;
        }
    } else if ((int)mId == 0x98) {
        SCreature* t = user->mZone->Find(target);
        if (!t) {
            return 0;
        }
        if ((int)t->unk2 == 0x242) {
            return 1;
        }
        if (StateIdOf(t) == 2) {
            return 0;
        }
    } else if (target != 0xFFFF) {
        SCreature* t = (SCreature*)user->mZone->FindObject(target);
        if (!t || StateIdOf(t) == 2) {
            return 0;
        }
    }
    const s16 power = user->mPower;
    if ((s16)power < (s16)V20()) {
        *msg = 0;
        return 0;
    }
    return 1;
}

int SItem::V20() const {
    return ItemPowerCost(mId);
}

u8 SItem::Finish(SCreature* user, int arg) {
    return 0;
}

void SendItemResult(SCreature* user, int a, u16 target, u16 netId, int id, TechniqueMsg* msg) {
    user->mZone->Touch();
    mpsStream* s = (mpsStream*)gSManualMsgSender.Begin(0x1BE);
    s->WriteS16(user->mId);
    s->WriteU8(a);
    s->WriteS16(target);
    s->WriteS16(netId);
    s->WriteS16((u16)id);
    s->WriteS16(user->mPower);
    s->WriteU32(msg->mWriter.Size());
    s->WriteData(msg->mWriter.Begin(), msg->mWriter.Size());
    gSManualMsgSender.Send();
}

bool SItem::FinishSpecial(SCreature* user, u16 a, u16 b) {
    SAccountPlayer* player = AsAccountPlayer(user);
    if (!player) {
        return false;
    }
    if (!player->m4EC || player->mHp <= 0) {
        return false;
    }
    if (a != 0xFFFF) {
        if (player->mParams.mStatus[3] != 5 && player->mZone) {
            SCreature* t = player->mZone->Find(a);
            if (t && StateIdOf(t) != 2 && !t->CanGuard() && !t->V70() && t->mHp > 0 && !(t->mType & 0x20)) {
                if (t->mParams.mStatus[2] == 4) {
                    return false;
                }
                ScriptValue args[2];
                args[0] = IntValue(mNetId);
                args[1] = ScriptValue::Make(ScriptRawOf(player->ScriptSelf()));
                return t->StartScriptWith(player, "onItemNetIDUsed", 2, args) != 0;
            }
        }
    } else {
        ScriptValue args[2];
        args[0] = IntValue(mNetId);
        args[1] = IntValue(b == 0xFFFF ? -1 : b);
        return player->StartScript(player->ScriptSelf(), "onUseEventItemNetID", 2, args) != 0;
    }
    return false;
}

void SItem::V2C(SBackpack* bag) {}

void SItem::V30(SBackpack* bag) {}
