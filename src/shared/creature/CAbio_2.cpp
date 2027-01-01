// Applying an action's targets on the client (alone and client; the
// splitter's unit name): each kind of target has a handler, run when the
// host's action reaches the frame. Placeholder names.
// Alone builds it as alone/CAbio (src/alone/CAbio.cpp includes this file):
// the same 57 functions after one host one, PhenomenonResult::Write.
#ifdef MODULE_ALONE
#include "alone/CAbio_2.h"
#endif
#include "game/StateCC.h"
#include "game/Effect.h"
#include "game/main/mpsStream.h"
#ifdef MODULE_ALONE
#include "game/ManualMsgSender.h"
#endif
#include "game/StateCCP.h"
#include "game/common.h"
#include "game/PhenomenonResults.h"

// The conditions each kind adds, with their effects.
struct ConditionKind {
    int mKind;
    int mCondition;
    int mEffect;
};
static const ConditionKind sConditionKinds[6] = {
    {0x1B, 0xD, 0xC5}, {0x1F, 0xD, 0xC6}, {0x1C, 0xE, 0xC9},
    {0x20, 0xE, 0xCA}, {0x1D, 0xF, 0xC7}, {0x21, 0xF, 0xC8},
};

// Each kind's data size.
static u8 sDataSizes[0x40] = {
    0x01, 0x01, 0x10, 0x10, 0x10, 0x10, 0x10, 0x01, 0x08, 0x08, 0x0C, 0x0A, 0x0C, 0x0C, 0x04, 0x02,
    0x08, 0x04, 0x08, 0x0C, 0x14, 0x08, 0x04, 0x08, 0x0C, 0x01, 0x01, 0x02, 0x02, 0x02, 0x06, 0x02,
    0x02, 0x02, 0x06, 0x01, 0x03, 0x02, 0x02, 0x14, 0x14, 0x10, 0x10, 0x10, 0x10, 0x0C, 0x02, 0x02,
    0x06, 0x05, 0x02, 0x01, 0x10, 0x01, 0x0C, 0x04, 0x14, 0x02, 0x01, 0x01, 0x0C, 0x0C, 0x01, 0x08,
};

#ifdef MODULE_ALONE
// What a phenomenon reports (Phenomenon.h; declared here to keep the host's
// headers out of this file). Alone only: the host writes it into its reply.
struct PhenomenonResult {
    /* 0x0 */ int mType;
    /* 0x4 */ u16 mCreatureId;
    /* 0x6 */ u8 mFlags;
    /* 0x7 */ u8 mDamageResult;
    /* 0x8 */ u8 mData[0x14];
    void Write(MsgWriter* writer);
};

void PhenomenonResult::Write(MsgWriter* writer) {
    u8* start = writer->mCur;
    ((mpsStream*)writer)->WriteU8(mType);
    ((mpsStream*)writer)->WriteS16(mCreatureId);
    ((mpsStream*)writer)->WriteU8(mFlags);
    ((mpsStream*)writer)->WriteU8(mDamageResult);
    ((mpsStream*)writer)->WriteData(mData, sDataSizes[mType]);
    if ((u32)(writer->mCur - start) > 0x19) {
        while (true) {
        }
    }
}
#endif

extern "C" {
void StreamReadU8s(mpsStream* s, void* out, u32 size); // reads bytes (main.dol)
int sprintf(char* buf, const char* format, ...);
void StartReflectEffects(u8 effect, CCreature* target, s16 frame); // (placeholder)
void ApplyKind01(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param);
void ApplyKind02(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param);
void ApplyKind05(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param);
void ApplyKind04(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param);
void ApplyKind06(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param);
void ApplyKind03(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param);
void ApplyKind08(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param);
void ApplyKind0A(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param);
void ApplyKind0B(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param);
void ApplyKind0C(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param);
void ApplyKind0D(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param);
void ApplyKind0E(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param);
void ApplyKind0F(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param);
void ApplyKind10(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param);
void ApplyKind11(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param);
void ApplyKind12(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param);
void ApplyKind13(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param);
void ApplyKind14(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param);
void ApplyKind19(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param);
void ApplyKind15(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param);
void ApplyKind16(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param);
void ApplyKind17(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param);
void ApplyKind24(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param);
void ApplyKind1B(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param);
void ApplyKind1E(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param);
void ApplyKind23(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param);
void ApplyKind25(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param);
void ApplyKind26(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param);
void ApplyKind27(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param);
void ApplyKind28(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param);
void ApplyKind29(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param);
void ApplyKind2A(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param);
void ApplyKind2E(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param);
void ApplyKind30(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param);
void ApplyKind31(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param);
void ApplyKind32(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param);
void ApplyKind33(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param);
void ApplyKind34(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param);
void ApplyKind36(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param);
void ApplyKind37(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param);
void ApplyKind3A(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param);
void ApplyKind3C(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param);
void ApplyKind3D(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param);
void ApplyKind3E(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param);
void ApplyKind3F(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param);
}
extern const char* const gMsgBoomerangMissed;
extern const int gMsgNoEffect; // (placeholder)
void PlaySoundAt(int sound, const Vec3& pos, u8 volume, s16 a);


void ActionTarget::Read(mpsStream* stream) {
    u8 kind;
    stream->ReadU8(&kind);
    mKind = kind;
    stream->ReadU16(&mId);
    stream->ReadU8(&mFlags);
    stream->ReadU8(&unk7);
    StreamReadU8s(stream, &mMove, sDataSizes[mKind]);
}

// What EffectParam(0x63, 0x21) sets, on an existing record.
static inline void InitCondition(EffectParam& e) {
    e.mId = 0x63;
    e.unk8 = 0xAE;
    e.unkC = 0;
    e.unk10 = 0;
    e.mReaction = 0x21;
    e.mReactionFlag = 0;
}

// The same two, with the frame set right after the kind.
static inline void InitCondition(EffectParam& e, s16 frame) {
    e.mId = 0x63;
    e.mDelay = frame;
    e.unk8 = 0xAE;
    e.unkC = 0;
    e.unk10 = 0;
    e.mReaction = 0x21;
    e.mReactionFlag = 0;
}

