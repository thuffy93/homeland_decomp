#ifndef GAME_TARGETFILTER_H
#define GAME_TARGETFILTER_H

#include "game/CCreature.h"

void* operator new(u32 size, int heap);
struct Camera;

// Walks the creatures in an area (ObjectIters00B71C.cpp). Placeholder names.
struct CreatureIter {
    CreatureIter(Camera* area); // fn_3_BF88
    void Next();                // fn_3_BFC8: skips empty and inactive slots

    CCreature** mBegin;
    CCreature** mEnd;
    CCreature** mCur;
};

// The host modules (alone and server) skip host creatures in some states.
#if defined(MODULE_ALONE) || defined(MODULE_SERVER)
#define TARGETFILTER_HOST 1
#endif

#ifdef TARGETFILTER_HOST
// The host's creature state (SCreature+0x244) is ActionStateSCreature
// (StateS.h); its inline GetId gets a weak copy in TargetFilterNear.
#include "game/StateS.h"

inline CCreature* AsServerCreature(CCreature* c) {
    return (c->mType & 0x8000) ? c : 0;
}
inline int ServerStateId(CCreature* server) {
    ActionStateSCreature* state = *(ActionStateSCreature**)((u8*)server + 0x244);
    return state ? state->GetId() : 0;
}
#endif

inline CreatureIter AreaCreatures(Camera* area) {
    return CreatureIter(area);
}

// Extra test applied to each candidate (vtable slot 0x08). Placeholder.
class TargetPredicate {
public:
    virtual u8 Test(CCreature* creature) = 0;
};

// Picks the creatures an action may target (TargetFilter*.cpp; one class
// per rule). Create builds one by kind; Collect fills a 65-slot list.
// mFlags selects which creatures Accept lets through: 1 the owner,
// 2 the owner's friends, 4 the owner's side, 8 creature types 0x40/0x80,
// 0x10 kinds 0x257-0x259. Placeholder names.
class TargetFilter {
public:
    // List size: 65 creatures in client and server, 48 in alone.
#ifdef MODULE_ALONE
    enum { kMax = 48 };
#else
    enum { kMax = 65 };
#endif

    // Predicate classes some host units define (STechniqueSpellLightning).
    class ConditionObj;
    class ConditionObjNotBind;

    TargetFilter(CCreature* owner, int flags) {
        mOwner = owner;
        mFlags = flags;
    }
    static TargetFilter* Create(int kind, CCreature* owner, int heap);
#ifdef TARGETFILTER_HOST
    static void PickRandom(CCreature** out, CCreature** list, u32 count); // alone and server
#endif

    void FromList(CCreature** out, CCreature** list);
    void FromListInRange(CCreature** out, CCreature** list, f32 range);
    u8 Accept(CCreature* creature);

    static void Clear(CCreature** out) {
        for (int i = kMax; i-- > 0;) {
            out[i] = 0;
        }
    }
    static void Add(CCreature** out, CCreature* creature) {
        for (int i = 0; i < kMax; i++) {
            if (!out[i]) {
                out[i] = creature;
                return;
            }
        }
    }

    /* 0x0 */ CCreature* mOwner;
    /* 0x4 */ int mFlags;
    /* 0x8 */ // vtable
    virtual u8 Unk08() = 0;                                              // slot 0x08
    virtual void Collect(CCreature** out, TargetPredicate* predicate) = 0; // slot 0x0C
};

class TargetFilterBind : public TargetFilter {
public:
    TargetFilterBind(CCreature* owner);
    virtual u8 Unk08();
    virtual void Collect(CCreature** out, TargetPredicate* predicate);
};

class TargetFilterNear : public TargetFilter {
public:
    TargetFilterNear(CCreature* owner, int flags, int mode) : TargetFilter(owner, flags) { mMode = mode; }
    virtual u8 Unk08();
    virtual void Collect(CCreature** out, TargetPredicate* predicate);

    /* 0xC */ int mMode; // 0: alive, 1: ...
};

class TargetFilterView : public TargetFilter {
public:
    TargetFilterView(CCreature* owner, int flags, int mode) : TargetFilter(owner, flags) { mMode = mode; }
    virtual u8 Unk08();
    virtual void Collect(CCreature** out, TargetPredicate* predicate);

    /* 0xC */ int mMode;
};

class TargetFilterViewIW : public TargetFilter {
public:
    TargetFilterViewIW(CCreature* owner, int flags, int mode) : TargetFilter(owner, flags) { mMode = mode; }
    virtual u8 Unk08();
    virtual void Collect(CCreature** out, TargetPredicate* predicate);

    /* 0xC */ int mMode;
};

class TargetFilterZone : public TargetFilter {
public:
    TargetFilterZone(CCreature* owner, int flags, int mode) : TargetFilter(owner, flags) { mMode = mode; }
    virtual u8 Unk08();
    virtual void Collect(CCreature** out, TargetPredicate* predicate);

    /* 0xC */ int mMode;
};

class TargetFilterConnectable : public TargetFilter {
public:
    TargetFilterConnectable(CCreature* owner, int flags) : TargetFilter(owner, flags) {}
    virtual u8 Unk08();
    virtual void Collect(CCreature** out, TargetPredicate* predicate);
};

class TargetFilterConnectAll : public TargetFilter {
public:
    TargetFilterConnectAll(CCreature* owner, int flags) : TargetFilter(owner, flags) {}
    virtual u8 Unk08();
    virtual void Collect(CCreature** out, TargetPredicate* predicate);
};

class TargetFilterProvideExp : public TargetFilter {
public:
    TargetFilterProvideExp(CCreature* owner, int flags) : TargetFilter(owner, flags) {}
    virtual u8 Unk08();
    virtual void Collect(CCreature** out, TargetPredicate* predicate);
};

class TargetFilterGarlic : public TargetFilter {
public:
    TargetFilterGarlic(CCreature* owner);
    virtual u8 Unk08();
    virtual void Collect(CCreature** out, TargetPredicate* predicate);
};

#endif
