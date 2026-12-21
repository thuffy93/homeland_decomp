#ifndef GAME_STECHNIQUE_H
#define GAME_STECHNIQUE_H

#include "types.h"
#include "game/Phenomenon.h"
#include "game/ManualMsgSender.h"
#include "game/Random.h"

// The results of a technique, sent to the clients (built on the stack by
// STechnique::Broadcast). Placeholder names.
struct TechniqueMsg {
    TechniqueMsg() : mWriter(mData, 0x2EE) { mCount = 0; }

    // Adds a phenomenon result (at most 30).
    void Add(PhenomenonResult* result) {
        if (mCount < 30) {
            result->Write(&mWriter);
            mCount++;
        }
    }

    /* 0x000 */ u8 mData[0x2F0];
    /* 0x2F0 */ MsgWriter mWriter;
    /* 0x2FC */ u8 mCount;
};

// A feat or spell used by a host creature (STechnique*.cpp). Data is
// declared before the virtuals so the vtable pointer lands at +0xC.
// Placeholder names.
class Technique {};

// What a technique is created from (STechnique.cpp's factory). Placeholder
// names.
struct TechniqueParam {
    /* 0x0 */ int mId;
    /* 0x4 */ int mKind;
    /* 0x8 */ u16 mTarget;
    // A direction (STechniqueSpellPlasmaDash). It also makes the struct 0x10
    // bytes, which puts the RateX functions' 0x14-byte technique locals at
    // the original's 8-aligned stack slots.
    // Or a model (STechniqueFeatTransform).
    /* 0xC */ union {
        f32 mAngle;
        int mModel;
    };
};

class STechnique : public Technique {
public:
    STechnique(int id, int kind, u16 target);
    STechnique(TechniqueParam& param) {
        mKind = -1;
        mId = param.mId;
        if (param.mKind >= 0x1F) {
            HANG();
        }
        mKind = param.mKind;
        mTarget = param.mTarget;
    }

    // Sends the technique to the clients after applying it to its targets.
    void Broadcast(SCreature* owner);
    // Applies the technique to its targets (at most max results).
    void ApplyToTargets(SCreature* owner, TechniqueMsg* msg, u8 max); // fn_2_E8154
    u8 CanUseImpl(SCreature* owner, int arg, u8 flag);
    // How useful the technique would be now (the AI; placeholder).
    int RateImpl(SCreature* owner, bool flag); // fn_2_E85AC
    // Sends the message to the clients.
    void Send(SCreature* owner, TechniqueMsg* msg);
    // After Execute (StateSCreatureUseTechnique; alone 0xE8508, placeholder).
    void Started(SCreature* owner);
    u16 Target() const { return mTarget; } // a const getter: CanUseImpl loads it first

    /* 0x0 */ int mId;
    /* 0x4 */ int mKind; // < 0x1F
    /* 0x8 */ u16 mTarget;
    /* 0xC */ // vtable

    // What the technique does to one target.
    virtual void ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg); // slot 0x08
    virtual u8 CanUse(SCreature* owner, int arg) { return CanUseImpl(owner, arg, 0); } // slot 0x0C
    virtual void OnStart(SCreature* owner);                 // slot 0x10
    virtual void Execute(SCreature* owner, s16* time) = 0;  // slot 0x14
    virtual void V18(SCreature* owner) {}                   // slot 0x18
    virtual int V1C(SCreature* owner);                      // slot 0x1C
    // Whether the technique would affect the target (placeholder).
    virtual int V20(SCreature* owner, SCreature* target, bool flag); // slot 0x20
};

// Builds technique `id` in `buf` (STechnique.cpp's factory; placeholder).
STechnique* CreateTechnique(int id, int kind, u16 target, int arg, void* buf, int size);

// The size of the buffer a technique is built in (the largest technique).
#ifdef MODULE_SERVER
#define TECHNIQUE_BUF 0x5C
#else
#define TECHNIQUE_BUF 0x38
#endif

s16 VariantA(int id, int kind);
s16 VariantB(int id, int kind);

// Tells the owner's player why a technique failed (STechnique.cpp;
// placeholder name).
void SendTechniqueError(SCreature* owner, int reason); // fn_2_E83DC

// The ground under a creature (Creature_2.cpp; placeholder name).
u8 GroundType(CCreature* creature); // fn_2_1E4B0

// A creature's critical-hit chance (Creature_2.cpp; placeholder name).
u8 CriticalChance(CCreature* creature); // fn_2_1E06C

// The direct attacks (STechniqueFeatDirectAttack.cpp and its subclasses).
// Placeholder names.
class STechniqueFeatDirectAttack : public STechnique {
public:
    STechniqueFeatDirectAttack(TechniqueParam& param);
    virtual void Execute(SCreature* owner, s16* time);
    // The attack's phenomenon, motion and time.
    virtual PhenomenonDamage* MakeAttack(SCreature* owner, s16* motion, s16* time); // slot 0x24
    int Rate(SCreature* owner, bool flag);
};