void ActionTarget::Apply(CCreature* actor, s16 frame, const ActionParam* param) {
    CCreature* target = FindCreature(mId);
    if (mFlags & 4) {
        return;
    }
    if (mFlags & 2) {
        EffectParam e;
        InitCondition(e, frame);
        e.unk8 = 0xAF;
        e.unkC = (int)"";
        target->StartEffect(&e);
    }
    if (mFlags & 1) {
        EffectParam e;
        e.mDelay = frame;
        e.mId = 0x64;
        e.unk8 = gMsgNoEffect;
        target->StartEffect(&e);
        return;
    }
    switch (mKind) {
    case 0x1:
        ApplyKind01(this, actor, frame, param);
        break;
    case 0x2:
        ApplyKind02(this, actor, frame, param);
        break;
    case 0x5:
        ApplyKind05(this, actor, frame, param);
        break;
    case 0x4:
        ApplyKind04(this, actor, frame, param);
        break;
    case 0x6:
        ApplyKind06(this, actor, frame, param);
        break;
    case 0x3:
        ApplyKind03(this, actor, frame, param);
        break;
    case 0x8:
    case 0x9:
        ApplyKind08(this, actor, frame, param);
        break;
    case 0xa:
        ApplyKind0A(this, actor, frame, param);
        break;
    case 0xb:
        ApplyKind0B(this, actor, frame, param);
        break;
    case 0xc:
        ApplyKind0C(this, actor, frame, param);
        break;
    case 0xd:
        ApplyKind0D(this, actor, frame, param);
        break;
    case 0xe:
        ApplyKind0E(this, actor, frame, param);
        break;
    case 0xf:
        ApplyKind0F(this, actor, frame, param);
        break;
    case 0x10:
        ApplyKind10(this, actor, frame, param);
        break;
    case 0x11:
        ApplyKind11(this, actor, frame, param);
        break;
    case 0x12:
        ApplyKind12(this, actor, frame, param);
        break;
    case 0x13:
        ApplyKind13(this, actor, frame, param);
        break;
    case 0x14:
        ApplyKind14(this, actor, frame, param);
        break;
    case 0x19:
    case 0x1a:
        ApplyKind19(this, actor, frame, param);
        break;
    case 0x15:
        ApplyKind15(this, actor, frame, param);
        break;
    case 0x16:
        ApplyKind16(this, actor, frame, param);
        break;
    case 0x17:
        ApplyKind17(this, actor, frame, param);
        break;
    case 0x24:
        ApplyKind24(this, actor, frame, param);
        break;
    case 0x1b:
    case 0x1c:
    case 0x1d:
    case 0x1f:
    case 0x20:
    case 0x21:
        ApplyKind1B(this, actor, frame, param);
        break;
    case 0x1e:
    case 0x22:
        ApplyKind1E(this, actor, frame, param);
        break;
    case 0x23:
        ApplyKind23(this, actor, frame, param);
        break;
    case 0x25:
        ApplyKind25(this, actor, frame, param);
        break;
    case 0x26:
        ApplyKind26(this, actor, frame, param);
        break;
    case 0x27:
        ApplyKind27(this, actor, frame, param);
        break;
    case 0x28:
        ApplyKind28(this, actor, frame, param);
        break;
    case 0x29:
        ApplyKind29(this, actor, frame, param);
        break;
    case 0x2a:
        ApplyKind2A(this, actor, frame, param);
        break;
    case 0x2e:
        ApplyKind2E(this, actor, frame, param);
        break;
    case 0x30:
        ApplyKind30(this, actor, frame, param);
        break;
    case 0x31:
        ApplyKind31(this, actor, frame, param);
        break;
    case 0x32:
        ApplyKind32(this, actor, frame, param);
        break;
    case 0x33:
        ApplyKind33(this, actor, frame, param);
        break;
    case 0x34:
        ApplyKind34(this, actor, frame, param);
        break;
    case 0x36:
        ApplyKind36(this, actor, frame, param);
        break;
    case 0x37:
        ApplyKind37(this, actor, frame, param);
        break;
    case 0x3a:
        ApplyKind3A(this, actor, frame, param);
        break;
    case 0x3c:
        ApplyKind3C(this, actor, frame, param);
        break;
    case 0x3d:
        ApplyKind3D(this, actor, frame, param);
        break;
    case 0x3e:
        ApplyKind3E(this, actor, frame, param);
        break;
    case 0x3f:
        ApplyKind3F(this, actor, frame, param);
        break;
    case 0x0: // (nothing to apply)
    case 0x2b:
    case 0x2f:
    case 0x35:
    case 0x39:
    case 0x3b:
        break;
    default: {
        char text[0x100];
        sprintf(text, "execute\x82\xaa\x91\xce\x89\x9e\x82\xb5\x82\xc8\x82\xa2Phenomenon\x82\xc5\x82\xb7\x81\x42_type:%d", mKind);
        while (true) {
        }
    }
    }
    StartReflectEffects(unk7, target, frame);
}

u8 ActionTarget::IsHit() {
    if ((unkA.mDamageFlags & 4) || (unkA.mDamageFlags & 0x10)) {
        return 1;
    }
    return 0;
}

// A boomerang that missed: says so and plays its sound.
void ActionTarget::Trigger(CCreature* actor) const {
    if (unkA.mDamageFlags & 4) {
        FloatText* ft = &actor->mFloatText;
        ft->ShowDefault(gMsgBoomerangMissed);
        PlaySoundAt(0x66, actor->GetPosition(), 100, 0);
    }
}

extern "C" {
void SetHpShown(CCreature* c, s16 a, s16 frame);                          // (CCreature.cpp)
void TakeHp(CCreature* c, CCreature* actor, int shown, s16 amount, s16 frame, int a); // takes the damage
void TakeElement(CCreature* c, int element, s16 frame);                     // the element's effect
}

// The damage figure's effect (kind 0x61), shown value and element filled in
// by the caller.
static inline void InitDamage(EffectParam& e, s16 frame) {
    e.mId = 0x61;
    e.mDelay = frame;
    e.unk8 = 0x9E;
    e.unkC = 0;
    e.unk10 = 0x21;
}

static inline void InitDamage(EffectParam& e) {
    e.mId = 0x61;
    e.unk8 = 0x9E;
    e.unkC = 0;
    e.unk10 = 0x21;
}

// The damage taken: the creature takes it, and its element shows.
static inline void TakeDamage(ActionTarget* t, CCreature* target, CCreature* actor, s16 frame) {
    TakeHp(target, actor, t->unkA.mDamage, (s16)t->unkA.mHp, frame, 1);
    if (t->unkA.mCondition != 0x21) {
        TakeElement(target, t->unkA.mCondition, frame);
    }
}

// Kind 1: a creature knocked down (the 0x33 technique also shows its effect).
static inline void StartBound(CCreature* target, s16 frame) {
    EffectParam e;
    e.mDelay = frame;
    InitCondition(e);
    e.unk8 = 0xD8;
    target->StartEffect(&e);
    SetHpShown(target, 0, frame + 20);
}

static inline void StartUnbound(CCreature* target, s16 frame) {
    EffectParam e;
    e.mDelay = frame;
    e.mId = 0x64;
    e.unk8 = gMsgNoEffect;
    target->StartEffect(&e);
}

// The down flag is a signed byte at 0x8 (TD comes later in this file).
extern "C" void ApplyKind01(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param) {
    CCreature* target = FindCreature(t->mId);
    if (param->a == 2 && param->b == 0x33) {
        if (*(s8*)((u8*)t + 8)) {
            StartBound(target, frame);
        } else {
            StartUnbound(target, frame);
        }
    } else if (*(s8*)((u8*)t + 8)) {
        SetHpShown(target, 0, frame);
    }
}

// Turns the target to face the actor, unless it is locked.
static inline void FaceActor(CCreature* target, CCreature* actor) {
    const Vec2* to = &actor->mPos;
    u8 moved = target->mPos.x != to->x || target->mPos.y != to->y;
    if (moved) {
        f32 angle;
        fn_800087E0(&angle, &target->mPos, to);
        if (!(((u8*)target)[0x23] & 0x10)) {
            target->mFacing = angle;
        }
    }
}

// The damage shown for a hit (or a miss, a dodge or a guard).
extern "C" void AbioDamageShown(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param) {
    CCreature* target = FindCreature(t->mId);
    u8 flags = t->unkA.mDamageFlags;
    int shown = t->unkA.mDamage;
    u32 missed = (flags >> 4) & 1;
    if (missed) {
        shown = -1;
    }
    if (flags & 1) {
        shown = -2;
    }
    EffectParam e;
    if (missed) {
        InitDamage(e);
        e.unk8 = 0xAB;
        e.unkC = shown;
        e.unk10 = t->unkA.mCondition;
        e.mDelay = frame;
    } else if (t->mFlags & 2) {
        InitDamage(e);
        e.unk8 = 0x9F;
        e.unkC = shown;
        e.unk10 = t->unkA.mCondition;
    } else if (flags & 2) {
        InitDamage(e);
        e.unkC = shown;
        e.unk10 = t->unkA.mCondition;
        if (t->unkA.mDamageFlags & 8) {
            if (actor) {
                FaceActor(target, actor);
            }
            e.unk8 = 0xAC;
        } else {
            switch (t->mKind) {
            case 2:
                e.unk8 = 0x9E;
                break;
            case 3:
                e.unk8 = 0xA7;
                break;
            case 6:
                e.unk8 = 0xA5;
                break;
            case 4:
                e.unk8 = 0xA6;
                break;
            case 5:
                e.unk8 = 0xA4;
                break;
            }
        }
    } else {
        if ((flags & 8) && actor) {
            FaceActor(target, actor);
        }
        e.mId = 0x62;
        f32 angle;
        AngleBetween(&angle, target, actor);
        e.mDelay = frame;
        *(f32*)&e.unk8 = angle;
    }
    e.mDelay = frame;
    target->StartEffect(&e);
    TakeDamage(t, target, actor, frame);
}

