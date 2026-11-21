// An abio (a non-player creature that isn't a monster; the splitter's unit
// name), its host messages, and CCreature's default virtuals (they live in
// this file). Placeholder names.
// NONMATCHING: draft. Alone builds it as alone/CAbio_2 (src/alone/CAbio_2.cpp),
// without most of the CCreature virtuals.
#ifdef MODULE_ALONE
#include "alone/CAbio_3.h"
#endif
#include "game/CCreature.h"
#include "game/StateCC.h"
#include "game/main/mpsStream.h"
#include "game/common.h"

#define PF(p, T, off) (*(T*)((u8*)(p) + (off)))

class CAbio : public CCreature {
public:
    CAbio(int id, int a, int b, int c, int d, int flags);
    virtual ~CAbio();
    virtual int VD0();
    virtual void VDC();

    /* 0x3B8 */ s8 mCharges; // hits left before it breaks (placeholder)
    /* 0x3B9 */ u8 mFlash;   // frames of the hit look (placeholder)
    /* 0x3BA */ u8 unk3BA[2];
};

extern "C" {
void fn_8002A3F8(int sound, const Vec3& pos, u8 volume, s16 a, u8 attenuate);
void fn_8001B56C(int n, char* out); // formats a count
int sprintf(char* buf, const char* format, ...);
void fn_3_20AD4(CCreature* c, const f32* angle);
CCreature* fn_3_22EC0(CCreature* c, int which);
extern const u32 gFloatTextColor;
}
void CreatureEffect(CCreature* c, int a, int b, int d, int e, int f, int g);
u32 ReadActionTargets(ActionTargetList* list, void* buf, u32 size);
extern const char* gItemNames[];
extern const char* gCitizenNames[];
extern const char* const lbl_3_rodata_26C04; // (placeholders)
extern const char* const lbl_3_rodata_26C08;
extern const char* const lbl_3_rodata_26C0C;
extern const char* const lbl_3_rodata_26C10;
extern const char* const lbl_3_rodata_26C14;
extern const char* const lbl_3_rodata_26C18;
extern const char* const lbl_3_rodata_26C1C;
extern const char* const lbl_3_rodata_26C20;
extern const char* const lbl_3_rodata_26C24;
extern const char* const lbl_3_rodata_26C28;
extern const char* const lbl_3_rodata_26C2C;
extern const char* const lbl_3_rodata_26C30;
extern const char* const lbl_3_rodata_26C34;
extern const char* const lbl_3_rodata_26C38;
extern const char* const lbl_3_rodata_26C3C;
extern const char* const lbl_3_rodata_26C40;
extern const char* const lbl_3_rodata_26C44;
extern const u32 lbl_3_rodata_367D8; // (placeholder colour)

CAbio::CAbio(int id, int a, int b, int c, int d, int flags) : CCreature(id, 0x4080, a, b, c, d, 999, 0) {
    u16 f = flags;
    if (f & 0x8000) {
        mType = 0x4081;
    }
    mModel = new AppearanceCNpc(this);
    InitModel(unk2, 0);
    if (mType == 0x4081) {
        mFlash = 0;
        mCharges = f & 0xF;
        if (f & 0x4000) {
            mCondition.Add(5);
        }
    }
    m30 = 1.0f;
}

// The look of a hit (3) or of its end (4).
extern "C" void fn_3_1952C(CAbio* c, int look) {
    switch (look) {
    case 3:
        c->mAnimOverride = 2;
        CreatureEffect(c, 3, 1, 0, 1, 0, 1);
        fn_8002A3F8(2, c->GetPosition(), 0x7F, 0, 1);
        break;
    case 4:
        c->mAnimOverride = 0xFF;
        CreatureEffect(c, 4, 1, 0, 1, 0, 1);
        break;
    default:
        while (true) {
        }
    }
}

// Hit: one charge less (it flashes while some are left).
extern "C" void fn_3_195E4(CAbio* c) {
    fn_3_1952C(c, 3);
    c->mCharges--;
    if (c->mCharges > 0) {
        c->mFlash = 30;
    }
}

void CAbio::VDC() {
    CCreature::VDC();
    if (mType == 0x4081 && mFlash != 0) {
        if (--mFlash == 0) {
            fn_3_1952C(this, 4);
        }
    }
    UpdateModel();
}

class MotionStateCCVanish : public MotionStateCCreature {
public:
    MotionStateCCVanish();
    u8 unk4[4];
};

// Broken: it vanishes.
extern "C" void fn_3_1969C(CAbio* c) {
    c->m4B = 1;
    c->mFlags22 |= 1;
    c->ChangeMotion(new (c) MotionStateCCVanish);
}

extern "C" void fn_3_196FC(CAbio* c) {
    FloatText* text = &c->mFloatText;
    text->ShowDefault(lbl_3_rodata_26C30);
}

