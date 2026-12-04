// A technique (feat or spell) on the host. Placeholder names.
// NONMATCHING: Execute (98.2%): the field info pointer gets r31, not r27
// (allocation order).
// Batch 57 tried: info declared after msg/result, declared up front,
// volatile, non-const, an int id local. A C harness does not reproduce the
// PhenomenonField/TechniqueMsg constructors.
#include "game/STechnique.h"
#include "game/TargetFilter.h"
#include "game/StateCC.h"
#include "game/main/mpsStream.h"

// Per field technique: the field and its strengths (CAbio.cpp, fn_3_C710;
// as in MotionStateCCFeatField.cpp). Placeholder names.
struct FieldInfo {
    /* 0x0 */ u8 mTechnique;
    /* 0x1 */ u8 mField;
    /* 0x2 */ s8 mArg1;
    /* 0x3 */ s8 mArg2;
    /* 0x4 */ int mMotion;
};
const FieldInfo* GetFieldInfo(int technique);

// The host's chunked sender (SManualMsgSender.cpp).
class SManualMsgSender : public ManualMsgSender {
public:
    virtual u8 BeginMsg(u16 id);
    virtual void EndMsg();
    virtual void WriteU16(u16 value);
    virtual void WriteU32(u32 value);
    virtual void WriteData(void* data, u32 size);
};
extern SManualMsgSender gSManualMsgSender;

void GiftPrepare(SCreature* owner); // alone 0xF526C (placeholder)

// Lays a field around the owner (the field condition).
STECHNIQUE_CLASS_E(STechniqueFeatField);

STechniqueFeatField::STechniqueFeatField(TechniqueParam& param) : STechnique(param) {}

void STechniqueFeatField::Execute(SCreature* owner, s16* time) {
    const FieldInfo* info = GetFieldInfo(mId);
    TechniqueMsg msg;
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    PhenomenonField field(info->mField, info->mArg1, info->mArg2);
    owner->Receive(&field, &result, owner);
    msg.Add(&result);
    Send(owner, &msg);
    *time = VariantB(info->mMotion, owner->unk2);
}

int TargetFlags(int id);

static inline u16 CountList(CCreature** list) {
    u16 n = 0;
    for (int i = 0; i < TargetFilter::kMax; i++) {
        if (list[i]) {
            n++;
        }
    }
    return n;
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

// A field phenomenon on c ended (SCreature.cpp): it strikes the creatures
// the field reaches once more.
void PhenomenonEnded(SCreature* c, SCreature* by, int arg, Phenomenon* p) {
    int flags = TargetFlags(arg);
    CCreature* list[TargetFilter::kMax];
    u8 field = c->mParams.mSlots[0xC];
    TargetFilter::Clear(list);
    switch (field) {
    case 0x13:
        if (by->mHp > 0) {
            TargetFilter::Add(list, (CCreature*)by);
        }
        break;
    case 0x14: {
        CCreature* near[TargetFilter::kMax];
        TargetFilter::Clear(near);
        TargetFilterNear filter((CCreature*)c, flags, 0);
        filter.Collect(near, 0);
        TargetFilter::PickRandom(list, near, 1);
        if (CountList(list) == 0 && c->mHp > 0) {
            TargetFilter::Add(list, (CCreature*)c);
        }
        break;
    }
    case 0x15: {
        TargetFilterNear filter((CCreature*)c, flags, 0);
        filter.Collect(list, 0);
        if (flags == 2 && c->mHp > 0) {
            TargetFilter::Add(list, (CCreature*)c);
        }
        break;
    }
    case 0x16: {
        TargetFilterView filter((CCreature*)c, flags, 0);
        filter.Collect(list, 0);
        if (flags == 2 && c->mHp > 0) {
            TargetFilter::Add(list, (CCreature*)c);
        }
        break;
    }
    default:
        HANG();
    }
    int n = CountList(list);
    u8 count = n > 30 ? 30 : n;
    u32 avg = c->mZone->PlayerAverage();
    if (count * 25 + 22 > avg - 0x400) {
        return;
    }
    u8 i = 0;
    TechniqueMsg msg;
    s16 power = (s16)p->mPower;
    FilterListIter it(list);
    for (; it.More(); it.Next(), i++) {
        if (i >= 30) {
            break;
        }
        SCreature* target = (SCreature*)*it.mCur;
        p->mPower = power + 30;
        p->mKind = field;
        if (target->GetStatus()->mState == 0x10) {
            GiftPrepare(target);
        }
        PhenomenonResult result;
        result.mFlags = 0;
        result.mDamageResult = 0;
        target->Receive(p, &result, by);
        msg.Add(&result);
    }
    s8 panic = 0;
    if (c->mParams.TryPanic()) {
        panic = 1;
    }
    if (arg == 0xF0 && c->mParams.mSlots[0xC] != 0x21) {
        c->mParams.Remove(0xC);
        panic = 1;
    }
    c->mZone->Touch();
    mpsStream* s = (mpsStream*)gSManualMsgSender.Begin(0x1BD);
    s->WriteS16(c->mId);
    s->WriteU8(arg);
    s->WriteS16(by->mId);
    s->WriteS8(panic);
    s->WriteU32(msg.mWriter.Size());
    s->WriteData(msg.mWriter.Begin(), msg.mWriter.Size());
    gSManualMsgSender.Send();
}

// Which creatures a technique's TargetFilter takes (TargetFilter mFlags).
// The technique's class index (bounds-checked). The volatile return type is a
// codegen fit found by decomp-permuter: it addresses the info table base first.
static inline volatile u32 TechniqueClassOf(int id) {
    if (id < 1 || id >= 0xFB) {
        HANG();
    }
    return gTechniqueInfo[id].mClass;
}

int TargetFlags(int id) {
    u16 f = gTechniqueClass[TechniqueClassOf(id)].mFlags;
    int flags = 0;
    if (f & 0x10) {
        flags |= 2;
    }
    if ((f & 0x20) || (f & 0x400)) {
        flags |= 4;
    }
    if (f & 0x80) {
        flags |= 8;
    }
    return flags;
}