// Kind 2: a plain hit.
extern "C" void ApplyKind02(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param) {
    CCreature* target = FindCreature(t->mId);
    if (t->unkA.mType == 1) {
        AbioDamageShown(t, actor, frame, param);
        return;
    }
    int shown = t->unkA.mDamage;
    u32 hidden = t->unkA.mDamageFlags & 1;
    if (hidden) {
        shown = -2;
    }
    u8 show = 1;
    if (hidden && param->a == 5) {
        show = 0;
    }
    if (show) {
        EffectParam e;
        InitDamage(e);
        e.unk8 = 0x9E; // set again (the original stores it twice)
        e.unkC = shown;
        e.unk10 = t->unkA.mCondition;
        e.mDelay = frame;
        target->StartEffect(&e);
    }
    TakeDamage(t, target, actor, frame);
}

// Kind 5: a technique's hit, shown by the technique.
extern "C" void ApplyKind05(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param) {
    if (t->unkA.mType == 1) {
        AbioDamageShown(t, actor, frame, param);
        return;
    }
    int shown = t->unkA.mDamage;
    if (t->unkA.mDamageFlags & 1) {
        shown = -2;
    }
    int type = 0;
    switch (param->a) {
    case 1:
    case 3:
        switch (param->b) {
        case 0xBA:
        case 0xBD:
        case 0xBE:
        case 0xF2:
        case 0xF3:
            type = 1;
            break;
        case 0xBB:
            type = 2;
            break;
        case 0x97:
        case 0xBC:
            type = 3;
            break;
        case 0x83:
            type = 4;
            break;
        }
        break;
    }
    CCreature* target = FindCreature(t->mId);
    EffectParam e;
    if (type == 4) {
        e.mDelay = frame;
        e.mId = 0x69;
        e.unk8 = 0x9E;
        e.unkC = 0;
        e.unk10 = 0x21;
        e.unkC = shown;
        e.unk10 = t->unkA.mCondition;
        e.unk8 = 0xA0;
        *(f32*)((u8*)&e + 0x14) = 2.0f;
        *(f32*)((u8*)&e + 0x18) = 0.2f;
        *(s16*)((u8*)&e + 0x1C) = 30;
    } else {
        e.mDelay = frame;
        InitDamage(e);
        e.unkC = shown;
        e.unk10 = t->unkA.mCondition;
        switch (type) {
        case 0:
            e.unk8 = 0xA4;
            break;
        case 1:
            e.unk8 = 0xA1;
            break;
        case 2:
            e.unk8 = 0xA2;
            break;
        case 3:
            e.unk8 = 0xA3;
            break;
        case 5:
            e.unk8 = 0xAC;
            break;
        }
    }
    target->StartEffect(&e);
    TakeDamage(t, target, actor, frame);
}

// A field of the target's data, by offset from the target (placeholder for
// the union members not yet named).
#define TD(t, T, off) (*(T*)((u8*)(t) + (off)))

extern const int gMsgLifeDecreased; // (placeholder)

// Kinds 4 and 6: hits shown as 0xA6 and 0xA5.
static inline void ShowHit(ActionTarget* t, CCreature* target, CCreature* actor, s16 frame, int kind) {
    int shown = t->unkA.mDamage;
    if (t->unkA.mDamageFlags & 1) {
        shown = -2;
    }
    EffectParam e;
    InitDamage(e, frame);
    e.unk8 = kind;
    e.unkC = shown;
    e.unk10 = t->unkA.mCondition;
    target->StartEffect(&e);
    TakeDamage(t, target, actor, frame);
}

extern "C" void ApplyKind04(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param) {
    CCreature* target = FindCreature(t->mId);
    if (t->unkA.mType == 1) {
        AbioDamageShown(t, actor, frame, param);
        return;
    }
    ShowHit(t, target, actor, frame, 0xA6);
}

extern "C" void ApplyKind06(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param) {
    CCreature* target = FindCreature(t->mId);
    if (t->unkA.mType == 1) {
        AbioDamageShown(t, actor, frame, param);
        return;
    }
    ShowHit(t, target, actor, frame, 0xA5);
}

// Kind 3: a hit (0xA8 for techniques 0xB5-0xB9).
extern "C" void ApplyKind03(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param) {
    CCreature* target = FindCreature(t->mId);
    if (t->unkA.mType == 1) {
        AbioDamageShown(t, actor, frame, param);
        return;
    }
    int shown = t->unkA.mDamage;
    if (t->unkA.mDamageFlags & 1) {
        shown = -2;
    }
    EffectParam e;
    InitDamage(e, frame);
    e.unkC = shown;
    e.unk10 = t->unkA.mCondition;
    e.unk8 = 0xA7;
    switch (param->a) {
    case 1:
    case 3:
        switch (param->b) {
        case 0xB5:
        case 0xB6:
        case 0xB7:
        case 0xB8:
        case 0xB9:
            e.unk8 = 0xA8;
            break;
        }
        break;
    }
    target->StartEffect(&e);
    TakeDamage(t, target, actor, frame);
}

// Kinds 8 and 9: a creature drained (0xC4).
extern "C" void ApplyKind08(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param) {
    CCreature* target = FindCreature(t->mId);
    EffectParam e(0x63, 0x21);
    if (TD(t, s8, 0xE)) {
        e.unkC = gMsgLifeDecreased;
        e.unk10 = TD(t, int, 0x8);
        TakeHp(target, actor, TD(t, int, 0x8), TD(t, s16, 0xC), frame, 1);
    } else {
        e.unkC = gMsgNoEffect;
    }
    e.mDelay = frame;
    e.unk8 = 0xC4;
    target->StartEffect(&e);
}

// Kind 0xA: a creature drained by another, which gains.
extern "C" void ApplyKind0A(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param) {
    CCreature* target = FindCreature(t->mId);
    AbsorbResult& r = *(AbsorbResult*)t;
    EffectParam e(0x63, 0x21);
    if (r.mSuccess) {
        e.unk8 = 0xC4;
        e.unkC = gMsgLifeDecreased;
        e.unk10 = r.mAmount;
        TakeHp(target, actor, r.mAmount, r.mTargetValue, frame, 1);
        SetHpShown(FindCreature(r.mSourceId), r.mSourceValue, frame);
    } else {
        e.unk8 = 0xDF;
        e.unkC = gMsgNoEffect;
    }
    e.mDelay = frame;
    target->StartEffect(&e);
}

// Up, down or level.
static inline void SetCompareKind(EffectParam& e, const s16& a, const s16& b) {
    if (a > b) {
        e.unk8 = 0xD5;
    } else if (a < b) {
        e.unk8 = 0xD6;
    } else {
        e.unk8 = 0xD7;
    }
}

