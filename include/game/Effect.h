#ifndef GAME_EFFECT_H
#define GAME_EFFECT_H

#include "types.h"

class CCreature;

// Global allocator taking a heap/arena ID (main.dol fn_80017D98).
void* operator new(u32 size, int heap);

// How an effect looks (0x14 bytes); usually copied from a file-static
// template and adjusted. Placeholder names.
struct EffectSpec {
    /* 0x00 */ int mId;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ f32 mScale;
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ u8 unkE;
    /* 0x0F */ u8 mVariant;
    /* 0x10 */ u16 unk10;
    /* 0x12 */ u16 unk12;
};

// A visual effect object (Effect.cpp). Data is declared before the virtuals
// so the vtable pointer lands at +0xC. mAlive is cleared when the effect
// could not start, and the creator then deletes it (DropIfDead).
class Effect {
public:
    /* 0x0 */ u8 unk0[0xA];
    /* 0xA */ s8 mAlive;
    /* 0xB */ u8 unkB;
    /* 0xC */ // vtable
    virtual ~Effect();
};

class EffectCCr : public Effect {
public:
    virtual ~EffectCCr();
};

// Shots and beams between two creatures (EffectCCr*.cpp).
class EffectCCrShot : public EffectCCr {
public:
    EffectCCrShot(const EffectSpec* spec, CCreature* from, CCreature* to, int a, int b);
    virtual ~EffectCCrShot();

    /* 0x10 */ u8 unk10[0x2C];
};

// A new effect and the spec it was made from. The spec's address goes to
// the effect's constructor, so the whole request stays in memory. Keep()
// deletes the effect at once if it could not start.
template <class T>
struct EffectRequest {
    T* mEffect;
    EffectSpec mSpec;

    EffectRequest(const EffectSpec& spec) : mSpec(spec) {}
    // For effects made as T(spec, from, to, a, b).
    void Start(CCreature* from, CCreature* to, int a, int b) {
        mEffect = new (4) T(&mSpec, from, to, a, b);
        Keep();
    }
    void Keep() {
        if (mEffect && !mEffect->mAlive) {
            delete mEffect;
            mEffect = 0;
        }
    }
};

template <class T>
inline void DropIfDead(T*& effect) {
    if (effect && !effect->mAlive) {
        delete effect;
        effect = 0;
    }
}

#endif
