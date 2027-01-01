// Script builtins on the current creature's AI state (alone BrainScript1402A8,
// server BrainScript1402A8): its home point, relations to other creatures, flags
// and timers. Unnamed callees are reached by address through
// game/ScriptBuiltinCallees.h. Names are placeholders.
#include "types.h"
#include "game/ScriptBuiltinCallees.h"

// The player slots of a zone's creature list.
#ifdef MODULE_SERVER
#define PLAYER_MAX 0x23
#else
#define PLAYER_MAX 0x12
#endif

struct ScriptValue {
    ScriptValue() {}

    int mRaw;

    static ScriptValue Make(int raw);
};
struct ScriptObject;
ScriptObject* CheckScriptZero(ScriptValue* v);
void SetScriptSlot(ScriptObject* obj, int index, ScriptValue value);
void SetScriptElement(ScriptObject* obj, int index, ScriptValue value);
int ScriptRawOf(void* p);
void* WorldLookup(void* id);
int WorldKeyB(void* p);

class CCreature;
void* CurrentWorld13C();

// A creature's AI state (CreatureCallC7BAC).
struct Brain {
    /* 0x000 */ u8 unk0[0x23];
    /* 0x023 */ u8 mFlags23;
    /* 0x024 */ u8 unk24[4];
    /* 0x028 */ f32 mX;
    /* 0x02C */ f32 mZ;
    /* 0x030 */ u8 unk30[0x110 - 0x30];
    /* 0x110 */ void* mArea;
#ifdef MODULE_SERVER
    /* 0x114 */ u8 unk114[0x48F - 0x114 + 4];
#else
    /* 0x114 */ u8 unk114[0x48F - 0x114];
#endif
    /* 0x48F */ u8 mHasHome;
    /* 0x490 */ u8 unk490[8];
    /* 0x498 */ f32 mHomeX;
    /* 0x49C */ f32 mHomeZ;
    /* 0x4A0 */ u8 unk4A0[8];
    /* 0x4A8 */ int mOrder;
    /* 0x4AC */ s16 mOrderArg;
    /* 0x4AE */ u8 unk4AE[2];
    /* 0x4B0 */ u8 mOccupyOnFall;
    /* 0x4B1 */ u8 unk4B1[3];
    /* 0x4B4 */ f32 mCallRange;
};
Brain* CreatureCallC7BAC(CCreature* c);
u8 RelationC6550(void* p, const void* player);

struct CreatureIter {
    CreatureIter(void* area, int from, int count);
    void Next();

    void** mBegin;
    void** mEnd;
    void** mCur;
};

static inline Brain* CurrentBrain() {
    return CreatureCallC7BAC((CCreature*)CurrentWorld13C());
}

static inline Brain* CheckedBrain() {
    Brain* b = CurrentBrain();
    if (b == 0) {
        while (true) {
        }
    }
    return b;
}

void BrainSetHomeHere() {
    Brain* b = CurrentBrain();
    b->mHomeX = b->mX;
    b->mHomeZ = b->mZ;
    b->mHasHome = 1;
}

bool BrainC6D84(void* id) {
    CCreature* self = (CCreature*)CurrentWorld13C();
    Brain* b = CreatureCallC7BAC(self);
    return (u8)SBC_C6D84(b, WorldKeyB(WorldLookup(id)), 0) != 0;
}

int BrainC6FF4(void* id) {
    CCreature* self = (CCreature*)CurrentWorld13C();
    Brain* b = CreatureCallC7BAC(self);
    return SBC_C6FF4(b, WorldKeyB(WorldLookup(id)), 0);
}

int BrainC705C() {
    return SBC_C705C(CurrentBrain(), 0);
}

#pragma push
#pragma optimization_level 1
int BrainRelation(void* id) {
    Brain* b = CurrentBrain();
    return RelationC6550(b, (const void*)WorldKeyB(WorldLookup(id))) ? 1 : 0;
}
#pragma pop

static inline void SetCount(ScriptObject* obj, int n) {
    SetScriptSlot(obj, 0, ScriptValue::Make((n << 2) | 1));
}

void BrainRelatedCreatures(ScriptValue* list) {
    u8* c;
    ScriptObject* obj = CheckScriptZero(list);
    CCreature* self = (CCreature*)CurrentWorld13C();
    Brain* b = CreatureCallC7BAC(self);
    CreatureIter it = CreatureIter(b->mArea, 0, PLAYER_MAX);
    int n = 0;
    for (; it.mCur < it.mEnd; it.Next()) {
        c = (u8*)*it.mCur;
        if (RelationC6550(b, c)) {
            SetScriptElement(obj, n, ScriptValue::Make(ScriptRawOf(c + 0x60)));
            n++;
        }
    }
    SetCount(obj, n);
}

int BrainC75D4(void* id) {
    CCreature* self = (CCreature*)CurrentWorld13C();
    Brain* b = CreatureCallC7BAC(self);
    return SBC_C75D4(b, WorldKeyB(WorldLookup(id)));
}

int BrainAFC04() {
    return SBC_AFC04(CheckedBrain());
}

int BrainAFC80() {
    return SBC_AFC80(CheckedBrain());
}

void BrainSetFlag2() {
    CheckedBrain()->mFlags23 |= 2;
}

bool BrainOrderPending() {
    Brain* b = CheckedBrain();
    if (SBC_C7B7C(b) == 8) {
        return *(s8*)&b->mOrder != 0;
    }
    return 0;
}

void BrainClearOrder() {
    Brain* b = CheckedBrain();
    if (SBC_C7B7C(b) == 8) {
        *(u8*)&b->mOrder = 0;
    }
}

void BrainSet4B0() {
    CheckedBrain()->mOccupyOnFall = 1;
}

void BrainSet4B4(f32 v) {
    if (!(v >= 0.0f)) {
        while (true) {
        }
    }
    CheckedBrain()->mCallRange = v;
}

void BrainSetOrder(int order, int arg) {
    Brain* b = CurrentBrain();
    b->mOrder = order;
    b->mOrderArg = arg;
}

int BrainC7B00() {
    return (s16)SBC_C7B00(CurrentBrain());
}