// Kind 0xB: two creatures' values swapped.
extern "C" void ApplyKind0B(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param) {
    CCreature* target = FindCreature(t->mId);
    ExchangeLifeResult& r = *(ExchangeLifeResult*)t;
    EffectParam e(0x63, 0x21);
    SetCompareKind(e, r.mTargetHp, r.mOldTargetHp);
    e.mDelay = frame;
    e.unkC = (int)"\x83\x89\x83\x43\x83\x74\x82\xaa \x82\xa2\x82\xea\x82\xa9\x82\xed\x82\xc1\x82\xbd\x81\x49";
    target->StartEffect(&e);
    SetHpShown(target, r.mTargetHp, frame);
    target = FindCreature(r.mSourceId);
    SetCompareKind(e, r.mSourceHp, r.mOldSourceHp);
    target->StartEffect(&e);
    SetHpShown(target, r.mSourceHp, frame);
}

extern const int gMsgPowDecreased; // (placeholder)
extern const int gMsgWeaponRemoved;
extern const int gMsgShieldRemoved;
extern const int gMsgAccessoryRemoved;
extern const int gMsgLifeRecovered;
extern const int gMsgFullyRecovered;
extern "C" {
void SetPower__9CCreatureFs(CCreature* c, s16 value); // (placeholder)
}

// Kind 0xC: two creatures' stats exchanged.
extern "C" void ApplyKind0C(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param) {
    CCreature* target = FindCreature(t->mId);
    AbsorbResult& r = *(AbsorbResult*)t;
    CCreature* other = FindCreature(r.mSourceId);
    EffectParam e(0x63, 0x21);
    if (r.mSuccess) {
        e.unkC = gMsgPowDecreased;
        e.unk10 = r.mAmount;
        SetPower__9CCreatureFs(target, r.mTargetValue);
        SetPower__9CCreatureFs(other, r.mSourceValue);
        e.unk8 = 0xC0;
    } else {
        e.unkC = gMsgNoEffect;
    }
    e.mDelay = frame;
    target->StartEffect(&e);
}

extern "C" {
void SetMyPlayerMoneyDelayed(CMyPlayer* p, int amount, s16 delay); // sets the money (CMyPlayer_2.cpp)
void TakeOffItem(CMyPlayer* p, Item* item, s16 frames); // takes an item off (CMyPlayer_2.cpp)
CNetPlayer* ToNetPlayer(CCreature* c);                  // as a remote player (CNetPlayer.cpp)
void NetPlayerUnequip(CNetPlayer* p, int item, s16 frames);  // takes an item off (CNetPlayer.cpp)
}
CMyPlayer* ToMyPlayer(CControllablePlayer* player);


// Kind 0xD: money taken (0xB8; the local player's is set) or not (0xB9).
extern "C" void ApplyKind0D(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param) {
    CCreature* target = FindCreature(t->mId);
    StealMoneyResult& r = *(StealMoneyResult*)t;
    EffectParam e(0x63, 0x21);
    e.unkC = (int)"";
    if (r.mFailed == 0) {
        if (target->mType == 0x4011) {
            SetMyPlayerMoneyDelayed((CMyPlayer*)target, r.mTotalMoney, frame);
        }
        e.unk8 = 0xB8;
    } else {
        e.unk8 = 0xB9;
    }
    e.mDelay = frame;
    target->StartEffect(&e);
}

// Kind 0xE: 0xBA or 0xBB.
extern "C" void ApplyKind0E(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param) {
    CCreature* target = FindCreature(t->mId);
    StealItemResult& r = *(StealItemResult*)t;
    EffectParam e(0x63, 0x21);
    e.unkC = (int)"";
    if (r.mResult == 0) {
        e.unk8 = 0xBA;
    } else {
        e.unk8 = 0xBB;
    }
    e.mDelay = frame;
    target->StartEffect(&e);
}

// Kind 0xF: an equipped item knocked off (0xBC) or not (0xBD).
extern "C" void ApplyKind0F(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param) {
    CCreature* target = FindCreature(t->mId);
    DemilitarizeResult& r = *(DemilitarizeResult*)t;
    EffectParam e(0x63, 0x21);
    if (r.mFailed == 0) {
        switch (r.mSlot) {
        case 0:
            e.unkC = gMsgWeaponRemoved;
            break;
        case 1:
            e.unkC = gMsgShieldRemoved;
            break;
        case 2:
            e.unkC = gMsgAccessoryRemoved;
            break;
        }
        if (target->mType == 0x4011) {
            CMyPlayer* me = ToMyPlayer((CControllablePlayer*)target);
            Item* item = me->GetEquipped(r.mSlot);
            TakeOffItem(me, item, frame);
        } else if (target->mType == 0x4013) {
            CNetPlayer* other = ToNetPlayer(target);
            NetPlayerUnequip(other, ((u16*)((CCreature*)other)->GetWeapon())[r.mSlot], frame);
        } else {
            while (true) {
            }
        }
        e.unk8 = 0xBC;
    } else {
        e.unkC = (int)"";
        e.unk8 = 0xBD;
    }
    e.mDelay = frame;
    target->StartEffect(&e);
}

// A remote player's equipment (at +0x418).
CreatureWeapon* CNetPlayer::GetWeapon() {
    return (CreatureWeapon*)mEquips;
}

// Kind 0x10: healed (0xC1; 0xC2 for the 0x33 technique), or hurt when negative.
extern "C" void ApplyKind10(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param) {
    CCreature* target = FindCreature(t->mId);
    HealResult& r = *(HealResult*)t;
    int value = r.mAmount;
    EffectParam e;
    if (value >= 0) {
        InitCondition(e);
        e.mDelay = frame;
        e.unk8 = 0xC1;
        if (param->a == 1 && param->b == 0x33) {
            e.unk8 = 0xC2;
        }
        e.unkC = gMsgLifeRecovered;
        e.unk10 = r.mAmount;
        target->StartEffect(&e);
        SetHpShown(target, (s16)r.mTotal, frame);
    } else {
        InitDamage(e);
        e.unk8 = 0xAA;
        e.unkC = -value;
        e.mDelay = frame;
        target->StartEffect(&e);
        TakeHp(target, actor, -r.mAmount, (s16)r.mTotal, frame, 1);
    }
}

// Kind 0x11: HP fully restored (0xC3).
extern "C" void ApplyKind11(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param) {
    CCreature* target = FindCreature(t->mId);
    HealCompleteResult& r = *(HealCompleteResult*)t;
    EffectParam e(0x63, 0x21);
    e.mDelay = frame;
    e.unk8 = 0xC3;
    e.unkC = gMsgFullyRecovered;
    target->StartEffect(&e);
    SetHpShown(target, (s16)r.mTotal, frame);
}

extern const int gMsgReviveFailed; // (placeholders)
extern const int gMsgBurstingWithHealth;
extern const int gMsgPowRecovered;
extern const int gMsgPowLost;
extern const int gMsgExpGained;
extern const int gMsgExpLost;
extern const int gMsgExpLostBySword;
extern "C" {
void SetPowerShown(CCreature* c, s16 value, s16 frame); // (CCreature.cpp)
void SetExpShown(CCreature* c, int value, s16 frame); // (CCreature.cpp)
}

// Kind 0x12: HP and power restored.
extern "C" void ApplyKind12(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param) {
    CCreature* target = FindCreature(t->mId);
    HealCompleteResult& r = *(HealCompleteResult*)t;
    EffectParam e(0x63, 0x21);
    e.mDelay = frame;
    e.unk8 = 0xC3;
    e.unkC = gMsgBurstingWithHealth;
    target->StartEffect(&e);
    SetHpShown(target, (s16)r.mTotal, frame);
    SetPowerShown(target, (s16)r.mPower, frame);
}

