// A creature on the client (alone and client): its construction, stats as
// shown, model, motions, effects, conditions and the host's messages about
// it. Placeholder names throughout.
// NONMATCHING: draft, in progress.
#include "game/CCreature.h"
#include "game/StateCC.h"
#include "game/Camera.h"
#include "game/main/CellArray.h"
#include "game/common.h"

// A field of the creature by offset (for the fields not yet named).
#define CF(T, off) (*(T*)((u8*)this + (off)))
#define PF(p, T, off) (*(T*)((u8*)(p) + (off)))

extern "C" {
extern u8 lbl_3_data_1B2B0[];  // Creature's vtable (Creature.cpp)
void fn_3_85308(CCreature* c, int type, int a, int b, const f32* facing); // Creature's init
void fn_3_3A19C(void* reaction, CCreature* owner); // a reaction's init
void fn_3_37E70(CreatureMover* mover);              // the mover's init
void fn_3_8BC4(NameLabel* label);                   // the name label's init
void fn_3_73700(FloatText* text);                   // the floating text's init
void* memcpy(void* dst, const void* src, u32 n);
void fn_3_29058(CCreature* c); // its motion buffer (CMyPlayer.cpp)
void fn_3_29108(CCreature* c); // its reflect buffer (CMyPlayer.cpp)
void fn_3_29200(CCreature* c);
void fn_3_290B8(CCreature* c);
u16 fn_800197F8(CellArray* table, void* object); // the object's index (main.dol)
void fn_3_2070C(CCreature* c);
void fn_3_21B78(CCreature* c, int frames);
u8 fn_3_85DF4(CCreature* c, int level, int oldExp, int exp); // the level for the experience
void fn_3_1FAE8(CCreature* c, int levels, int frame);
}
extern u8 lbl_3_data_8134[]; // CreatureMotionMachine's vtable
extern u8 lbl_3_bss_5C12C[]; // the shared balloon (placeholder)
extern u16 lbl_3_data_1B298; // the creature using it (0xFFFF: none)
void DropFrames(int frames);
int CountNonPlayers();
// The object table (main.dol unk_80019524; CMyPlayer.cpp defines it).
class ObjArray : public CellArray {
public:
    virtual void Init(void* mem, s32 cellSize, s32 count, int arg);
    virtual void Create(int heap, s32 cellSize, s32 count, int arg);
    virtual void Release();
    virtual void Free(int index);
};
extern ObjArray gObjectTable;

// The camera's creature slots (gCamera; main.dol).
class SlotTable65 {
public:
    void Add(void* item, int lo, int hi);
};

CCreature::CCreature(int id, int type, int a, int b, int c, int d, int e, int f) {
    *(void**)((u8*)this + 0x54) = lbl_3_data_1B2B0;
    for (int i = 2; i >= 0; i--) {
        (&mFlags21)[i] = 0;
    }
    fn_3_85308(this, type, a, b, (const f32*)c);
    fn_3_3A19C(&mReaction, this);
    fn_3_37E70(&mMover);
    fn_3_8BC4(&mLabel);
    fn_3_73700(&mFloatText);
    fn_3_3A19C(&mConditions, this);
    m364[0] = 0;
    mFlags36D = 0;
    CF(void*, 0x3A8) = lbl_3_data_8134;
    CF(int, 0x398) = 0;
    CF(int, 0x39C) = 0;
    CF(u8, 0x3B4) = 0;
    if (!(mFlags23 & 0x10)) {
        mFacing2E8 = *(const f32*)c;
    }
    memcpy(&mFlags21, &d, 3);
    mHp = e;
    mPower = f;
    mId = id;
    m369 = 0;
    CF(f32, 0x2F4) = 0.0f;
    mTurning = 0;
    m385 = 0;
    CF(s16, 0x33C) = 0;
    CF(s16, 0x334) = mHp;
    mPower338 = mPower;
    mConditionMax = GetMaxHp();
    mPowerMax33A = GetMaxPower();
    memcpy(&mConditions, &mReaction, 0x30);
    CF(int, 0x340) = mExp;
    CF(s16, 0x344) = 0;
    CF(u8, 0x346) = mLevel;
    CF(s16, 0x348) = 0;
    CF(s16, 0x34A) = 0;
    m36B = 0;
    m36C = 0;
    m24 = 0;
    for (u8 i = 0; i < 2; i++) {
        (&mHeldBy)[i] = 0xFFFF;
    }
    CF(u8, 0x368) = 0;
    CF(u8, 0x36A) = 0;
    CF(s16, 0x362) = 60;
    *(f32*)((u8*)GetBalloon() + 0x10) = -1.5f;
    mBeamNode = fn_800197F8(&gObjectTable, this);
    CF(s16, 0x394) = 0;
    CF(f32, 0x390) = 0.0f;
    CF(f32, 0x2F0) = 31.415928f;
    CF(f32, 0x2EC) = 31.415928f;
    if (mType & 0x10) {
        ((SlotTable65*)&gCamera)->Add(this, 0, 0x23);
    } else {
        ((SlotTable65*)&gCamera)->Add(this, 0x23, 0x41);
    }
    mHeight = 0.0f;
    fn_3_2070C(this);
    m364[1] = 0;
    mDodgeFree = 1;
    mTurnFree = 1;
    CF(u8, 0x387) = 0;
    CF(f32, 0x388) = 0.0f;
    CF(f32, 0x38C) = 0.0f;
    CF(int, 0x350) = 0;
    mReflect = 0;
    fn_3_29058(this);
    fn_3_29108(this);
}