// The multi-hit attacks (STechniqueFeatDirectAttackNTimes.cpp and its
// subclasses). Placeholder names.
class STechniqueFeatDirectAttackNTimes : public STechnique {
public:
    STechniqueFeatDirectAttackNTimes(TechniqueParam& param);
    virtual void Execute(SCreature* owner, s16* time);
    virtual int Count() = 0;                                       // slot 0x24: hits
    virtual PhenomenonDamage* MakeAttack(SCreature* owner, int hit) = 0; // slot 0x28
    virtual s16 Power(SCreature* owner) = 0;                       // slot 0x2C
    virtual s16 Motion(SCreature* owner, int hit) = 0;             // slot 0x30 (-1: none)
    int Rate(SCreature* owner, bool flag);
};

// The provide feats (STechniqueFeatProvide*.cpp): the owner gives some of a
// stat to the target. Placeholder names.
class STechniqueFeatProvide : public STechnique {
public:
    STechniqueFeatProvide(TechniqueParam& param);
    virtual void Execute(SCreature* owner, s16* time);
    virtual Phenomenon* MakeTake(int amount) = 0;                 // slot 0x24: taken from the owner
    virtual Phenomenon* MakeGive(int amount) = 0;                 // slot 0x28: given to the target
    virtual int Amount(SCreature* owner, SCreature* target) = 0;  // slot 0x2C
    virtual int Have(SCreature* owner) = 0;                       // slot 0x30
};

// Damage clamped to 0..999 (inlines on s16, as the attacks' code shows).
inline s16 MinS16(s16 a, s16 b) { return a < b ? a : b; }
inline s16 MaxS16(s16 a, s16 b) { return a > b ? a : b; }
inline s16 ClampDamage(s16 amount) { return MaxS16(MinS16(amount, 999), 0); }

// The ground-exploiting feats (STechniqueFeatExploitTo*.cpp): a phenomenon
// that depends on the ground under the owner. Placeholder names.
class STechniqueFeatExploit : public STechnique {
public:
    STechniqueFeatExploit(TechniqueParam& param);
    virtual void ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg);
    virtual void OnStart(SCreature* owner);
    virtual void Execute(SCreature* owner, s16* time);
    virtual Phenomenon* MakePhenomenon(SCreature* owner, int id) = 0; // slot 0x24
    virtual int Motion(SCreature* owner) = 0;                         // slot 0x28

    /* 0x10 */ u8 mError; // why CanUse failed (sent by OnStart)
};

// The ground under the owner (STechniqueFeatExploit.cpp).
u8 ExploitGround(SCreature* owner);

// The steal feats' chance: the owner's agility plus a random bonus. An
// inline taking u8/u16 parameters (written inline, the add's operands are
// swapped).
inline int StealChance(u8 agility, u16 bonus) { return agility + (f32)bonus; } // Variants114DA4.cpp (a motion length)

// A spell's damage: a base, a part scaled by the owner's mind (0-255) and a
// random spread, at least 0. An inline: its arguments are evaluated right to
// left, which gives the original's load order and registers
// (STechniqueSpellFire Power).
inline int SpellDamage(int base, u8 mind, int scale, int range, u8 middle) {
    int value = base + mind * scale / 0xFF + RandomRangeOrMiddle(&lbl_801ACAA4, -range, range, middle);
    return value & ~(value >> 31);
}

// Asks the target whether it would receive the phenomenon, then frees it.
// An inline (written out, the registers differ; STechniqueFeatBreath V20).
inline int WouldReceiveOnce(SCreature* target, SCreature* owner, int id, Phenomenon* p, u8 flag) {
    int result = target->WouldReceive(owner, id, p, flag ? 1 : 0);
    delete p;
    return result;
}

// The common leaf: a constructor passing its arguments on, ApplyTo and
// Execute.
#define STECHNIQUE_CLASS(T)                                                          \
    class T : public STechnique {                                                   \
    public:                                                                         \
        T(int id, int kind, u16 target);                                            \
        virtual void ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg); \
        virtual void Execute(SCreature* owner, s16* time);                          \
    }

// The common leaf built from a TechniqueParam.
#define STECHNIQUE_CLASS_P(T)                                                        \
    class T : public STechnique {                                                   \
    public:                                                                         \
        T(TechniqueParam& param);                                                   \
        virtual void ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg); \
        virtual void Execute(SCreature* owner, s16* time);                          \
    }

// A leaf that only overrides Execute and is built from a TechniqueParam.
// The parameter is a non-const reference: with const&, MWCC hoists its
// loads ahead of the prologue and member stores.
#define STECHNIQUE_CLASS_E(T)                              \
    class T : public STechnique {                          \
    public:                                                \
        T(TechniqueParam& param);                          \
        virtual void Execute(SCreature* owner, s16* time); \
    }

#endif