// Kind 0x13: experience gained or lost.
extern "C" void ApplyKind13(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param) {
    CCreature* target = FindCreature(t->mId);
    AddExpResult& r = *(AddExpResult*)t;
    EffectParam e(0x63, 0x21);
    e.mDelay = frame;
    int value = r.mExp;
    if (value > 0) {
        if (param->a == 1 && param->b == 0x11) {
            e.unk8 = 0xB6;
            e.unkC = gMsgExpGained;
            e.unk10 = value;
        } else {
            e.unk8 = 0xB5;
            e.unkC = gMsgExpGained;
            e.unk10 = r.mExp;
        }
    } else if (value < 0) {
        if (param->a == 1 && param->b == 0x11) {
            e.unk8 = 0xDF;
            e.unkC = gMsgExpLost;
            e.unk10 = -value;
        } else if (param->a == 2 && param->b == 0x33) {
            e.unk8 = 0xDF;
            e.unkC = gMsgExpLostBySword;
            e.unk10 = -r.mExp;
        } else {
            e.unk8 = 0xDF;
            e.unkC = gMsgExpLost;
            e.unk10 = -r.mExp;
        }
    } else {
        return;
    }
    target->StartEffect(&e);
    SetExpShown(target, r.mTotalExp, frame);
    int later = (s16)frame + 3;
    SetHpShown(target, r.mHp, later);
    SetPowerShown(target, r.mPower, later);
}

// Kind 0x14: experience and money gained, with the new totals.
extern "C" void ApplyKind14(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param) {
    CCreature* target = FindCreature(t->mId);
    AddExpResult& r = *(AddExpResult*)t;
    EffectParam e;
    e.mId = 0x66;
    e.mDelay = frame;
    e.unk8 = r.mExp;
    e.unkC = r.mMoney;
    target->StartEffect(&e);
    SetExpShown(target, r.mTotalExp, frame);
    if (target->mType == 0x4011) {
        SetMyPlayerMoneyDelayed((CMyPlayer*)target, r.mTotalMoney, frame);
    }
    SetHpShown(target, r.mHp, frame + 3);
    SetPowerShown(target, r.mPower, frame);
}

// Kinds 0x19 and 0x1A: 0x6B, or 0xDF when it failed.
extern "C" void ApplyKind19(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param) {
    CCreature* target = FindCreature(t->mId);
    SuccessResult& r = *(SuccessResult*)t;
    EffectParam e;
    if (t->mKind == 0x1A || r.mSuccess) {
        e.mDelay = frame;
        e.mId = 0x6B;
    } else {
        e.Set(0x63, 0x21);
        e.unkC = gMsgReviveFailed;
        e.unk8 = 0xDF;
        e.mDelay = frame;
    }
    target->StartEffect(&e);
}

// Kind 0x15: power gained (0xBE; 0xBF for the 0x33 technique).
extern "C" void ApplyKind15(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param) {
    CCreature* target = FindCreature(t->mId);
    HealResult& r = *(HealResult*)t;
    EffectParam e(0x63, 0x21);
    e.mDelay = frame;
    e.unk8 = 0xBE;
    if (param->a == 1 && param->b == 0x33) {
        e.unk8 = 0xBF;
    }
    e.unkC = gMsgPowRecovered;
    e.unk10 = r.mAmount;
    target->StartEffect(&e);
    SetPowerShown(target, (s16)r.mTotal, frame);
}

// Kind 0x16: power set.
extern "C" void ApplyKind16(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param) {
    CCreature* target = FindCreature(t->mId);
    HealCompleteResult& r = *(HealCompleteResult*)t;
    EffectParam e(0x63, 0x21);
    e.mDelay = frame;
    e.unk8 = 0xBE;
    e.unkC = gMsgFullyRecovered;
    target->StartEffect(&e);
    SetPowerShown(target, (s16)r.mTotal, frame);
}

// Kind 0x17: power drained (0xC0; 0xDF for the 0x10 technique).
extern "C" void ApplyKind17(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param) {
    CCreature* target = FindCreature(t->mId);
    HealResult& r = *(HealResult*)t;
    EffectParam e(0x63, 0x21);
    e.mDelay = frame;
    e.unk8 = 0xC0;
    if (param->a == 1 && param->b == 0x10) {
        e.unk8 = 0xDF;
    }
    e.unkC = gMsgPowLost;
    e.unk10 = r.mAmount;
    target->StartEffect(&e);
    SetPowerShown(target, (s16)r.mTotal, frame);
}

extern const int gMsgDidNotBudge; // (placeholder)
extern "C" {
// The condition a kind adds, its effect, and its info (two bytes: the
// condition's value and the effect's argument). Later in this unit.
void FindAddedCondition(ActionTarget* t, int kind, int* condition, int* effect, const u8** info);
}
f32 NormalizeAngle(f32 angle);

// A condition's value, for conditions 0xD-0xF.
static inline void SetConditionValue(CCondition* r, const int& condition, int value) {
    int id = condition;
    if (id < 0xD || id > 0xF) {
        while (true) {
        }
    }
    r->mParams[id - 0xD] = value;
}

// Kinds 0x1B-0x1D and 0x1F-0x21: a condition added.
extern "C" void ApplyKind1B(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param) {
    CCreature* target = FindCreature(t->mId);
    int condition;
    int effect;
    const u8* info;
    FindAddedCondition(t, t->mKind, &condition, &effect, &info);
    EffectParam e(0x63, 0x21);
    e.mDelay = frame;
    if (actor == target && param->a == 1 && (param->b == 0xD || param->b == 0xE || param->b == 0xF)) {
        e.unk8 = 0xDF;
    } else {
        e.unk8 = effect;
    }
    e.mReaction = condition;
    e.mReactionFlag = (s8)info[1];
    e.unkC = 0;
    target->StartEffect(&e);
    CCondition* r = &target->mCondition;
    r->Add(condition);
    SetConditionValue(r, condition, info[0]);
}

// Kinds 0x1E and 0x22's data: each condition's value and its effect's argument.
struct ConditionsResult {
    /* 0x0 */ u8 unk0[8];
    /* 0x8 */ u8 mValues[3];
    /* 0xB */ s8 mArgs[3];
};

// Kinds 0x1E and 0x22: three conditions added, a frame apart.
extern "C" void ApplyKind1E(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param) {
    ConditionsResult& r = *(ConditionsResult*)t;
    CCondition* conditions;
    int first;
    CCreature* target = FindCreature(t->mId);
    int kindsA[3] = {0x1B, 0x1C, 0x1D};
    int kindsB[3] = {0x1F, 0x20, 0x21};
    first = frame;
    conditions = &target->mCondition;
    for (int i = 0; i < 3; i++) {
        int kind;
        switch (t->mKind) {
        case 0x1E:
            kind = kindsA[i];
            break;
        case 0x22:
            kind = kindsB[i];
            break;
        }
        int condition;
        int effect;
        FindAddedCondition(t, kind, &condition, &effect, 0);
        EffectParam e(0x63, 0x21);
        e.mDelay = first + i;
        e.unk8 = effect;
        e.mReaction = condition;
        e.mReactionFlag = r.mArgs[i];
        target->StartEffect(&e);
        conditions->Add(condition);
        SetConditionValue(conditions, condition, r.mValues[i]);
    }
}

// Kind 0x23: 0xD2 (must have succeeded).
extern "C" void ApplyKind23(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param) {
    SuccessResult& r = *(SuccessResult*)t;
    CCreature* target = FindCreature(t->mId);
    if (!r.mSuccess) {
        while (true) {
        }
    }
    EffectParam e;
    e.mId = 0x68;
    e.mDelay = frame;
    e.unk8 = 0xD2;
    target->StartEffect(&e);
}

// Kind 0x25: letters sealed (or none).
extern "C" void ApplyKind25(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param) {
    SealLettersResult& r = *(SealLettersResult*)t;
    CCreature* target = FindCreature(t->mId);
    EffectParam e;
    if (r.mSealed == 0) {
        e.mId = 0x64;
        e.unk8 = gMsgNoEffect;
    } else {
        InitCondition(e);
        e.unk8 = 0xAE;
        e.unkC = 0;
        e.mReaction = 9;
        TakeElement(target, 9, frame);
        target->mCondition.Seal(r.mSealed);
    }
    e.mDelay = frame;
    target->StartEffect(&e);
}

