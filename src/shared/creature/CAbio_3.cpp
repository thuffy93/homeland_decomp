// An abio (a non-player creature that isn't a monster; the splitter's unit
// name), its host messages, and CCreature's default virtuals (they live in
// this file). Placeholder names.
// Alone builds it as alone/CAbio_2 (src/alone/CAbio_2.cpp), without most of
// the CCreature virtuals.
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
    CAbio(u16 id, int a, int b, int c, int d, u16 flags);
    virtual ~CAbio();
    virtual bool VD0() const;
    virtual void VDC();

    /* 0x3B8 */ s8 mCharges; // hits left before it breaks (placeholder)
    /* 0x3B9 */ u8 mFlash;   // frames of the hit look (placeholder)
    /* 0x3BA */ u8 unk3BA[2];
};

extern "C" {
void PlaySoundAtPosition(int sound, const Vec3& pos, u8 volume, s16 a, u8 attenuate);
void FormatFullWidthNumber(int n, char* out); // formats a count
int sprintf(char* buf, const char* format, ...);
void FaceAndLock(CCreature* c, const f32* angle);
CCreature* GetLinkedCreature(CCreature* c, int which);
extern const u32 gFloatTextColor;
}
void CreatureEffect(CCreature* c, int anim, u8 priority, int mode, bool hold, int arg, int speed);
u32 ReadActionTargets(ActionTargetList* list, void* buf, u32 size);
extern const char* gItemNames[];
extern const char* gCitizenNames[];
extern const char* const gMsgAbioItemTaken; // (placeholders)
extern const char* const gMsgAbioItemNoSpace;
extern const char* const gMsgMonsterJumpedOut;
extern const char* const gMsgTrapWasSet;
extern const char* const gMsgAbioRecoverLife;
extern const char* const gMsgAbioRecoverPow;
extern const char* const gMsgAbioCurePoison;
extern const char* const gMsgAbioCureAilments;
extern const char* const gMsgAbioDidNotWork;
extern const char* const gMsgNothingCameOut;
extern const char* const gMsgRatingRose;
extern const char* const gMsgAlreadyEmpty;
extern const char* const gMsgNotOpenNeedCount;
extern const char* const gMsgNotOpenNeedOne;
extern const char* const gMsgNotOpenNeedTwo;
extern const char* const gMsgTooWeakToOpen;
extern const char* const gMsgSomeoneElseOpening;
extern const u32 gFloatTextErrorColor; // (placeholder colour)

CAbio::CAbio(u16 id, int a, int b, int c, int d, u16 flags) : CCreature(id, 0x4080, a, b, c, d, 999, 0) {
    u16 f = flags;
    if (f & 0x8000) {
        mType = 0x4081;
    }
    mModel = new AppearanceCNpc(this);
    InitModel(mModelId, 0);
    if (mType == 0x4081) {
        mFlash = 0;
        mCharges = f & 0xF;
        if (f & 0x4000) {
            mCondition.Add(5);
        }
    }
    mBaseSpeed = 1.0f;
}