// The host's answer to using an item on it.
extern "C" void fn_3_19748(CAbio* c, const u8* msg) {
    CCreature* user = FindCreature(*(const u16*)(msg + 2));
    char text[0x80];
    switch (msg[6]) {
    case 0:
        if (*(const u16*)(msg + 4)) {
            sprintf(text, lbl_3_rodata_26C04, gItemNames[*(const u16*)(msg + 4)]);
            { FloatText* ft = &user->mFloatText; ft->ShowDefault(text); }
        }
        fn_3_195E4(c);
        break;
    case 1:
        sprintf(text, lbl_3_rodata_26C08, gItemNames[*(const u16*)(msg + 4)]);
        { FloatText* ft = &user->mFloatText; ft->ShowColored(text, lbl_3_rodata_367D8); }
        fn_8002A3F8(0x11, user->GetPosition(), 100, 0, 1);
        break;
    case 2:
        { FloatText* ft = &c->mFloatText; ft->ShowDefault(lbl_3_rodata_26C30); }
        fn_3_195E4(c);
        break;
    }
}

extern "C" void fn_3_198C4(CAbio* c, const u8* msg) {
    if (((const s8*)msg)[4]) {
        { FloatText* ft = &c->mFloatText; ft->ShowDefault(lbl_3_rodata_26C0C); }
    } else {
        { FloatText* ft = &c->mFloatText; ft->ShowDefault(lbl_3_rodata_26C28); }
    }
    c->mCharges = 1;
    fn_3_195E4(c);
}

extern "C" void fn_3_1996C(CAbio* c, const u8* msg) {
    char count[0xC];
    fn_8001B56C(*(const u16*)(msg + 4), count);
    CCreature* user = FindCreature(*(const u16*)(msg + 2));
    char text[0x80];
    sprintf(text, lbl_3_rodata_26C2C, count);
    { FloatText* ft = &user->mFloatText; ft->ShowDefault(text); }
    fn_3_195E4(c);
}

extern "C" void fn_3_19BC4(ActionTarget* dst, const ActionTarget* src);

// A technique done on it: a word by kind, then (with one target) its effect.
extern "C" void fn_3_19A00(CAbio* c, mpsStream* s) {
    u16 id;
    s->ReadU16(&id);
    ActionTargetList targets;
    u8 kind;
    s->ReadU8(&kind);
    u32 size;
    s->ReadU32(&size);
    ReadActionTargets(&targets, s->mCur, size);
    if (targets.mCount > 1) {
        while (true) {
        }
    }
    const char* word = 0;
    if (kind >= 7 && kind <= 0xB) {
        word = lbl_3_rodata_26C10;
    } else {
        switch (kind) {
        case 3:
            word = lbl_3_rodata_26C14;
            break;
        case 4:
            word = lbl_3_rodata_26C18;
            break;
        case 5:
            word = lbl_3_rodata_26C1C;
            break;
        case 6:
            word = lbl_3_rodata_26C20;
            break;
        }
    }
    if (word) {
        { FloatText* ft = &c->mFloatText; ft->ShowDefault(word); }
    }
    if (targets.mCount == 1) {
        ActionParam param;
        param.a = 6;
        param.b = 0;
        ActionTarget target;
        fn_3_19BC4(&target, &targets[0]);
        target.Apply(c, 0, &param);
        fn_3_195E4(c);
    } else {
        { FloatText* ft = &c->mFloatText; ft->ShowDefault(lbl_3_rodata_26C24); }
    }
}

// ActionTarget's copy (each union member in turn).
struct ActionTargetBlock {
    u32 w[5];
};

// The original assigns every variant of the kind data's union in turn.
#define COPY(T, off) (*(T*)((u8*)dst + (off)) = *(const T*)((const u8*)src + (off)))
extern "C" void fn_3_19BC4(ActionTarget* dst, const ActionTarget* src) {
    COPY(u32, 0x0);
    COPY(u16, 0x4);
    COPY(u8, 0x6);
    COPY(u8, 0x7);
    *(ActionTargetBlock*)((u8*)dst + 0x8) = *(const ActionTargetBlock*)((const u8*)src + 0x8);
    COPY(f32, 0x8);
    COPY(f32, 0xc);
    COPY(s16, 0x10);
    COPY(s16, 0x12);
    COPY(s16, 0x14);
    COPY(u8, 0x16);
    COPY(u8, 0x17);
    COPY(u8, 0x18);
    COPY(u8, 0x19);
    COPY(u8, 0x1a);
    COPY(f32, 0x8);
    COPY(f32, 0xc);
    COPY(s16, 0x10);
    COPY(s16, 0x12);
    COPY(s16, 0x14);
    COPY(u8, 0x16);
    COPY(u8, 0x17);
    COPY(u8, 0x18);
    COPY(u8, 0x19);
    COPY(f32, 0x8);
    COPY(f32, 0xc);
    COPY(f32, 0x10);
    COPY(u8, 0x14);
    COPY(u8, 0x15);
    COPY(f32, 0x8);
    COPY(f32, 0xc);
    COPY(f32, 0x10);
    COPY(u8, 0x14);
    COPY(f32, 0x8);
    COPY(f32, 0xc);
    COPY(f32, 0x10);
    COPY(u8, 0x14);
    COPY(f32, 0x8);
    COPY(f32, 0xc);
    COPY(f32, 0x10);
    COPY(u8, 0x14);
    COPY(f32, 0x8);
    COPY(f32, 0xc);
    COPY(u8, 0x10);
    COPY(u8, 0x8);
    COPY(f32, 0xc);
    COPY(f32, 0x10);
    COPY(f32, 0x14);
    COPY(u8, 0x8);
    COPY(f32, 0xc);
    COPY(f32, 0x10);
    COPY(f32, 0x8);
    COPY(f32, 0xc);
    COPY(f32, 0x10);
    COPY(u32, 0x14);
    COPY(u16, 0x18);
    COPY(f32, 0x8);
    COPY(f32, 0xc);
    COPY(u8, 0x10);
}
#undef COPY