extern "C" void ApplyKind26(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param) {}

// A knockback's effect (kind 0x1D): where the creature is thrown to and the
// damage it takes. Placeholder names.
struct KnockEffect {
    /* 0x00 */ int mId;
    /* 0x04 */ s16 mDelay;
    /* 0x06 */ u8 unk6[2];
    /* 0x08 */ u8 mMoved;
    /* 0x0C */ f32 mX;
    /* 0x10 */ f32 mY;
    /* 0x14 */ f32 mAngle;
    /* 0x18 */ s16 mSteps;
    /* 0x1A */ u8 mHurt;
    /* 0x1C */ s16 mDamage;
    /* 0x1E */ u8 mElement;
    /* 0x20 */ s16 mFrame;
};

// Kind 0x27: knocked back (and hurt), dodged, or nothing.
extern "C" void ApplyKind27(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param) {
    CCreature* target = FindCreature(t->mId);
    KnockResult& r = *(KnockResult*)t;
    u8 flags = r.mFlags;
    EffectParam e;
    if (flags & 4) {
        e.mDelay = frame;
        InitDamage(e);
        e.unk8 = 0x9E;
        e.unkC = -2;
        e.mDelay = frame;
        target->StartEffect(&e);
        return;
    }
    u8 moved = flags & 1;
    u8 hurt = (flags >> 1) & 1;
    if (moved || hurt) {
        KnockEffect& k = *(KnockEffect*)&e;
        k.mDelay = 0;
        k.mId = 0x1D;
        k.mFrame = frame;
        k.mMoved = moved;
        if (moved) {
            k.mSteps = r.mSteps;
            k.mX = r.mPos.x;
            k.mY = r.mPos.y;
            u8 motion = r.mId;
            if (motion == 0x1E || (u8)(motion - 0xAB) <= 1 || motion == 0xAD) {
                k.mAngle = target->mFacing;
            } else {
                f32 angle;
                fn_800087E0(&angle, &target->mPos, &r.mPos);
                k.mAngle = NormalizeAngle(3.1415927f + angle);
            }
        }
        k.mHurt = hurt;
        if (hurt) {
            k.mDamage = r.mDamage;
            k.mElement = r.mCondition;
        }
        target->StartEffect(&e);
    } else if (r.mMoves) {
        e.mId = 0x64;
        e.mDelay = frame;
        if (r.mSteps == 0) {
            e.unk8 = gMsgNoEffect;
        } else {
            e.unk8 = gMsgDidNotBudge;
        }
        target->StartEffect(&e);
    }
    if (hurt) {
        TakeHp(target, actor, r.mDamage, r.mHp, frame, 1);
        if (r.mCondition != 0x21) {
            TakeElement(target, r.mCondition, frame);
        }
    }
}

extern const int gMsgTransformFailedHere; // (placeholder)

// Kind 0x28: a blow that knocks back (and hurts), dodged, or only shown.
extern "C" void ApplyKind28(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param) {
    CCreature* target = FindCreature(t->mId);
    BlowResult& r = *(BlowResult*)t;
    u8 flags = r.mDamageFlags;
    EffectParam e; // one block for every kind of effect
    if (flags & 1) {
        e.mDelay = frame;
        InitDamage(e);
        e.unk8 = 0x9E;
        e.unkC = -2;
        e.mDelay = frame;
        target->StartEffect(&e);
        return;
    }
    u8 result = r.mFlags;
    u8 moved = result & 1;
    u8 hurt = (result >> 1) & 1;
    if (flags & 2) {
        if ((flags & 8) && actor) {
            FaceActor(target, actor);
        }
        KnockEffect& k = (KnockEffect&)e;
        k.mDelay = 0;
        k.mId = 0x1D;
        k.mFrame = frame;
        k.mMoved = moved;
        if (moved) {
            k.mSteps = r.mSteps;
            k.mX = r.mPos.x;
            k.mY = r.mPos.y;
            f32 angle;
            fn_800087E0(&angle, &target->mPos, &r.mPos);
            k.mAngle = NormalizeAngle(3.1415927f + angle);
        }
        k.mHurt = hurt;
        if (hurt) {
            k.mDamage = r.mDamage;
            k.mElement = r.mCondition;
        }
        target->StartEffect(&e);
    } else {
        if ((flags & 8) && actor) {
            FaceActor(target, actor);
        }
        e.mId = 0x62;
        f32 angle;
        AngleBetween(&angle, target, actor);
        e.mDelay = frame;
        *(f32*)&e.unk8 = angle;
        target->StartEffect(&e);
    }
    if (hurt) {
        TakeHp(target, actor, r.mDamage, r.mHp, frame, 1);
        if (r.mCondition != 0x21) {
            TakeElement(target, r.mCondition, frame);
        }
    }
}

// A move to a point's effect (kinds 0x1E, 0x1F). Placeholder names.
struct MoveEffect {
    /* 0x00 */ int mId;
    /* 0x04 */ s16 mDelay;
    /* 0x08 */ f32 mPos[3];
    /* 0x14 */ s16 mFrame;
};

// Kind 0x29: moved to a point, or blocked (1, 2).
extern "C" void ApplyKind29(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param) {
    CCreature* target = FindCreature(t->mId);
    MoveResult& r = *(MoveResult*)t;
    u32 result = r.mReason;
    EffectParam e;
    if (result == 0) {
        ((MoveEffect*)&e)->mDelay = 0;
        ((MoveEffect*)&e)->mId = 0x1E;
        ((MoveEffect*)&e)->mPos[0] = r.mPos.x;
        ((MoveEffect*)&e)->mPos[1] = r.mPos.y;
        ((MoveEffect*)&e)->mPos[2] = r.mFacing;
        ((MoveEffect*)&e)->mFrame = frame;
    } else {
        e.mDelay = frame;
        e.mId = 0x64;
        switch (result) {
        default:
            while (true) {
            }
        case 1:
            e.unk8 = gMsgNoEffect;
            break;
        case 2:
            e.unk8 = gMsgDidNotBudge;
            break;
        }
    }
    target->StartEffect(&e);
}

// Kind 0x2A: moved to a point (0x1F), unless blocked.
extern "C" void ApplyKind2A(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param) {
    CCreature* target = FindCreature(t->mId);
    MoveResult& r = *(MoveResult*)t;
    EffectParam e;
    if (r.mFailed == 0) {
        ((MoveEffect*)&e)->mDelay = 0;
        ((MoveEffect*)&e)->mId = 0x1F;
        ((MoveEffect*)&e)->mPos[0] = r.mPos.x;
        ((MoveEffect*)&e)->mPos[1] = r.mPos.y;
        ((MoveEffect*)&e)->mPos[2] = r.mFacing;
        ((MoveEffect*)&e)->mFrame = frame;
    } else {
        return;
    }
    target->StartEffect(&e);
}

// Kind 0x2E: an item taken in (0x67 with the item).
extern "C" void ApplyKind2E(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param) {
    ImbibeItemResult& r = *(ImbibeItemResult*)t;
    CCreature* target = FindCreature(t->mId);
    EffectParam e;
    e.mId = 0x67;
    *(u16*)&e.unk8 = r.mItem;
    e.mDelay = frame;
    target->StartEffect(&e);
}