// The look of a hit (3) or of its end (4).
extern "C" void SetAbioHitLook(CAbio* c, int look) {
    switch (look) {
    case 3:
        c->mAnimOverride = 2;
        CreatureEffect(c, 3, 1, 0, 1, 0, 1);
        PlaySoundAtPosition(2, c->GetPosition(), 0x7F, 0, 1);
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
extern "C" void AbioOnHit(CAbio* c) {
    SetAbioHitLook(c, 3);
    c->mCharges--;
    if (c->mCharges > 0) {
        c->mFlash = 30;
    }
}

void CAbio::VDC() {
    CCreature::VDC();
    if (mType == 0x4081 && mFlash != 0) {
        if (--mFlash == 0) {
            SetAbioHitLook(this, 4);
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
extern "C" void PsOn_0270(CAbio* c) {
    c->mVanished = 1;
    c->mFlags22 |= 1;
    c->ChangeMotion(new (c) MotionStateCCVanish);
}

extern "C" void PsOn_0271(CAbio* c) {
    FloatText* text = &c->mFloatText;
    text->ShowDefault(gMsgAlreadyEmpty);
}

// The host's answer to using an item on it.
extern "C" void PsOn_0272(CAbio* c, const u8* msg) {
    CCreature* user = FindCreature(*(const u16*)(msg + 2));
    char text[0x80];
    switch (msg[6]) {
    case 0:
        if (*(const u16*)(msg + 4)) {
            sprintf(text, gMsgAbioItemTaken, gItemNames[*(const u16*)(msg + 4)]);
            { FloatText* ft = &user->mFloatText; ft->ShowDefault(text); }
        }
        AbioOnHit(c);
        break;
    case 1:
        sprintf(text, gMsgAbioItemNoSpace, gItemNames[*(const u16*)(msg + 4)]);
        { FloatText* ft = &user->mFloatText; ft->ShowColored(text, gFloatTextErrorColor); }
        PlaySoundAtPosition(0x11, user->GetPosition(), 100, 0, 1);
        break;
    case 2:
        { FloatText* ft = &c->mFloatText; ft->ShowDefault(gMsgAlreadyEmpty); }
        AbioOnHit(c);
        break;
    }
}

extern "C" void PsOn_0273(CAbio* c, const u8* msg) {
    if (((const s8*)msg)[4]) {
        { FloatText* ft = &c->mFloatText; ft->ShowDefault(gMsgMonsterJumpedOut); }
    } else {
        { FloatText* ft = &c->mFloatText; ft->ShowDefault(gMsgNothingCameOut); }
    }
    c->mCharges = 1;
    AbioOnHit(c);
}

extern "C" void PsOn_0274(CAbio* c, const u8* msg) {
    char count[0xC];
    FormatFullWidthNumber(*(const u16*)(msg + 4), count);
    CCreature* user = FindCreature(*(const u16*)(msg + 2));
    char text[0x80];
    sprintf(text, gMsgRatingRose, count);
    { FloatText* ft = &user->mFloatText; ft->ShowDefault(text); }
    AbioOnHit(c);
}

// (One block: declared one by one, the compiler emits PsOn_0275 last.)
extern "C" {
// A technique done on it: a word by kind, then (with one target) its effect.
void PsOn_0275(CAbio* c, mpsStream* s) {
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
        word = gMsgTrapWasSet;
    } else {
        switch (kind) {
        case 3:
            word = gMsgAbioRecoverLife;
            break;
        case 4:
            word = gMsgAbioRecoverPow;
            break;
        case 5:
            word = gMsgAbioCurePoison;
            break;
        case 6:
            word = gMsgAbioCureAilments;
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
        ActionTarget target(targets[0]);
        target.Apply(c, 0, &param);
        AbioOnHit(c);
    } else {
        { FloatText* ft = &c->mFloatText; ft->ShowDefault(gMsgAbioDidNotWork); }
    }
}

#undef COPY

// Talked to: a balloon or a word.
void PsOn_0276(CAbio* c, const u8* msg) {
    char text[0x40];
    const char* words = text;
    CCreature* other = FindCreature(*(const u16*)(msg + 2));
    CCreature* who;
    const char* shown;
    switch (msg[4]) {
    case 0:
        switch (msg[5]) {
        case 1:
            words = gMsgNotOpenNeedOne;
            break;
        case 2:
            words = gMsgNotOpenNeedTwo;
            break;
        default:
            sprintf(text, gMsgNotOpenNeedCount, msg[5]);
            break;
        }
        c->GetBalloon()->Set(words);
        return;
    case 1:
        who = c;
        shown = gMsgTooWeakToOpen;
        break;
    case 2:
        who = other;
        shown = gMsgSomeoneElseOpening;
        break;
    default:
        while (true) {
        }
    }
    FloatText* t = &who->mFloatText;
    t->ShowDefault(shown);
}

// Put at a point, facing a way, and held there.
void PsOn_0277(CAbio* c, const u8* msg) {
    c->mPos = *(const Vec2*)(msg + 4);
    FaceAndLock(c, (const f32*)(msg + 0xC));
    c->mFlags23 |= 8;
    c->mFlags22 |= 4;
}
}

CAbio::~CAbio() {
}

bool CAbio::VD0() const {
    return 1;
}

// CCreature's defaults.
void CCreature::SetStats(u8 a, u8 b, s16 c) {
}

SCondition* CCreature::V4C() const {
    return (SCondition*)&mCondition;
}

u8 CCreature::VA0() const {
    return 0;
}

BinderList CCreature::VA4(int flags) const {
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
bool CCreature::V74() const {
    return mHeldBy != 0xFFFF;
}

bool CCreature::V78() const {
    return mHolding != 0xFFFF;
}

#endif

CCreature* CCreature::V7C(int which) {
    return GetLinkedCreature(this, which);
}

void CCreature::VC4(int which, u16 id) {
    (&mHeldBy)[(u8)which] = id;
}

#ifndef MODULE_ALONE // these are in another unit in alone
static inline const char* CitizenName(int kind) {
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

#pragma push
#pragma scheduling off
#pragma push
#pragma optimization_level 0
const char* Creature::GetName() {
    return CitizenName(mModelId);
}
#pragma pop
#pragma pop

int Creature::GetHitBonus() {
    return 0;
}

int Creature::GetEvadeBonus() {
    return 0;
}

int Creature::V24() {
    return 0;
}

int Creature::V28() const {
    return 0;
}

int Creature::V2C() const {
    return 0;
}

int Creature::V30() {
    return 0;
}

int Creature::V34() {
    return 0;
}

int Creature::V38() {
    return 0;
}

const int* Creature::GetCharge() const {
    return 0;
}

int* Creature::GetCharge() {
    return 0;
}

CreatureWeapon* Creature::GetWeapon() {
    return 0;
}

#include "shared/creature/CreatureFlags.inc"

#pragma push
#pragma optimization_level 0
bool Creature::V5C() {
    CREATURE_V5C_BODY
}

#pragma push
#pragma scheduling off
bool Creature::V60() {
    CREATURE_V60_BODY
}
#pragma pop
#pragma pop

u8 Creature::CanGuard() const {
    return 0;
}

u8 Creature::V70() const {
    return 0;
}

FlagAndValue* Creature::V88() const {
    return 0;
}
#endif
