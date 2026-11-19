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
    /* 0x7 */ u8 unk7;
    /* 0x8 */ int mValue;
    /* 0xC */ int mValueC;
};

// Something that happens to a creature on the host (Phenomenon*.cpp): a
// heal, damage, a stat change... Allocated from a cell pool of 0x3C-byte
// cells (Phenomenon.cpp). Data is declared before the virtuals so the vtable
// pointer lands at +0xC. Placeholder names.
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

    virtual int GetId() = 0;                     // slot 0x08
    virtual Phenomenon* Clone() const = 0;            // slot 0x0C
    virtual void Apply(PhenomenonResult* out);   // slot 0x10
    virtual int V14() { return 0; }              // slot 0x14; inline (weak copy in SCreature)
    virtual void ApplyAgain(PhenomenonResult* out); // slot 0x18
    virtual void ApplyQuiet(PhenomenonResult* out); // slot 0x1C
    virtual int V20() { return 0; }              // slot 0x20; inline (weak copy in SCreature)
};

class PhenomenonHealPowComplete : public Phenomenon {
public:
    virtual int GetId();
    virtual Phenomenon* Clone() const;
    virtual void Apply(PhenomenonResult* out);
};

#endif