// Creature's destructor (its vtable back in place).
extern "C" CCreature* fn_3_1F5F0(CCreature* c, s16 del) {
    if (c) {
        *(void**)((u8*)c + 0x54) = lbl_3_data_1B2B0;
        if (del > 0) {
            ::operator delete(c);
        }
    }
    return c;
}

CCreature::~CCreature() {
    if (!CF(s8, 0x3B4)) {
        while (true) {
        }
    }
}

// Deletes the creature.
extern "C" void fn_3_1F6C8(CCreature* c) {
    c->V90();
    delete c;
}

// The host's state for a new creature: expression, knockback and frames.
extern "C" void fn_3_1F720(CCreature* c, int anim, int expression, int knockback, f32 distance, f32 power, int frames) {
    c->mAnimOverride = anim;
    if (expression != -1) {
        c->SetExpression(expression, -1);
    }
    if (knockback) {
        c->Knockback(knockback, -1, distance, power);
    }
    DropFrames(frames);
    fn_3_21B78(c, frames);
}

// Leaving the world: the field reflect ends, the buffers are freed, the
// camera forgets it and the model goes.
void CCreature::V90() {
    EndFieldReflect();
    fn_3_29200(this);
    fn_3_290B8(this);
    void** slots = (void**)&gCamera;
    for (int i = 0x41, o = 0x104; i-- != 0; o -= 4) {
        if (*(CCreature**)((u8*)slots + o) == this) {
            *(CCreature**)((u8*)slots + o) = 0;
            break;
        }
    }
    if (mModel) {
        delete mModel;
        mModel = 0;
    }
    CF(u8, 0x3B4) = 1;
}

void* CCreature::operator new(unsigned long size) {
    if (CountNonPlayers() < 30) {
        return gObjectTable.Alloc(size);
    }
    return 0;
}

void CCreature::operator delete(void* p) {
    gObjectTable.Free(gObjectTable.IndexOf(p));
}

// The shared balloon while this creature uses it, else its own label.
Balloon* CCreature::GetBalloon() {
    if (lbl_3_data_1B298 == mId) {
        return (Balloon*)lbl_3_bss_5C12C;
    }
    return (Balloon*)&mLabel;
}

// The HP set, shown after frames (now if 0).
extern "C" void fn_3_1F928(CCreature* c, s16 hp, s16 frames) {
    if (PF(c, s16, 0x33C) > 0) {
        PF(c, s16, 0x334) = c->mHp;
    }
    c->SetHp(hp);
    PF(c, s16, 0x33C) = frames;
    if (PF(c, s16, 0x33C) == 0) {
        PF(c, s16, 0x334) = c->mHp;
    }
}

// The power set, shown after frames (now if 0).
extern "C" void fn_3_1F99C(CCreature* c, s16 power, s16 frames) {
    c->mPower = power;
    PF(c, s16, 0x33C) = frames;
    if (PF(c, s16, 0x33C) == 0) {
        c->mPower338 = c->mPower;
    }
}

// How hurt it looks: 0 above half HP, 2 at a fifth or less, else 1.
extern "C" int fn_3_1F9BC(CCreature* c) {
    s16 max = c->mConditionMax;
    s16 shown = PF(c, s16, 0x334);
    if (shown > max / 2) {
        return 0;
    }
    if (shown > max / 5) {
        return 1;
    }
    return 2;
}

// The experience set: the level follows (shown after frames + 3).
extern "C" void fn_3_1F9F8(CCreature* c, int exp, s16 frames) {
    s16 later = frames + 3;
    int old = c->mExp;
    c->mExp = exp;
    PF(c, s16, 0x344) = frames;
    u8 level = c->mLevel;
    u8 now = fn_3_85DF4(c, level, old, c->mExp);
    if (now != c->mLevel) {
        fn_3_1FAE8(c, now - c->mLevel, later);
    }
    if (c->mLevel != level) {
        PF(c, s16, 0x348) = later;
    }
}
