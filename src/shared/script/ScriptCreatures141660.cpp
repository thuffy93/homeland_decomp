// Script builtins on arrays of world objects (alone ScriptCreatures141660, server
// ScriptCreatures141660): new/copy/contains, calling or filtering by a script member,
// and filters on creatures (HP percentage, level, status bytes, undead,
// distance). Names are placeholders.
#include "types.h"
#include "game/common.h"

extern "C" f32 Vec2Distance(const Vec2* a, const Vec2* b); // distance (main.dol)

struct ScriptValue {
    ScriptValue() {}

    int mRaw;

    static ScriptValue Make(int raw);
    int ToInt() const;
};

struct ScriptObject;
struct ScriptInstance;
class AmeThreadArray {
public:
    ScriptValue CallMember(ScriptInstance* self, const char* name, int argc, ScriptValue* args);
};
struct ScriptManager {
    AmeThreadArray* mThreads;
    u8 mId[4];
    void* mStrings;
};
extern ScriptManager* gScriptManager;
static inline ScriptManager* Mgr() { return gScriptManager; }
class ScriptObj;

ScriptObject* CurrentObjArray();                         // alone 0x11A9DC
ScriptValue GetScriptSlot(ScriptObject* obj, int index);
ScriptValue GetScriptElement(ScriptObject* obj, int index);
void SetScriptSlot(ScriptObject* obj, int index, ScriptValue value);
void SetScriptElement(ScriptObject* obj, int index, ScriptValue value);
void* ScriptValueText(ScriptValue* v);
const char* ScriptValueString(const ScriptValue* v, void* context);
int ScriptRawOf(void* p);
ScriptObject* CheckScriptZero(ScriptValue* v);
ScriptValue ScriptObjValue(ScriptObj* obj, int a);
int ScriptNameId(const char* name);
void* WorldLookup(void* id);
int WorldKeyB(void* p);
u32 PackedPosArg();
f32 PosX(u32 pos);
f32 PosZ(u32 pos);

void* ScriptCall11A8EC(ScriptManager* mgr);
void* ScriptObjArrayAlloc(void* p);                       // alone 0x11EF0C
void ScriptCall11E7A0(void* p, ScriptManager* mgr);
void ScriptCall11E770(ScriptObject* obj);
void ScriptArrayCopy(void* dst, ScriptObject* src);       // alone 0x149CE8
void* ScriptCallAll(AmeThreadArray* threads, void* self, int argc, ScriptValue* argv); // alone 0x11C874

class CCreature {
public:
    int GetMaxHp() const;
    u8 IsUndead();

    /* 0x000 */ u8 unk0[0xE];
    /* 0x00E */ s16 mHp;
    /* 0x010 */ u8 unk10[4];
    /* 0x014 */ u8 mLevel;
    /* 0x015 */ u8 unk15[0x28 - 0x15];
    /* 0x028 */ Vec2 mPos;
    /* 0x030 */ u8 unk30[0x49 - 0x30];
    /* 0x049 */ s8 mActive49;
    /* 0x04A */ u8 unk4A[0x60 - 0x4A];
    /* 0x060 */ u8 mScriptObj[0x16C - 0x60];
    /* 0x16C */ u8 mStatus[8];
};

u8 CreatureCallB0504(CCreature* c, int a, void* b);      // alone 0xB0504
void* CreatureCallC7BAC(CCreature* c);                    // alone 0xC7BAC
u8 RelationC6550(void* p, const void* player);                       // alone 0xC6550

typedef u8 (*CreaturePred)(CCreature* c, void* arg);

static inline int ScriptCount(ScriptObject* obj) {
    return GetScriptSlot(obj, 0).ToInt();
}

static inline void SetSlotRaw(ScriptObject* obj, int index, int raw) {
    SetScriptSlot(obj, index, ScriptValue::Make(raw));
}

void* ScriptObjArrayNew() {
    ScriptManager* mgr = Mgr();
    void* p = ScriptObjArrayAlloc(ScriptCall11A8EC(mgr));
    ScriptCall11E7A0(p, mgr);
    return p;
}

void ScriptObjArrayRelease(ScriptValue* id) {
    if (id) {
        ScriptCall11E770(CheckScriptZero(id));
    }
}

void* ScriptObjArrayClone() {
    ScriptManager* mgr;
    ScriptObject* src = CurrentObjArray();
    mgr = Mgr();
    void* p = ScriptObjArrayAlloc(ScriptCall11A8EC(mgr));
    ScriptArrayCopy(p, src);
    ScriptCall11E7A0(p, mgr);
    return p;
}