// Kind 0x30: failed (0x64), or the actor gains a condition by item.
extern "C" void ApplyKind30(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param) {
    TransformResult& r = *(TransformResult*)t;
    if (r.mFailed) {
        CCreature* target = FindCreature(t->mId);
        EffectParam e;
        e.mDelay = frame;
        e.mId = 0x64;
        e.unk8 = gMsgTransformFailedHere;
        target->StartEffect(&e);
        return;
    }
    switch (r.mKind) {
    case 0x39:
    case 0x3A:
    case 0x3B:
        actor->mCondition.Add(0x10);
        break;
    case 0x3C:
    case 0x3E:
        actor->mCondition.Add(0x12);
        break;
    case 0x37:
    case 0x38:
    case 0x3D:
        actor->mCondition.Add(0x11);
        break;
    }
}

// Kind 0x31: the actor loses condition 0xB.
extern "C" void ApplyKind31(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param) {
    actor->mCondition.Remove(0xB);
}

extern const int gMsgGolemNotHere; // (placeholders)
extern const int gMsgGolemNotPlaced;
extern const int gMsgGolemNoMore;
extern const int gMsgDevilCursed;
extern const char* const gMsgItemTeleported;
extern const char* const gMsgItemTeleportFailed;

// A flag and a value (FlagAndValue).
struct FlagAndValue {
    u8 IsSet();
    void SetChecked(u16 value);
    u16 Get();
    void Set(u16 value);

    /* 0x0 */ s8 mFlag;
    /* 0x2 */ u16 mValue;
};

// Kind 0x32: the actor's element changes.
#pragma push
#pragma optimization_level 1
extern "C" void ApplyKind32(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param) {
    if ((int)((u8*)actor->GetStatus())[0xC] != 0x21) {
        actor->mCondition.Drop(((u8*)actor->GetStatus())[0xC]);
    }
    TakeElement(actor, t->mField.mKind, frame);
}
#pragma pop

SCreatureStatus* CCreature::GetStatus() {
    return (SCreatureStatus*)&mCondition;
}

extern "C" void ApplyKind33(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param) {}

// Kind 0x34: 0xCF at a point.
extern "C" void ApplyKind34(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param) {
    PlasmaDashResult& r = *(PlasmaDashResult*)t;
    CCreature* target = FindCreature(t->mId);
    if (!target) {
        while (true) {
        }
    }
    if (r.mSuccess) {
        EffectParam e;
        e.mId = 0x21;
        e.unk8 = 0xCF;
        *(f32*)&e.unkC = r.mFacing;
        *(f32*)&e.unk10 = r.mPos.x;
        *(f32*)((u8*)&e + 0x14) = r.mPos.y;
        e.mDelay = frame;
        target->StartEffect(&e);
    }
}

// Kind 0x36: one of three results.
extern "C" void ApplyKind36(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param) {
    GolemAceResult& r = *(GolemAceResult*)t;
    CCreature* target = FindCreature(t->mId);
    if (!target) {
        while (true) {
        }
    }
    u32 result = r.mResult;
    if (result != 0) {
        EffectParam e;
        e.mId = 0x63;
        e.mDelay = frame;
        e.unk8 = 0xAE;
        e.unkC = 0;
        e.unk10 = 0;
        e.mReaction = 0x21;
        e.mReactionFlag = 0;
        switch (result) {
        case 1:
            e.unkC = gMsgGolemNotHere;
            break;
        case 2:
            e.unkC = gMsgGolemNotPlaced;
            break;
        case 3:
            e.unkC = gMsgGolemNoMore;
            break;
        }
        target->StartEffect(&e);
    }
}

// Kind 0x37: 0xD0, and the creature's charge is set.
extern "C" void ApplyKind37(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param) {
    DevilCurseResult& r = *(DevilCurseResult*)t;
    CCreature* target = FindCreature(t->mId);
    if (!target) {
        while (true) {
        }
    }
    EffectParam e;
    InitCondition(e, frame);
    e.unk8 = 0xD0;
    e.unkC = gMsgDevilCursed;
    e.unk10 = r.mChance;
    target->StartEffect(&e);
    if (target->V88()) {
        target->V88()->SetChecked(r.mCurse);
    }
}

FlagAndValue* Creature::V88() {
    return 0;
}

// Kind 0x3A: a teleport's result shown over the actor.
extern "C" void ApplyKind3A(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param) {
    TeleTransportResult& r = *(TeleTransportResult*)t;
    switch (r.mResult) {
    case 1: {
        FloatText* ft = &actor->mFloatText;
        ft->ShowDefault(gMsgItemTeleported);
        break;
    }
    case 0:
    case 2: {
        FloatText* ft = &actor->mFloatText;
        ft->ShowDefault(gMsgItemTeleportFailed);
        break;
    }
    case 3: {
        FloatText* ft = &actor->mFloatText;
        ft->ShowDefault(gMsgItemTeleportFailed);
        break;
    }
    }
}

extern const char* const gMsgGolemSpellFailed; // (placeholders)
extern const int gMsgCourageWelledUp;
extern const int gMsgCourageReadied2;
extern const int gMsgCourageReadied3;
extern const int gMsgSwordFullOfCourage;
extern const int gMsgTremorEnd;
extern const int gMsgConfusionEnd;
extern const int gMsgSlowEnd;
extern const int gMsgBindEnd;
extern const int gMsgSleepEnd;
extern const int gMsgInvisibleEnd;
extern const int gMsgSeeInvisibleEnd;
extern const int gMsgNoEffectOnDeadlyPoison;
extern const int gMsgCanMoveFreely;
extern const int gMsgPoisonGone;
extern const int gMsgBarrierDispelled;
extern const int gMsgAllConditionsCured;
extern const int gMsgCureNoEffect;
extern const int gMsgBecameVisible;
extern const int gMsgBarrierWeakened;
extern const char* const gMsgFieldReflectEnd;
extern "C" {
int ConditionResistedText(u8 condition, const ActionParam* param);     // (placeholder)
void ShowFieldReflectRaised(ActionTarget* t, CCreature* actor, s16 frame, int b);
}

// Kind 0x3F: a message over the actor (items 0xE5-0xED).
extern "C" void ApplyKind3F(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param) {
    int item = TD(t, u8, 0x8);
    switch (item) {
    case 0xE5:
    case 0xE6:
    case 0xE7:
    case 0xE8:
    case 0xE9:
    case 0xEA:
    case 0xEB:
    case 0xEC:
    case 0xED:
        if (TD(t, int, 0xC) == 0) {
            FloatText* ft = &actor->mFloatText;
            ft->ShowDefault(gMsgGolemSpellFailed);
        }
        break;
    default:
        while (true) {
        }
    }
}

extern "C" void ApplyKind3C(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param) {}

// Kind 0x3D: one of six results over the actor.
extern "C" void ApplyKind3D(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param) {
    u8 show = 0;
    EffectParam e;
    e.mId = 0x63;
    e.mDelay = frame;
    e.unk8 = 0xAE;
    e.unkC = 0;
    e.unk10 = 0;
    e.mReaction = 0x21;
    e.mReactionFlag = 0;
    e.unk8 = 0xDF;
    switch (TD(t, u8, 0x8)) {
    case 0:
    case 4:
        break;
    case 1:
        e.unkC = gMsgCourageWelledUp;
        show = 1;
        break;
    case 2:
        e.unkC = gMsgCourageReadied2;
        show = 1;
        break;
    case 3:
        e.unk8 = 0xD3;
        e.unkC = gMsgCourageReadied3;
        show = 1;
        break;
    case 5:
        e.unkC = gMsgSwordFullOfCourage;
        show = 1;
        break;
    case 6:
        SetPowerShown(actor, (s16)TD(t, int, 0x10), frame);
        e.unk8 = 0xBE;
        e.unkC = gMsgPowRecovered;
        e.unk10 = TD(t, int, 0xC);
        show = 1;
        break;
    }
    if (show) {
        actor->StartEffect(&e);
    }
}