// Talked to: a balloon or a word.
extern "C" void fn_3_19DD4(CAbio* c, const u8* msg) {
    CCreature* other = FindCreature(*(const u16*)(msg + 2));
    char text[0x40];
    const char* words = text;
    switch (msg[4]) {
    case 0:
        switch (msg[5]) {
        case 1:
            words = lbl_3_rodata_26C38;
            break;
        case 2:
            words = lbl_3_rodata_26C3C;
            break;
        default:
            sprintf(text, lbl_3_rodata_26C34);
            break;
        }
        c->GetBalloon()->Set(words);
        break;
    case 1: {
        FloatText* t = &c->mFloatText;
        t->ShowDefault(lbl_3_rodata_26C40);
        break;
    }
    case 2: {
        FloatText* t = &other->mFloatText;
        t->ShowDefault(lbl_3_rodata_26C44);
        break;
    }
    default:
        while (true) {
        }
    }
}

// Put at a point, facing a way, and held there.
extern "C" void fn_3_19EE4(CAbio* c, const u8* msg) {
    c->mPos = *(const Vec2*)(msg + 4);
    fn_3_20AD4(c, (const f32*)(msg + 0xC));
    c->mFlags23 |= 8;
    c->mFlags22 |= 4;
}

CAbio::~CAbio() {
}

int CAbio::VD0() {
    return 1;
}

// CCreature's defaults.
void CCreature::SetStats(int a, int b, s16 c) {
}

int CCreature::V4C() {
    return (int)&mCondition;
}

u8 CCreature::VA0() {
    return 0;
}

BinderList CCreature::VA4(int flags) {
    return BinderList();
}

void CCreature::VB0(const Vec2* to) {
}

SlotArray3* CCreature::VB8() {
    return 0;
}

u8 CCreature::VC0() {
    return 0;
}

#ifndef MODULE_ALONE // these are in another unit in alone
u8 CCreature::V74() {
    return mHeldBy != 0xFFFF;
}

u8 CCreature::V78() {
    return mHolding != 0xFFFF;
}

#endif

CCreature* CCreature::Resolve(int which) {
    return fn_3_22EC0(this, which);
}

void CCreature::VC4(int which, u16 id) {
    (&mHeldBy)[(u8)which] = id;
}

#ifndef MODULE_ALONE // these are in another unit in alone
static inline const char* const& CitizenName(int kind) {
    if (kind == 0) {
        while (true) {
        }
    }
    if (kind >= 0x26C) {
        while (true) {
        }
    }
    return gCitizenNames[kind];
}

const char* CCreature::GetName() {
    return CitizenName(unk2);
}

int CCreature::V1C() {
    return 0;
}

int CCreature::V20() {
    return 0;
}

int CCreature::V24() {
    return 0;
}

int CCreature::V28() {
    return 0;
}

int CCreature::V2C() {
    return 0;
}

int CCreature::V30() {
    return 0;
}

int CCreature::V34() {
    return 0;
}

int CCreature::V38() {
    return 0;
}

int* CCreature::V40() {
    return 0;
}

int* CCreature::V3C() {
    return 0;
}

CreatureWeapon* CCreature::GetWeapon() {
    return 0;
}

static inline bool FlagSet(s8 flags, int mask) {
    bool set;
    if (flags & mask) {
        set = 1;
    } else {
        set = 0;
    }
    return set;
}

// Shown and free: not held in place, hidden or vanishing.
static inline bool IsFree(CCreature* c) {
    return !FlagSet(c->mFlags22, 4) && !FlagSet(c->mFlags21, 0x20) && !FlagSet(c->mFlags21, 0x40);
}

u8 CCreature::V5C() {
    return IsFree(this);
}

// Can be targeted: present, alive (or a corpse that can be, or bound), and free.
int CCreature::V60() {
    bool present = !m4B;
    if (present) {
        present = !(mHp == 0) || FlagSet(mFlags22, 2) || V74() || V78();
    }
    return present && IsFree(this);
}

u8 CCreature::V6C() {
    return 0;
}

u8 CCreature::V70() {
    return 0;
}

FlagAndValue* CCreature::V8C() {
    return 0;
}
#endif