int ScriptObjArrayContains(void* p) {
    if (p == 0) {
        return 0;
    }
    ScriptObject* obj = CurrentObjArray();
    int count = ScriptCount(obj);
    for (int i = 0; i < count; i++) {
        if (ScriptValueText(&GetScriptElement(obj, i)) == p) {
            return 1;
        }
    }
    return 0;
}

void ScriptObjArrayCallAll(int argc, ScriptValue* argv) {
    if (argc < 1) {
        while (true) {
        }
    }
    AmeThreadArray* threads;
    ScriptObject* obj = CurrentObjArray();
    threads = (AmeThreadArray*)gScriptManager;
    int count = ScriptCount(obj);
    for (int i = 0; i < count; i++) {
        void* self = ScriptValueText(&GetScriptElement(obj, i));
        if (self == 0) {
            while (true) {
            }
        }
        ScriptCallAll(threads, self, argc, argv);
        ScriptObjValue((ScriptObj*)threads, 1);
    }
}

void ScriptObjArrayFilter(int argc, ScriptValue* argv) {
    if (argc < 1) {
        while (true) {
        }
    }
    ScriptObject* obj = CurrentObjArray();
    const char* name = ScriptValueString(&argv[0], gScriptManager->mStrings);
    u8 keep = 1;
    if (*name == '!') {
        keep = 0;
        name++;
    }
    ScriptManager* mgr = gScriptManager;
    int nKept = 0;
    void* kept[40];
    int count = ScriptCount(obj);
    for (int i = 0; i < count; i++) {
        ScriptInstance* self = (ScriptInstance*)ScriptValueText(&GetScriptElement(obj, i));
        ScriptValue result = mgr->mThreads->CallMember(self, name, argc - 1, &argv[1]);
        if (keep == (u8)(result.ToInt() != 0)) {
            kept[nKept++] = self;
        }
    }
    SetSlotRaw(obj, 0, (nKept << 2) | 1);
    for (int i = 0; i < nKept; i++) {
        SetScriptElement(obj, i, ScriptValue::Make(ScriptRawOf(kept[i])));
    }
}

void FilterCreatures(ScriptObject* obj, CreaturePred pred, void* arg) {
    int n = 0;
    CCreature* found[40];
    for (int i = 0; i < ScriptCount(obj); i++) {
        CCreature* c = (CCreature*)WorldLookup(ScriptValueText(&GetScriptElement(obj, i)));
        if (pred(c, arg)) {
            found[n++] = c;
        }
    }
    SetSlotRaw(obj, 0, (n << 2) | 1);
    for (int i = 0; i < n; i++) {
        SetScriptElement(obj, i, ScriptValue::Make(ScriptRawOf(found[i]->mScriptObj)));
    }
}

static inline int HpPercent(CCreature* c) {
    return c->mHp * 100 / (s16)c->GetMaxHp();
}

bool HpAbove(CCreature* c, int* percent) {
    return HpPercent(c) >= *percent;
}

bool HpBelowAlive(CCreature* c, int* percent) {
    s16 hp = c->mHp;
    if (hp <= 0) {
        return 0;
    }
    return hp * 100 / (s16)c->GetMaxHp() <= *percent;
}

void FilterByHp(int percent, int below) {
    ScriptObject* obj = CurrentObjArray();
    if (below == 0) {
        FilterCreatures(obj, (CreaturePred)HpAbove, &percent);
    } else {
        FilterCreatures(obj, (CreaturePred)HpBelowAlive, &percent);
    }
}

bool HpAbove2(CCreature* c, int* percent) {
    return HpPercent(c) >= *percent;
}

bool HpBelow2(CCreature* c, int* percent) {
    return HpPercent(c) <= *percent;
}

void FilterByHp2(int percent, int below) {
    ScriptObject* obj = CurrentObjArray();
    if (below == 0) {
        FilterCreatures(obj, (CreaturePred)HpAbove2, &percent);
    } else {
        FilterCreatures(obj, (CreaturePred)HpBelow2, &percent);
    }
}

#define STATUS_FILTER(pred, wrap, expr)                        \
    bool pred(CCreature* c) {                                    \
        return expr;                                           \
    }                                                          \
    void wrap() {                                              \
        FilterCreatures(CurrentObjArray(), (CreaturePred)pred, 0); \
    }