// Kind 0x3E: the devil veil put on or taken off (a flag on the creature).
extern "C" void ApplyKind3E(ActionTarget* t, CCreature* target, s16 frame, const ActionParam* param) {
    SuccessResult& r = *(SuccessResult*)t;
    CCreature* c = FindCreature(t->mId);
    if (!c) {
        while (true) {
        }
    }
    EffectParam e;
    e.mDelay = frame;
    e.mId = 4;
    s8 on = r.mSuccess;
    *(s8*)&e.unk8 = on;
    if (on) {
        ((u8*)c)[0x23] |= 0x40;
    } else {
        ((u8*)c)[0x23] &= ~0x40;
    }
    c->StartEffect(&e);
}

// Kind 0x24: a field reflect raised, cured or failed.
extern "C" void ApplyKind24(ActionTarget* t, CCreature* actor, s16 frame, const ActionParam* param) {
    CCreature* const target = FindCreature(t->mId);
    int a = param->a;
    if (a == 4) {
        u32 b = param->b;
        if (b == 3 && !TD(t, s8, 0xA)) {
            ShowFieldReflectRaised(t, actor, frame, param->b);
            return;
        }
    }
    EffectParam e;
    e.mDelay = frame;
    e.mId = 0x63;
    e.unk8 = 0xAE;
    e.unkC = 0;
    e.unk10 = 0;
    e.mReaction = 0x21;
    e.mReactionFlag = 0;
    e.unk8 = 0xAE;
    u8 mode = TD(t, u8, 0x9);
    if (mode == 0 || mode == 1) {
        switch (TD(t, s8, 0xA)) {
        case 0:
            e.mReaction = TD(t, u8, 0x8);
            if (TD(t, u8, 0x8) == 5) {
                e.unk8 = 0xCC;
            }
            target->StartEffect(&e);
            TakeElement(target, TD(t, u8, 0x8), frame);
            break;
        case 1:
            e.mId = 0x64;
            e.unk8 = ConditionResistedText(TD(t, u8, 0x8), param);
            target->StartEffect(&e);
            break;
        case 2:
            e.mId = 0x64;
            e.unk8 = (int)target->mCondition.SlotText(TD(t, u8, 0x8));
            target->StartEffect(&e);
            break;
        }
    } else if (mode == 2 || mode == 3) {
        if (TD(t, s8, 0xA) == 1) {
            if (mode == 3) {
                if (TD(t, u8, 0x8) == 5) {
                    return;
                }
            }
            if (TD(t, u8, 0x8) == 0xC) {
                e.unk8 = gMsgNoEffectOnDeadlyPoison;
            } else {
                e.unk8 = gMsgCureNoEffect;
            }
            e.mId = 0x64;
            target->StartEffect(&e);
        } else {
            e.unk8 = 0xCB;
            u8 kind = TD(t, u8, 0x8);
            if (kind < 0x1B) {
                switch (kind) {
                case 0xB:
                case 0xC:
                    e.unkC = gMsgPoisonGone;
                    break;
                case 0:
                    e.unkC = gMsgTremorEnd;
                    break;
                case 1:
                    e.unkC = gMsgConfusionEnd;
                    break;
                case 2:
                    e.unkC = gMsgSlowEnd;
                    break;
                case 3:
                    e.unkC = gMsgBindEnd;
                    break;
                case 4:
                    e.unkC = gMsgSleepEnd;
                    break;
                case 5:
                    e.unk8 = 0xDF;
                    e.unkC = gMsgBecameVisible;
                    break;
                case 0x17:
                    e.unk8 = 0xDF;
                    e.unkC = gMsgSeeInvisibleEnd;
                    break;
                default:
                    while (true) {
                    }
                }
                target->StartEffect(&e);
                target->ShowFieldReflect(TD(t, u8, 0x8), frame);
            } else if (kind == 0x1E) {
                e.unkC = gMsgCanMoveFreely;
                target->StartEffect(&e);
                u8* elements = (u8*)&target->mCondition;
                if (elements[0] != 0x21) {
                    target->ShowFieldReflect(elements[0], frame);
                }
                if (elements[1] != 0x21) {
                    target->ShowFieldReflect(elements[1], frame);
                }
                if (elements[2] != 0x21) {
                    target->ShowFieldReflect(elements[2], frame);
                }
            } else if (kind == 0x20) {
                e.unkC = gMsgBarrierDispelled;
                target->StartEffect(&e);
                int element = ((u8*)target)[0x64];
                if (element == 0x21) {
                    while (true) {
                    }
                }
                target->ShowFieldReflect(element, frame);
            } else if (kind == 0x1C) {
                e.unkC = gMsgAllConditionsCured;
                target->StartEffect(&e);
                CCondition* conditions = (CCondition*)&target->mCondition;
                for (int i = 0; i < 0x1B; i++) {
                    if (i == ((u8*)conditions)[conditions->Find(i)]) {
                        target->ShowFieldReflect(i, frame);
                    }
                }
            } else if (kind == 0x1D) {
                e.unkC = gMsgAllConditionsCured;
                target->StartEffect(&e);
                int i;
                CCondition* conditions = (CCondition*)&target->mCondition;
                for (i = 0; i < 0x1B; i++) {
                    if (!conditions->IsPermanent(i)) {
                        if (i == ((u8*)conditions)[conditions->Find(i)]) {
                            target->ShowFieldReflect(i, frame);
                        }
                    }
                }
            }
        }
    }
}

// A field reflect's element raised (kind 4, technique 3).
extern "C" void ShowFieldReflectRaised(ActionTarget* t, CCreature* actor, s16 frame, int b) {
    CCreature* target = FindCreature(t->mId);
    switch (b) {
    case 3: {
        EffectParam e;
        e.unk8 = 0x9E;
        e.mId = 0x5E;
        e.unkC = 0x21;
        e.unk8 = 0xD1;
        e.unkC = TD(t, u8, 0x8);
        e.mDelay = frame;
        target->StartEffect(&e);
        TakeElement(target, TD(t, u8, 0x8), frame);
        break;
    }
    }
}

// After any target: a field reflect broken (1) and one ending (2, 4: shown).
static inline void StartReflect(CCreature* c, s16 frame) {
    EffectParam e;
    e.mDelay = frame;
    InitCondition(e);
    e.unkC = gMsgInvisibleEnd;
    e.unk8 = 0xDF;
    c->StartEffect(&e);
    c->ShowFieldReflect(5, frame);
}
static inline void StartFieldReflect(CCreature* c, s16 frame, u8 flags) {
    EffectParam e;
    e.mDelay = frame;
    InitCondition(e);
    int end = flags & 4;
    if (end) {
        e.unkC = (int)gMsgFieldReflectEnd;
    } else {
        e.unkC = gMsgBarrierWeakened;
    }
    switch (((u8*)c)[0x64]) {
    case 0x13:
        e.unk8 = 0xDB;
        break;
    case 0x14:
        e.unk8 = 0xDC;
        break;
    case 0x15:
        e.unk8 = 0xDD;
        break;
    case 0x16:
        e.unk8 = 0xDE;
        break;
    }
    c->StartEffect(&e);
    if (end) {
        c->ShowFieldReflect(((u8*)c)[0x64], frame);
    }
}

extern "C" void StartReflectEffects(u8 effect, CCreature* c, s16 frame) {
    u8 flags = effect;
    if (flags & 1) {
        StartReflect(c, frame);
    }
    if (flags & 2) {
        StartFieldReflect(c, frame, flags);
    }
}


extern "C" void FindAddedCondition(ActionTarget* t, int kind, int* condition, int* effect, const u8** info) {
    if (info) {
        *info = (const u8*)t + 8;
    }
    for (int i = 0; i < 6; i++) {
        if (kind == sConditionKinds[i].mKind) {
            *condition = sConditionKinds[i].mCondition;
            *effect = sConditionKinds[i].mEffect;
            return;
        }
    }
}
