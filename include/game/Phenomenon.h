#ifndef GAME_PHENOMENON_H
#define GAME_PHENOMENON_H

#include "types.h"
#include "game/SCreature.h"

// What a phenomenon reports about its target (filled by Apply). The layout
// past mFlags depends on the phenomenon. Placeholder names.
struct PhenomenonResult {
    /* 0x0 */ int mType; // the phenomenon's GetId
    /* 0x4 */ u16 mCreatureId;
    /* 0x6 */ u8 mFlags; // 1: no effect; 4: set by ApplyQuiet (placeholders)
    /* 0x7 */ u8 mDamageResult;
    /* 0x8 */ union {
        int mValue;
        u8 mSuccess;
    };
    /* 0xC */ int mValueC;
};

// Something that happens to a creature on the host (Phenomenon*.cpp): a
// heal, damage, a stat change... Allocated from a cell pool of 0x3C-byte
// cells (Phenomenon.cpp). Data is declared before the virtuals so the vtable
// pointer lands at +0xC. Clone is const (the copy loads are scheduled ahead
// of the stores). Placeholder names.
class Phenomenon {
public:
    Phenomenon(s16 power, u8 kind) : mPower(power), mKind(kind) {}

    static void InitPool();    // creates the cell pool
    static void ReleasePool(); // releases it
    static void* operator new(u32 size);
    static void operator delete(void* p);

    /* 0x0 */ SCreature* mTarget;
    /* 0x4 */ SCreature* mSource;
    /* 0x8 */ s16 mPower;
    /* 0xA */ u8 mKind;
    /* 0xC */ // vtable

    virtual int GetId() = 0;                        // slot 0x08
    virtual Phenomenon* Clone() const = 0;          // slot 0x0C
    virtual void Apply(PhenomenonResult* out);      // slot 0x10
    virtual int V14() { return 0; }                 // slot 0x14; inline (weak copy in SCreature)
    virtual void ApplyAgain(PhenomenonResult* out); // slot 0x18
    virtual void ApplyQuiet(PhenomenonResult* out); // slot 0x1C
    virtual int GetAmount(u8 clamp) { return 0; }   // slot 0x20; inline (weak copy in SCreature)
};

#define PHENOMENON_DECLARE()               \
    virtual int GetId();                   \
    virtual Phenomenon* Clone() const;     \
    virtual void Apply(PhenomenonResult* out)

// Defines GetId and Clone after Apply (their order in every unit).
#define PHENOMENON_DEFINE(T, id)           \
    int T::GetId() {                       \
        return id;                         \
    }                                      \
    Phenomenon* T::Clone() const {         \
        return new T(*this);               \
    }

class PhenomenonHealHpComplete : public Phenomenon {
public:
    PHENOMENON_DECLARE();
    /* 0x10 */ s8 mNoHarm; // heal even creatures that healing hurts (placeholder)
};

class PhenomenonHealHpPowComplete : public Phenomenon {
public:
    PHENOMENON_DECLARE();
};

class PhenomenonHealPowComplete : public Phenomenon {
public:
    PHENOMENON_DECLARE();
};

class PhenomenonRevival : public Phenomenon {
public:
    PHENOMENON_DECLARE();
    /* 0x10 */ s8 mChance; // percent
};

class PhenomenonRevivalAbsolute : public Phenomenon {
public:
    PHENOMENON_DECLARE();
};

class PhenomenonRevealForce : public Phenomenon {
public:
    PhenomenonRevealForce();
    PHENOMENON_DECLARE();
};

// A parameter (STR, AGI or INT) and how much it changed.
struct ParamResult {
    s8 mValue;
    s8 mDelta; // -0x80 for no change (Sub)
};

// Temporarily raises a parameter (13-15: STR, AGI, INT) of the target.
class PhenomenonTemporaryAddParam : public Phenomenon {
public:
    PhenomenonTemporaryAddParam(int amount, int time, int param);
    virtual int GetId();
    virtual void Apply(PhenomenonResult* out);
    virtual int GetAmount(u8 clamp);                       // up to 0x7F with clamp
    virtual ParamResult* ResultData(PhenomenonResult* out) = 0; // slot 0x24

    /* 0x10 */ int mAmount;
    /* 0x14 */ int mTime;
    /* 0x18 */ int mParam;
};

#define PHENOMENON_PARAM_CLASS(T, Base)                       \
    class T : public Base {                                   \
    public:                                                   \
        T(int amount, int time);                              \
        virtual int GetId();                                  \
        virtual Phenomenon* Clone() const;                    \
        virtual ParamResult* ResultData(PhenomenonResult* out); \
    }

PHENOMENON_PARAM_CLASS(PhenomenonTemporaryAddStr, PhenomenonTemporaryAddParam);
PHENOMENON_PARAM_CLASS(PhenomenonTemporaryAddAgi, PhenomenonTemporaryAddParam);
PHENOMENON_PARAM_CLASS(PhenomenonTemporaryAddInt, PhenomenonTemporaryAddParam);

// Temporarily lowers a parameter of the target.
class PhenomenonTemporarySubParam : public Phenomenon {
public:
    PhenomenonTemporarySubParam(int amount, int time, int param);
    virtual void Apply(PhenomenonResult* out);
    virtual int GetId();
    virtual int GetAmount(u8 clamp);
    virtual ParamResult* ResultData(PhenomenonResult* out) = 0; // slot 0x24

    /* 0x10 */ int mAmount;
    /* 0x14 */ int mTime;
    /* 0x18 */ int mParam;
};

PHENOMENON_PARAM_CLASS(PhenomenonTemporarySubStr, PhenomenonTemporarySubParam);
PHENOMENON_PARAM_CLASS(PhenomenonTemporarySubAgi, PhenomenonTemporarySubParam);
PHENOMENON_PARAM_CLASS(PhenomenonTemporarySubInt, PhenomenonTemporarySubParam);

// Defines a parameter phenomenon's constructor, GetId, Clone and ResultData.
#define PHENOMENON_PARAM_DEFINE(T, Base, param, id)            \
    T::T(int amount, int time) : Base(amount, time, param) {} \
    PHENOMENON_DEFINE(T, id)                                  \
    ParamResult* T::ResultData(PhenomenonResult* out) {       \
        return (ParamResult*)&out->mValue;                    \
    }

#endif