u8 IsActive49(CCreature* c) {
    return c->mActive49 != 0;
}
void FilterActive49() {
    FilterCreatures(CurrentObjArray(), (CreaturePred)IsActive49, 0);
}

STATUS_FILTER(Status0Not21, FilterStatus0Not21, c->mStatus[0] != 0x21)
STATUS_FILTER(Status0Is0, FilterStatus0Is0, c->mStatus[0] == 0)
STATUS_FILTER(Status2Is3, FilterStatus2Is3, c->mStatus[2] == 3)
STATUS_FILTER(Status2Not21, FilterStatus2Not21, c->mStatus[2] != 0x21)
STATUS_FILTER(Status1Is1, FilterStatus1Is1, c->mStatus[1] == 1)
STATUS_FILTER(Status2Is4, FilterStatus2Is4, c->mStatus[2] == 4)
STATUS_FILTER(Status3Is5, FilterStatus3Is5, c->mStatus[3] == 5)
STATUS_FILTER(Status4Is6, FilterStatus4Is6, c->mStatus[4] == 6)
STATUS_FILTER(Status5Is7, FilterStatus5Is7, c->mStatus[5] == 7)
STATUS_FILTER(Status5Is8, FilterStatus5Is8, c->mStatus[5] == 8)
STATUS_FILTER(Status6Is10, FilterStatus6Is10, c->mStatus[6] == 10)
STATUS_FILTER(Status6Is9, FilterStatus6Is9, c->mStatus[6] == 9)
STATUS_FILTER(Status2Is2, FilterStatus2Is2, c->mStatus[2] == 2)
STATUS_FILTER(Status7Not21, FilterStatus7Not21, c->mStatus[7] != 0x21)
STATUS_FILTER(Status7Is11, FilterStatus7Is11, c->mStatus[7] == 11)
STATUS_FILTER(Status7Is12, FilterStatus7Is12, c->mStatus[7] == 12)
u8 IsUndeadPred(CCreature* c) {
    return c->IsUndead();
}
void FilterUndead() {
    FilterCreatures(CurrentObjArray(), (CreaturePred)IsUndeadPred, 0);
}

bool LevelAbove(CCreature* c, int* level) {
    return c->mLevel >= *level;
}

bool LevelBelow(CCreature* c, int* level) {
    return c->mLevel <= *level;
}

void FilterByLevel(int level, int below) {
    ScriptObject* obj = CurrentObjArray();
    if (below == 0) {
        FilterCreatures(obj, (CreaturePred)LevelAbove, &level);
    } else {
        FilterCreatures(obj, (CreaturePred)LevelBelow, &level);
    }
}

struct PredArgB0504 {
    int mSlot;
    void* mOther;
};

u8 PredB0504(CCreature* c, PredArgB0504* arg) {
    return CreatureCallB0504(c, arg->mSlot, arg->mOther) != 0;
}

void FilterB0504(int a, const char* name) {
    void* target = WorldLookup((void*)ScriptNameId(name));
    PredArgB0504 arg = {a, target};
    FilterCreatures(CurrentObjArray(), (CreaturePred)PredB0504, &arg);
}

struct RelationArg {
    const char* mName;
    int mRelation;
};

u8 RelationIs(CCreature* c, RelationArg* arg) {
    int id = ScriptNameId(arg->mName);
    void* p = CreatureCallC7BAC(c);
    return RelationC6550(p, (const void*)WorldKeyB(WorldLookup((void*)id))) == arg->mRelation;
}

void FilterByRelation(const char* name, int relation) {
    RelationArg arg = {name, relation};
    FilterCreatures(CurrentObjArray(), (CreaturePred)RelationIs, &arg);
}

void FilterByDistance(u32 pos, f32 range) {
    ScriptObject* obj = CurrentObjArray();
    int n = 0;
    CCreature* found[40];
    Vec2 center(PosX(pos), PosZ(pos));
    for (int i = 0; i < ScriptCount(obj); i++) {
        CCreature* c = (CCreature*)WorldLookup(ScriptValueText(&GetScriptElement(obj, i)));
        if (Vec2Distance(&c->mPos, &center) <= range) {
            found[n++] = c;
        }
    }
    SetSlotRaw(obj, 0, (n << 2) | 1);
    for (int i = 0; i < n; i++) {
        SetScriptElement(obj, i, ScriptValue::Make(ScriptRawOf(found[i]->mScriptObj)));
    }
}
