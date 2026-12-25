// Host-side script API on creatures and the world (alone WorldApi13689C, server WorldApi13689C).
// The functions are in address order. The simple call chains were generated from the assembly
// (tools/codegen/README.md), some of the rest by m2c, and the others written by hand. The callees
// are reached through game/ScriptBuiltinCallees.h by their alone address. Function names are
// placeholders (their alone address).
#include "types.h"

#define SBD_DECLARE

// The technique tables are typed arrays (below); keep the
// callee header's plain int declarations out of their way.
#define gTechniqueInfo gTechniqueInfo_sbd
#define gTechniqueClass gTechniqueClass_sbd
#include "game/ScriptBuiltinCallees.h"
#undef gTechniqueInfo
#undef gTechniqueClass

#ifdef MODULE_SERVER
#define fn_800087E0 fn_800087E0_h
#define gModelInfo gModelInfo_h
#define gCitizenNames gCitizenNames_h
#define fn_8001A938 fn_8001A938_h
#include "game/GodState.h"
#undef fn_800087E0
#undef gModelInfo
#undef gCitizenNames
#undef fn_8001A938
#endif

struct VT54 {
    u8 unk0[0x54];
    virtual int v8();
    virtual int vC();
    virtual int v10();
    virtual int v14();
    virtual int v18();
    virtual int v1C();
    virtual int v20();
    virtual int v24();
    virtual int v28();
    virtual int v2C();
    virtual int v30();
    virtual int v34();
    virtual int v38();
    virtual int v3C();
    virtual int v40();
    virtual int v44();
    virtual int v48();
    virtual int v4C();
    virtual int v50();
    virtual int v54();
    virtual int v58();
    virtual int v5C();
    virtual int v60();
    virtual int v64(int);
    virtual int v68();
    virtual int v6C();
    virtual int v70();
    virtual int v74();
    virtual int v78();
    virtual int v7C();
    virtual int v80();
    virtual int v84();
    virtual int v88();
    virtual int v8C();
    virtual int v90();
    virtual int v94();
    virtual int v98();
    virtual int v9C();
    virtual int vA0();
    virtual int vA4();
    virtual int vA8();
    virtual int vAC();
    virtual int vB0();
    virtual int vB4();
    virtual int vB8();
    virtual int vBC();
    virtual int vC0();
    virtual int vC4();
    virtual int vC8();
    virtual int vCC();
    virtual int vD0();
    virtual int vD4();
    virtual int vD8();
    virtual int vDC();
    virtual int vE0();
    virtual int vE4();
    virtual int vE8();
    virtual int vEC();
    virtual int vF0();
    virtual int vF4();
    virtual int vF8();
    virtual int vFC();
    virtual int v100();
    virtual int v104();
    virtual int v108();
    virtual int v10C();
    virtual int v110();
    virtual int v114();
    virtual int v118();
    virtual int v11C();
    virtual int v120();
    virtual int v124();
    virtual int v128();
    virtual int v12C();
    virtual int v130();
    virtual int v134();
    virtual int v138();
    virtual int v13C();
    virtual int v140();
    virtual int v144(int, int);
    virtual int v148();
};

struct VT0 {
    virtual int v8();
    virtual int vC(int);
    virtual int v10(int);
    virtual int v14(int);
    virtual int v18(f32);
    virtual int v1C();
    virtual int v20();
    virtual int v24(int);
    virtual int v28(int);
};

// The unit's .rodata starts with the shared host constants.
#include "game/HostRodata.h"

// For the m2c functions.
#ifndef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#endif

#ifndef M2C_BITWISE
#define M2C_BITWISE(type, expr) ((type)(expr))
#endif

#ifndef M2C_UNK
#define M2C_UNK int
#endif

#ifndef NULL
#define NULL 0
#endif

struct M2CV_0_10_u16_int {
    virtual void d8();
    virtual void dC();
    virtual int f(u16);
};

struct M2CV_0_14__int {
    virtual void d8();
    virtual void dC();
    virtual void d10();
    virtual int f();
};

struct M2CV_0_18_f32_int {
    virtual void d8();
    virtual void dC();
    virtual void d10();
    virtual void d14();
    virtual int f(f32);
};

struct M2CV_0_20_int_int {
    virtual void d8();
    virtual void dC();
    virtual void d10();
    virtual void d14();
    virtual void d18();
    virtual void d1C();
    virtual int f(int);
};

struct M2CV_0_20_s8_int {
    virtual void d8();
    virtual void dC();
    virtual void d10();
    virtual void d14();
    virtual void d18();
    virtual void d1C();
    virtual int f(s8);
};

struct M2CV_0_24_s16_int {
    virtual void d8();
    virtual void dC();
    virtual void d10();
    virtual void d14();
    virtual void d18();
    virtual void d1C();
    virtual void d20();
    virtual int f(s16);
};

struct M2CV_0_C_u8_int {
    virtual void d8();
    virtual int f(u8);
};

struct M2CV_4_14__int {
    u8 pad[0x4];
    virtual void d8();
    virtual void dC();
    virtual void d10();
    virtual int f();
};

struct M2CV_54_114__u8 {
    u8 pad[0x54];
    virtual void d8();
    virtual void dC();
    virtual void d10();
    virtual void d14();
    virtual void d18();
    virtual void d1C();
    virtual void d20();
    virtual void d24();
    virtual void d28();
    virtual void d2C();
    virtual void d30();
    virtual void d34();
    virtual void d38();
    virtual void d3C();
    virtual void d40();
    virtual void d44();
    virtual void d48();
    virtual void d4C();
    virtual void d50();
    virtual void d54();
    virtual void d58();
    virtual void d5C();
    virtual void d60();
    virtual void d64();
    virtual void d68();
    virtual void d6C();
    virtual void d70();
    virtual void d74();
    virtual void d78();
    virtual void d7C();
    virtual void d80();
    virtual void d84();
    virtual void d88();
    virtual void d8C();
    virtual void d90();
    virtual void d94();
    virtual void d98();
    virtual void d9C();
    virtual void dA0();
    virtual void dA4();
    virtual void dA8();
    virtual void dAC();
    virtual void dB0();
    virtual void dB4();
    virtual void dB8();
    virtual void dBC();
    virtual void dC0();
    virtual void dC4();
    virtual void dC8();
    virtual void dCC();
    virtual void dD0();
    virtual void dD4();
    virtual void dD8();
    virtual void dDC();
    virtual void dE0();
    virtual void dE4();
    virtual void dE8();
    virtual void dEC();
    virtual void dF0();
    virtual void dF4();
    virtual void dF8();
    virtual void dFC();
    virtual void d100();
    virtual void d104();
    virtual void d108();
    virtual void d10C();
    virtual void d110();
    virtual u8 f();
};

struct M2CV_54_130_int_u8 {
    u8 pad[0x54];
    virtual void d8();
    virtual void dC();
    virtual void d10();
    virtual void d14();
    virtual void d18();
    virtual void d1C();
    virtual void d20();
    virtual void d24();
    virtual void d28();
    virtual void d2C();
    virtual void d30();
    virtual void d34();
    virtual void d38();
    virtual void d3C();
    virtual void d40();
    virtual void d44();
    virtual void d48();
    virtual void d4C();
    virtual void d50();
    virtual void d54();
    virtual void d58();
    virtual void d5C();
    virtual void d60();
    virtual void d64();
    virtual void d68();
    virtual void d6C();
    virtual void d70();
    virtual void d74();
    virtual void d78();
    virtual void d7C();
    virtual void d80();
    virtual void d84();
    virtual void d88();
    virtual void d8C();
    virtual void d90();
    virtual void d94();
    virtual void d98();
    virtual void d9C();
    virtual void dA0();
    virtual void dA4();
    virtual void dA8();
    virtual void dAC();
    virtual void dB0();
    virtual void dB4();
    virtual void dB8();
    virtual void dBC();
    virtual void dC0();
    virtual void dC4();
    virtual void dC8();
    virtual void dCC();
    virtual void dD0();
    virtual void dD4();
    virtual void dD8();
    virtual void dDC();
    virtual void dE0();
    virtual void dE4();
    virtual void dE8();
    virtual void dEC();
    virtual void dF0();
    virtual void dF4();
    virtual void dF8();
    virtual void dFC();
    virtual void d100();
    virtual void d104();
    virtual void d108();
    virtual void d10C();
    virtual void d110();
    virtual void d114();
    virtual void d118();
    virtual void d11C();
    virtual void d120();
    virtual void d124();
    virtual void d128();
    virtual void d12C();
    virtual u8 f(int);
};

struct M2CV_54_64_int_u8 {
    u8 pad[0x54];
    virtual void d8();
    virtual void dC();
    virtual void d10();
    virtual void d14();
    virtual void d18();
    virtual void d1C();
    virtual void d20();
    virtual void d24();
    virtual void d28();
    virtual void d2C();
    virtual void d30();
    virtual void d34();
    virtual void d38();
    virtual void d3C();
    virtual void d40();
    virtual void d44();
    virtual void d48();
    virtual void d4C();
    virtual void d50();
    virtual void d54();
    virtual void d58();
    virtual void d5C();
    virtual void d60();
    virtual u8 f(int);
};

struct M2CV_54_64_voidp_u8 {
    u8 pad[0x54];
    virtual void d8();
    virtual void dC();
    virtual void d10();
    virtual void d14();
    virtual void d18();
    virtual void d1C();
    virtual void d20();
    virtual void d24();
    virtual void d28();
    virtual void d2C();
    virtual void d30();
    virtual void d34();
    virtual void d38();
    virtual void d3C();
    virtual void d40();
    virtual void d44();
    virtual void d48();
    virtual void d4C();
    virtual void d50();
    virtual void d54();
    virtual void d58();
    virtual void d5C();
    virtual void d60();
    virtual u8 f(void*);
};

#ifdef MODULE_SERVER
#include "game/ScriptStreamV.h"
#endif

#define fn_800087E0 fn_800087E0_h

#define gModelInfo gModelInfo_h
#define gCitizenNames gCitizenNames_h
#define fn_8001A938 fn_8001A938_h
#include "game/SCreature.h"
#include "game/StateS.h"
#include "game/STechnique.h"
#include "game/TargetFilter.h"
#undef fn_800087E0
#undef gModelInfo
#undef gCitizenNames
#undef fn_8001A938
SCreature* CurrentWorld13C();
SCreature* WorldLookup(void* obj);
f32 PosX(u32 pos);
f32 PosZ(u32 pos);
f32 NormalizeAngle(f32 angle);
void MonsterStop(SMonster* monster, int how);
void GiftPrepare(SCreature* c);
void AngleBetween(f32* angle, CCreature* from, CCreature* to);
u8 CanWalkTo(SCreature* c, SZone* zone, const Vec2* to, int flag);
u8 RouteRandomPoint(const CameraField* field, u16 node, Vec2* out);
extern "C" void StepAlongAnglePtr(Vec2* pos, f32* angle, f32 distance);
void SendTechniqueAs(SCreature* owner, int id, TechniqueMsg* msg);

// A walk along a hand-holding chain (as SPlayer.cpp has it).
struct SlotA {
    void Set(void* p);
    SCreature* Get();
    void* mPtr;
};

struct CreatureRef {
    void Refresh();
    SCreature* mCreature;
};

// The host message stream (as HostMsg.h, whose declarations clash with the
// callee header's).
#ifdef MODULE_SERVER
class WStream {
public:
    virtual void Unk08();
    virtual void WriteU8(u8 value);
    virtual void WriteU16(u16 value);
    virtual void WriteU32(u32 value);
    virtual void WriteFloat(f32 value);
    virtual void Unk1C();
    virtual void WriteS8(s8 value);
    virtual void WriteS16(s16 value);
    virtual void WriteSize(u32 value);
};
#define W_STREAM (*(WStream**)&SBD_4ACB8)
#else
#include "game/main/mpsStream.h"
#define W_STREAM (*(mpsStream**)&SBD_4ACB8)
#endif

inline void WWriteU16(u16 value) {
#ifdef MODULE_SERVER
    W_STREAM->WriteU16(value);
#else
    W_STREAM->WriteS16(value);
#endif
}

inline void WWriteS16(s16 value) {
    W_STREAM->WriteS16(value);
}

#define MODEL_INFO ((const CreatureModelInfo*)&SBD_C3F8)
#define CITIZEN_NAMES ((const char**)&SBD_B674)

// The zone the running script belongs to.
static inline SZone* ScriptZone() {
    return (SZone*)(*(AmeThreadArray**)SBD_A8FBC)->mZone;
}

static char sCitizenName[0x24];

static inline int ActionId(SCreature* c) {
    return c->mActionStates.Cur() ? c->mActionStates.Cur()->GetId() : 0;
}

// An angle normalized into its range.
static inline Angle MakeAngle(f32 v) {
    Angle a;
    a.value = NormalizeAngle(v);
    return a;
}

void World137F08(u16 point, f32 speed);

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

// The creature lists a script can ask for (called through a member pointer).
class WorldWatchers : public SCreature {
public:
    SCreatureList World1382A4();
    SCreatureList World1382E0();
};

struct SCreatureListIter {
    SCreatureListIter(SCreatureList* list) : mList(list), mIndex(0) {}
    bool IsEnd() const { return mIndex >= mList->mCount; }
    SCreature* operator*() { return (*mList)[mIndex]; }
    void operator++() { mIndex++; }

    SCreatureList* mList;
    int mIndex;
};

static inline void SetCount(ScriptObject* obj, int n) {
    SetScriptSlot(obj, 0, ScriptValue::Make((n << 2) | 1));
}

// The move algorithms built here (MoveAlgorithm*.cpp).
class MoveAlgorithmTowardPoint : public MoveAlgorithm {
public:
    MoveAlgorithmTowardPoint(SCreature* owner, const Vec2* point);
    virtual int V14();
    u8 mPoint[0x20 - 0x18];
};

class MoveAlgorithmWandering : public MoveAlgorithm {
public:
    MoveAlgorithmWandering(SCreature* owner, f32 radius);
    MoveAlgorithmWandering(SCreature* owner, f32 radius, f32 watchRange, f32 lookRange);
    virtual int V14();
    u8 unk18[0x48 - 0x18];
};

class MoveAlgorithmNull : public MoveAlgorithm {
public:
    MoveAlgorithmNull(SCreature* owner) : MoveAlgorithm(owner) {}
    virtual void Enter();
    virtual void Update();
    virtual int V14();
};

class MoveAlgorithmWatch : public MoveAlgorithm {
public:
    MoveAlgorithmWatch(SCreature* owner, f32 range, f32 watchRange);
    virtual int V14();
    u8 unk18[0x20 - 0x18];
};

class MoveAlgorithmMethodTimer : public MoveAlgorithm {
public:
    MoveAlgorithmMethodTimer(SCreature* owner, int interval, const char* method);
    virtual int V14();
    u8 unk18[0x60 - 0x18];
};

class MoveAlgorithmFollow : public MoveAlgorithm {
public:
    MoveAlgorithmFollow(SCreature* owner, SCreature* leader);
    virtual int V14();
    u8 unk18[0x24 - 0x18];
};

class MoveAlgorithmAttention : public MoveAlgorithm {
public:
    MoveAlgorithmAttention(SCreature* owner, f32 range, u16 target);
    virtual int V14();
    u8 unk18[0x24 - 0x18];
};

class MoveAlgorithmMoveTo : public MoveAlgorithm {
public:
    MoveAlgorithmMoveTo(SCreature* owner, const Vec2* point);
    virtual int V14();
    u8 unk18[0x24 - 0x18];
};

class MoveAlgorithmMoveVia : public MoveAlgorithm {
public:
    MoveAlgorithmMoveVia(SCreature* owner, const Vec2* point);
    virtual int V14();
    u8 unk18[0x24 - 0x18];
};

class MoveAlgorithmSlide : public MoveAlgorithm {
public:
    MoveAlgorithmSlide(SCreature* owner, const Vec2* point);
    virtual int V14();
    u8 unk18[0x20 - 0x18];
};

class MoveAlgorithmBackTo : public MoveAlgorithm {
public:
    MoveAlgorithmBackTo(SCreature* owner, const Vec2* point);
    virtual int V14();
    u8 unk18[0x20 - 0x18];
};

// Whether a creature holds no hand and is held by none.
static inline bool IsUnlinked(SCreature* c) {
    u8 linked = 0;
    if (c->V74() || c->V78()) {
        linked = 1;
    }
    return linked == 0;
}

void World13B2E0(int id, int arg, void* target);

// The technique tables (StateCC.h's TechniqueInfo / TechniqueClass).
struct WTechniqueInfo {
    u8 unk0[0x10];
    int mClass;
};

struct WTechniqueClass {
    const char* mName;
    u16 mFlags;
    u16 unk6;
};

// The technique tables (main.dol data, as StateCC.h declares them).
extern const WTechniqueInfo gTechniqueInfo[];

extern WTechniqueClass gTechniqueClass[];
#define W_TECHNIQUE_MASKS ((const char**)&SBD_A86C)

static inline int WTechniqueClassId(int id) {
    if (id < 1 || id >= 0xFB) {
        HANG();
    }
    return gTechniqueInfo[id].mClass;
}

static inline u16 WTechniqueFlags(int cls) {
    if (cls >= 0x1F) {
        HANG();
    }
    return gTechniqueClass[cls].mFlags;
}

static inline int WTechniqueClassChecked(int id) {
    int cls = WTechniqueClassId(id);
    if (cls >= 0x1F) {
        HANG();
    }
    return cls;
}

#ifdef MODULE_SERVER
s16 TechniqueCost(SCreature* creature, int technique);
#define W_COST_OF(c) (c)
#else
s16 TechniqueCost(CCreature* creature, int technique);
#define W_COST_OF(c) ((CCreature*)(c))
#endif

int TechniqueFilterKind(int id);
bool World13B8C0(int id);
u8 IsAngleNear(f32 a, f32 b, f32 range);
f32 ReachDistance(CCreature* a, CCreature* b);

// The technique a creature's script picked (TechniqueChoice14A408.cpp).
struct TechniqueChoice {
    u8 unk0[0x78];
    int mChosen;

    int Technique(int i);
    u32 Key(int i);
};

#define W_CHOICE (*(TechniqueChoice*)&SBD_AC0C4)

void World13689C(SCreature* c) {
    SMonster* monster = AsMonster(c);
    if (monster) {
        MonsterStop(monster, 0);
    }
}

bool World1368DC(u32 pos, int flag, f32 size) {
    Vec2 v;
    f32 z = PosZ(pos);
    v.x = PosX(pos);
    v.y = z;
    bool r = ScriptZone()->IsFreeSpot(&v, (bool)flag, size) != 0;
    return r;
}

int World136978() {
    return *(u16*)((u8*)SBC_11AA24() + 0x0);
}

bool World13699C() {
    return *(u8*)((u8*)SBC_11AA24() + 0x48) != 0;
}

int World1369C8() {
    return ((VT54*)SBC_11AA24())->v98();
}

int World1369F8() {
    return ((VT54*)SBC_11AA24())->v10();
}

int World136A28() {
    return *(u16*)((u8*)SBC_11AA24() + 0x2);
}

char* World136A4C() {
    int model = CurrentWorld13C()->mModelId;
    if (model == 0) {
        HANG();
    }
    if (model >= 0x26C) {
        HANG();
    }
    strcpy(sCitizenName, CITIZEN_NAMES[model]);
    return sCitizenName;
}

int World136AAC() {
    return ((u16) M2C_FIELD(((void*)SBC_11AA24()), u16 *, 4) >> 4U) & 1;
}

int World136AD4() {
    return ((u16) M2C_FIELD(((void*)SBC_11AA24()), u16 *, 4) >> 5U) & 1;
}

bool World136AFC() {
    return M2C_FIELD(((void*)SBC_11AA24()), u16 *, 4) == 0x8011;
}

bool World136B38() {
    return M2C_FIELD(((void*)SBC_11AA24()), u16 *, 4) == 0x8012;
}

bool World136B74() {
    return M2C_FIELD(((void*)SBC_11AA24()), u16 *, 4) == 0x8014;
}

int World136BB0() {
    return *(s16*)((u8*)SBC_11AA24() + 0xE);
}

int World136BD4() {
    return (s16)SBC_1D714(SBC_11AA24());
}

int World136BFC() {
    SCreature* c = CurrentWorld13C();
    int r = c->mHp * 100 / ((CCreature*)c)->GetMaxHp();
    return r;
}

void World136C3C(int add) {
#ifdef MODULE_SERVER
    s16 now;
    u16 id;
#else
    u16 id;
    s16 now;
#endif
    SCreature* c = CurrentWorld13C();
    if (c->mHp > 0) {
        int hp = add + c->mHp;
        if (hp < 0) {
            hp = 0;
        } else if (hp > ((CCreature*)c)->GetMaxHp()) {
            hp = ((CCreature*)c)->GetMaxHp();
        }
        c->SetHp(hp);
        c->mZone->Touch();
        now = c->mHp;
        id = c->mId;
        if (SBC_A35EC(0x19A)) {
            WWriteU16(id);
            WWriteS16(now);
            SBC_A3668();
        }
        if (c->mHp <= 0) {
            c->OnKilled(0);
        }
    }
}

int World136D34() {
    return *(s16*)((u8*)SBC_11AA24() + 0x1A);
}

int World136D58() {
    return (s16)SBC_1E2B4(SBC_11AA24());
}

int World136D80() {
    SCreature* c = CurrentWorld13C();
    return c->mPower * 100 / (s16)((CCreature*)c)->GetMaxPower();
}

void World136DC0(int p0) {
#ifdef MODULE_SERVER
    int t0 = SBC_11AA24();
    SBC_1E344(t0, p0);
    SBC_A341C(*(int*)((u8*)t0 + 0x110));
    s16 l1 = *(s16*)((u8*)t0 + 0x1A);
    u16 l0 = *(u16*)((u8*)t0 + 0x0);
    if ((u8)SBC_A35EC(411)) {
        ((VT0*)SBD_4ACB8)->v10(l0);
        ((VT0*)SBD_4ACB8)->v24(l1);
        SBC_A3668();
    }
#else
    int t0 = SBC_11AA24();
    SBC_1E344(t0, p0);
    SBC_A341C(*(int*)((u8*)t0 + 0x110));
    s16 l1 = *(s16*)((u8*)t0 + 0x1A);
    u16 l0 = *(u16*)((u8*)t0 + 0x0);
    if ((u8)SBC_A35EC(411)) {
        SBC_80018A94(SBD_4ACB8, (s16)l0);
        SBC_80018A94(SBD_4ACB8, l1);
        SBC_A3668();
    }
#endif
}

int World136E4C(f32 fp0) {
    return SBC_AF2E8(SBC_11AA24(), fp0);
}

void World136E80(f32 scale) {
    World136E4C(scale * MODEL_INFO[CurrentWorld13C()->mModelId].mSpeed);
}

void World136ED0(f32 size) {
    int radius = MODEL_INFO[CurrentWorld13C()->mModelId].mSpeed;
    if (radius < size) {
        World136E4C(size);
    } else {
        World136E4C(radius);
    }
}

void World136F6C() {
    World136E4C(MODEL_INFO[CurrentWorld13C()->mModelId].mSpeed);
}

int World136FA4() {
    return *(u8*)((u8*)SBC_11AA24() + 0x14);
}

void World136FC8(u8 arg0, int arg1) {
    u16 temp_r0;

    void* world = (void*)SBC_11AA24();
    temp_r0 = M2C_FIELD(world, u16 *, 4);
    if ((temp_r0 == 0x8011) || (temp_r0 == 0x8014)) {
        SBC_AFA54((int)world, (u8)(arg0), (u8)((u8) (arg1 != 0)));
    }
}

int World137028() {
    return *(int*)((u8*)SBC_11AA24() + 0x10);
}

void World13704C(int amount) {
    SCreature* c = CurrentWorld13C();
    if (c->mType == 0x8011 || c->mType == 0x8014) {
        c->AddExpInfo(amount, (ExpInfo*)sRodataHead6);
    }
}

int World13709C() {
    return (u8)SBC_1D990(SBC_11AA24());
}

int World1370C4() {
    return (u8)SBC_1DA50(SBC_11AA24());
}

int World1370EC() {
    return (u8)SBC_1DAF4(SBC_11AA24());
}

int World137114() {
    return (s16)(SBC_1DD48(SBC_11AA24(), 1));
}

int World137140() {
    return (s16)SBC_1DF88(SBC_11AA24());
}

f32 World137168() {
    return *(f32*)((u8*)SBC_11AA24() + 0x8);
}

void World13718C(int arg0) {
    int temp_r3;

    temp_r3 = SBC_11AA24();
    if (SBC_CB82C((void*)(temp_r3 + 0x16C), (int)(arg0), (s16)(0x7FFF), (int)(0)) == 0) {
        SBC_CC0B8((int)(temp_r3 + 0x16C), (int)(arg0));
    }
}

void World1371EC(int arg0, int arg1) {
    int temp_r3;

    temp_r3 = SBC_11AA24();
    if (SBC_CB82C((void*)(temp_r3 + 0x16C), (int)(arg0), (s16)((s16) (arg1 * 0x1E)), (int)(0)) == 0) {
        SBC_CC0B8((int)(temp_r3 + 0x16C), (int)(arg0));
    }
}

void World137254(int id) {
    SCreature* c = CurrentWorld13C();
    SCondition* cond = &c->mParams;
    switch (id) {
    case 0x10:
    case 0x11:
    case 0x12:
        GiftPrepare(c);
        break;
    default:
        if (id == cond->mSlots[cond->Find(id)]) {
            cond->Clear(id);
            cond->ShowEnd(id);
        }
        break;
    }
}

int World1372D8() {
    int t0 = SBC_11AA24();
    SBC_CB3CC((int)((u8*)t0 + 0x16C));
    return SBC_CC1C0((int)((u8*)t0 + 0x16C));
}

bool World137314(int id) {
    SCondition* cond = &CurrentWorld13C()->mParams;
    return cond->Has(id) != 0;
}

bool World137370() {
    return CurrentWorld13C()->mParams.mSlots[0xC] != CONDITION_NONE;
}

int World1373A0() {
    return (s8)(*(u8*)((u8*)SBC_11AA24() + 0x18E));
}

int World1373C8() {
    return (s8)(*(u8*)((u8*)SBC_11AA24() + 0x18F));
}

int World1373F0() {
    return (s8)(*(u8*)((u8*)SBC_11AA24() + 0x190));
}

bool World137418() {
    SCreature* c = CurrentWorld13C();
    if (c->mGuarding) {
        return 1;
    }
    return c->mBlockLevel != 0;
}

int World137458() {
    return *(u8*)((u8*)SBC_11AA24() + 0x40);
}

bool World13747C() {
    SCreature* c = CurrentWorld13C();
    if (c->mParams.mSlots[0xB] != CONDITION_NONE) {
        return 1;
    }
    if (ActionId(c) != 8) {
        return 0;
    }
    int reason = ((StateSCreatureCanNotAction*)c->mActionStates.Cur())->mReason;
    switch (reason) {
    case 0x37:
    case 0x38:
    case 0x39:
    case 0x3A:
    case 0x3B:
    case 0x3C:
    case 0x3D:
    case 0x3E:
        return 1;
    }
    return 0;
}

bool World137518() {
    SCreature* c = CurrentWorld13C();
    if (c->mParams.mSlots[0xB] == 0x10 || c->mParams.mSlots[0xB] == 0x12) {
        return 1;
    }
    if (ActionId(c) != 8) {
        return 0;
    }
    int reason = ((StateSCreatureCanNotAction*)c->mActionStates.Cur())->mReason;
    return (reason == 0x39 || reason == 0x3A || reason == 0x3B || reason == 0x3C) ? true : false;
}

bool World1375F8() {
    return (u8)((VT54*)SBC_11AA24())->v6C() != 0;
}

bool World137634(void* obj) {
    if (!obj) {
        return 0;
    }
    SCreature* c = CurrentWorld13C();
    Creature* o = WorldLookup(obj);
    return c->V64(o) != 0;
}

AmeCreature* World1376A4() {
    SCreature* other = CurrentWorld13C()->V120();
    if (other) {
        return &other->mScriptObj;
    }
    return 0;
}

int World1376E8(void* arg0) {
    u8 temp_r3_2;
    void* temp_r31;
    void* temp_r3;

    temp_r31 = ((void*)SBC_11AA24());
    temp_r3 = ((void*)SBC_11EA74((int)(arg0)));
    temp_r3_2 = ((M2CV_54_114__u8*)(temp_r3))->f();
    if ((s32) temp_r3_2 >= 2) {
        return 1;
    }
    if (((s32) temp_r3_2 == 1) && (((M2CV_54_64_voidp_u8*)(temp_r31))->f(temp_r3) == 0)) {
        return 1;
    }
    return 0;
}

bool World137788() {
    return (u8)((VT54*)SBC_11AA24())->v70() != 0;
}

bool World1377C4(void* obj) {
    if (!obj) {
        return 0;
    }
    SCreature* c = CurrentWorld13C();
    SCreature* o = WorldLookup(obj);
    return c->V130(o) != 0;
}

int World137834(int p0) {
    int t0 = SBC_11AA24();
    int t1 = SBC_11EA74(p0);
    return SBC_1E3F4(t0, t1);
}

int World137880(int p0) {
    return (u8)(SBC_ADBB8(SBC_11AA24(), (u16)p0));
}

int World1378B8() {
    int t0 = SBC_11AA24();
    return SBC_14506C(*(f32*)((u8*)t0 + 0x28), *(f32*)((u8*)t0 + 0x2C));
}

f32 World1378E4() {
    SCreature* c = CurrentWorld13C();
    f32 y = c->mPos.y;
    Camera* cam = (Camera*)c->mZone;
    f32 x = c->mPos.x;
    Vec3 p;
    p.x = x;
    p.y = 0.0f;
    p.z = y;
    return cam->GetField()->GroundY(&p, 0.0f);
}

int World13793C() {
    return (u8)SBC_1E4B0(SBC_11AA24());
}

void World137964(int point) {
    SCreature* c = CurrentWorld13C();
    Vec2 pos;
    c->mZone->PickPos(c->mModelId, point, 1, &pos);
    c->SetHeading(&pos, (int)&c->mFacing);
}

void World1379BC(f32 x, f32 y) {
    SCreature* c = CurrentWorld13C();
    Vec2 pos;
    pos.x = x;
    pos.y = y;
    c->SetHeading(&pos, (int)&c->mFacing);
}

void World137A08(int point) {
    SCreature* c = CurrentWorld13C();
    Vec2 pos;
    c->mZone->PickPos(c->mModelId, point, 1, &pos);
    c->PlaceAt(&pos, (int)&c->mFacing);
}

bool World137A60(f32 x, f32 y) {
    SCreature* c = CurrentWorld13C();
    Vec2 pos;
    pos.x = x;
    pos.y = y;
    return CanWalkTo(c, c->mZone, &pos, 0) != 0;
}

f32 World137ABC() {
    return *(f32*)((u8*)SBC_11AA24() + 0x50);
}

// The facing functions below compute the direction (AngleBetween or
// fn_800087E0) into `v` and copy it through two Angle locals written out in
// the function: as an inline returning Angle, the inline's locals get the
// lower stack slots and the slots come out reversed.

void World137AE0(f32 angle) {
    SCreature* c = CurrentWorld13C();
    Angle b = MakeAngle(angle);
    c->SendPlace(&b.value);
}

int World137B38(int p0) {
    int t0 = SBC_11AA24();
    int t1 = SBC_11EA74(p0);
    return SBC_AE01C(t0, t1);
}

void World137B84(f32 angle) {
    SCreature* c = CurrentWorld13C();
    Angle b = MakeAngle(angle);
    c->SetFacing(&b.value);
}

void World137BDC(f32 farg0) {
    f32 sp8;
    int temp_r31;

    temp_r31 = SBC_11AA24();
    sp8 = SBC_800082E8((f32)(farg0));
    SBC_ADDAC((int)(temp_r31), (f32*)(&sp8));
}

int World137C2C() {
    return SBC_ADE28(SBC_11AA24());
}

void World137C50(void* obj) {
    SCreature* c = CurrentWorld13C();
    Angle a;
    f32 v;
    AngleBetween(&v, (CCreature*)c, (CCreature*)WorldLookup(obj));
    a.value = v;
    Angle d = a;
    c->SetFacing(&d.value);
}

void World137CB8(f32 angle, f32 speed) {
    SCreature* c = CurrentWorld13C();
    Angle b = MakeAngle(angle);
    c->SetFacingSpeed(&b.value, 6.2831855f * speed / 360.0f);
}

void World137D48(void* obj, f32 speed) {
    SCreature* c = CurrentWorld13C();
    Angle a;
    f32 v;
    AngleBetween(&v, (CCreature*)c, (CCreature*)WorldLookup(obj));
    a.value = v;
    Angle d = a;
    c->SetFacingSpeed(&d.value, 6.2831855f * speed / 360.0f);
}

void World137DE0(int degrees, f32 speed) {
    if (degrees < -180 || degrees > 180) {
        HANG();
    }
    SCreature* c = CurrentWorld13C();
    Angle b = MakeAngle(c->mFacing + NormalizeAngle(6.2831855f * degrees / 360.0f));
    c->SetFacingSpeed(&b.value, 6.2831855f * speed / 360.0f);
}

void World137EB8(u16 point) {
    World137F08(point, 15.0f);
}

void World137EE0(u16 point) {
    World137F08(point, 180.0f);
}

void World137F08(u16 point, f32 speed) {
    SCreature* c = CurrentWorld13C();
    SZone* zone = ScriptZone();
    if (!zone) {
        HANG();
    }
    Vec2 to;
    if (!RouteRandomPoint(((Camera*)zone)->GetField(), point & 0xFFFF, &to)) {
        HANG();
    }
    Angle a;
    f32 v;
    fn_800087E0(&v, (int)&c->mPos, (int*)&to);
    a.value = v;
    Angle d = a;
    c->SetFacingSpeed(&d.value, 6.2831855f * speed / 360.0f);
}

void World137FDC(f32 x, f32 y, f32 speed) {
    SCreature* c = CurrentWorld13C();
    Vec2 to;
    to.x = x;
    to.y = y;
    Angle a;
    f32 v;
    fn_800087E0(&v, (int)&c->mPos, (int*)&to);
    a.value = v;
    Angle d = a;
    c->SetFacingSpeed(&d.value, 6.2831855f * speed / 360.0f);
}

void World138094(int motion, f32 angle, f32 speed) {
    SCreature* c = CurrentWorld13C();
    Angle b = MakeAngle(angle);
    c->SetFacingMotion(motion, &b.value, 6.2831855f * speed / 360.0f);
}

void World138134(ScriptValue* out, SCreature* c, u8 kind) {
    SCreatureList (WorldWatchers::*get)();
    if (kind) {
        get = &WorldWatchers::World1382E0;
    } else {
        get = &WorldWatchers::World1382A4;
    }
    ScriptObject* obj = CheckScriptZero(out);
    SCreatureList list = (((WorldWatchers*)c)->*get)();
    int n = 0;
    for (SCreatureListIter it(&list); !it.IsEnd(); ++it) {
        SetScriptElement(obj, n, ScriptValue::Make(ScriptRawOf(&(*it)->mScriptObj)));
        n++;
    }
    SetCount(obj, n);
}

SCreatureList WorldWatchers::World1382A4() {
    return GetWatchers(1);
}

SCreatureList WorldWatchers::World1382E0() {
    return GetWatchers(2);
}

int World13831C(int p0) {
    int t0 = SBC_11AA24();
    return SBC_138134(p0, t0, 0);
}

int World13835C(int p0) {
    int t0 = SBC_11AA24();
    return SBC_138134(p0, t0, 1);
}

int World13839C(int p0, f32 fp0) {
    int t0 = SBC_14A310(p0);
    return SBC_B1ECC(SBC_11AA24(), t0, (void*)SBC_B211C, fp0);
}

int World1383EC(int p0, f32 fp0) {
    int t0 = SBC_14A310(p0);
    return SBC_B1ECC(SBC_11AA24(), t0, (void*)SBC_B213C, fp0);
}

int World13843C(int p0, f32 fp0) {
    int t0 = SBC_14A310(p0);
    return SBC_B1ECC(SBC_11AA24(), t0, (void*)SBC_B2168, fp0);
}

int World13848C(int p0, int p1, f32 fp0) {
    int t0 = SBC_14A310(p0);
    return SBC_BB650(SBC_BD92C(SBC_11AA24()), t0, (u8)(p1 != 0), fp0);
}

void World1384F0(ScriptValue* out, int self) {
    ScriptObject* obj = CheckScriptZero(out);
    WorldKeyB(CurrentWorld13C())->NearChain((struct ScriptObject*)obj, (bool)self, 100000.0f);
}

int World138550(int p0, int p1) {
    int t0 = SBC_14A310(p0);
    return SBC_BB79C(SBC_BD92C(SBC_11AA24()), t0, (u8)(p1 != 0));
}

bool World1385A4(f32 fp0) {
    bool r = (u8)(SBC_B2194(SBC_11AA24(), fp0)) != 0; return r;
}

void World1385E4(s8* arg0) {
    SBC_B0DA4((void*)(((void*)SBC_11AA24())), (s8*)(arg0));
}

int World138618(int p0) {
    return SBC_B0E5C(SBC_11AA24(), p0, 0);
}

int World138650(int p0) {
    return SBC_B0E5C(SBC_11AA24(), p0, 1);
}

int World138688(int p0) {
    return SBC_B0F10(SBC_11AA24(), p0);
}

int World1386BC() {
    return SBC_B0FC8(SBC_11AA24());
}

void World1386E0() {
    int t0 = SBC_11AA24();
    SBC_A341C(*(int*)((u8*)t0 + 0x110));
    u16 l0 = *(u16*)((u8*)t0 + 0x0);
    if ((u8)SBC_A35EC(430)) {
#ifdef MODULE_SERVER
        ((VT0*)SBD_4ACB8)->v10(l0);
#else
        SBC_80018A94(SBD_4ACB8, (s16)l0);
#endif
        SBC_A3668();
    }
#ifdef MODULE_SERVER
    gActingList.mHandler.Remove(*(u16*)((u8*)t0 + 0x0));
#endif
}

void World138740() {
    int t0 = SBC_11AA24();
    SBC_A341C(*(int*)((u8*)t0 + 0x110));
    u16 l0 = *(u16*)((u8*)t0 + 0x0);
    if ((u8)SBC_A35EC(429)) {
#ifdef MODULE_SERVER
        ((VT0*)SBD_4ACB8)->v10(l0);
#else
        SBC_80018A94(SBD_4ACB8, (s16)l0);
#endif
        SBC_A3668();
    }
#ifdef MODULE_SERVER
    gActingList.mHandler.CreatureCall9(*(u16*)((u8*)t0 + 0x0));
#endif
}

int World1387A0(int p0, int p1) {
    return SBC_B1478(SBC_11AA24(), (u8)(p0 != 0), (u8)(p1 != 0));
}

void World1387F4(s8* arg0) {
    SBC_B10AC((void*)(((void*)SBC_11AA24())), (s8*)(arg0));
}

AmeZone* World138828() {
    SZone* zone = CurrentWorld13C()->mZone;
    return !zone ? 0 : &zone->mScript;
}

int World138864() {
#ifdef MODULE_SERVER
    return *(int*)((u8*)*(int*)((u8*)SBC_11AA24() + 0x110) + 0x104);
#else
    return *(int*)((u8*)*(int*)((u8*)SBC_11AA24() + 0x110) + 0xC0);
#endif
}

int World13888C(int p0) {
    return SBC_B0C68(SBC_11AA24(), (u8)(p0 != 0));
}

int World1388C8() {
    return ((VT54*)SBC_11AA24())->v144(SBD_A8FBC, 10);
}

int World138908() {
    return ((VT54*)SBC_11AA24())->v144(SBD_A8FBC, 5);
}

int World138948() {
    return ((VT54*)SBC_11AA24())->v144(SBD_A8FBC, 20);
}

int World138988() {
    return ((VT54*)SBC_11AA24())->v148();
}

bool World1389B8() {
    int var_r3;
    void** temp_r3;

    temp_r3 = M2C_FIELD(((void*)SBC_11AA24()), void ***, 0x244);
    if (temp_r3 != NULL) {
        var_r3 = ((M2CV_0_14__int*)(temp_r3))->f();
    } else {
        var_r3 = 0;
    }
    return var_r3 == 2;
}

void World138A08() {
    void* world = (void*)SBC_11AA24();
    if ((s16) M2C_FIELD(world, s16 *, 0xE) == 0) {
        SBC_ABCEC((int)world);
    }
}

int World138A38() {
    return SBC_B1908(SBC_11AA24());
}

int World138A5C(int p0) {
    int t0 = SBC_11AA24();
    int t2 = SBC_C388C(SBC_11EA74(p0));
    return SBC_B1BA4(t0, SBD_A8FBC, t2);
}

void World138AB8(f32 x, f32 y) {
    SCreature* c = CurrentWorld13C();
    Vec2 to;
    to.x = x;
    to.y = y;
    World13689C(c);
    c->StartMove(new (c) MoveAlgorithmTowardPoint(c, &to));
}

void World138B34(f32 fp0, f32 fp1, f32 fp2) {
    SBC_AF380(SBC_11AA24(), fp2);
    SBC_138AB8(fp0, fp1);
}

void World138B84(int point) {
    SCreature* c = CurrentWorld13C();
    SZone* zone = ScriptZone();
    if (!zone) {
        HANG();
    }
    Vec2 to;
    if (!RouteRandomPoint(((Camera*)zone)->GetField(), point, &to)) {
        HANG();
    }
    World13689C(c);
    c->StartMove(new (c) MoveAlgorithmTowardPoint(c, &to));
}

void World138C30(int p0, f32 fp0) {
    SBC_AF380(SBC_11AA24(), fp0);
    SBC_138B84(p0);
}

void World138C78(void* obj) {
    SCreature* c = CurrentWorld13C();
    if (obj) {
        SCreature* target = WorldLookup(obj);
        World13689C(c);
        c->StartMove(new (c) MoveAlgorithmTowardCreature(c, target, 100000.0f, 0.5f));
    }
}

void World138D10(void* obj, f32 scale) {
    SCreature* c = CurrentWorld13C();
    if (obj) {
        c->SetM30Scaled(scale);
        World138C78(obj);
    }
}

void World138D60(void* obj) {
    SCreature* c = CurrentWorld13C();
    if (obj) {
        SCreature* target = WorldLookup(obj);
        World13689C(c);
        c->StartMove(new (c) MoveAlgorithmTowardCreature(c, target, -1.0f, 0.5f));
    }
}

void World138DF8(void* obj) {
    SCreature* c = CurrentWorld13C();
    World13689C(c);
    SCreature* target = WorldLookup(obj);
    c->StartMove(new (c) MoveAlgorithmTowardCreature(c, target, -1.0f, 18.0f - c->mRadius));
}

void World138E84(f32 radius) {
    SCreature* c = CurrentWorld13C();
    World13689C(c);
    c->StartMove(new (c) MoveAlgorithmWandering(c, radius));
}

void World138EEC(f32 fp0, f32 fp1) {
    SBC_AF380(SBC_11AA24(), fp1);
    SBC_138E84(fp0);
}

void World138F34(f32 radius, f32 watchRange, f32 lookRange) {
    SCreature* c = CurrentWorld13C();
    World13689C(c);
    c->StartMove(new (c) MoveAlgorithmWandering(c, radius, watchRange, lookRange));
}

void World138FB4(f32 fp0, f32 fp1, f32 fp2, f32 fp3) {
    SBC_AF380(SBC_11AA24(), fp3);
    SBC_138F34(fp0, fp1, fp2);
}

void World13900C() {
    SCreature* c = CurrentWorld13C();
    c->StartMove(new (c) MoveAlgorithmRunAway(c, 0x46));
}

void World139068(f32 fp0) {
    SBC_AF380(SBC_11AA24(), fp0);
    SBC_13900C();
}

void World1390A0() {
    SCreature* c = CurrentWorld13C();
    c->StartMove(new (c) MoveAlgorithmNull(c));
}

void World13910C(f32 range, f32 watchRange) {
    SCreature* c = CurrentWorld13C();
    c->StartMove(new (c) MoveAlgorithmWatch(c, range, watchRange));
}

void World139184(f32 seconds, const char* method) {
    SCreature* c = CurrentWorld13C();
    c->StartMove(new (c) MoveAlgorithmMethodTimer(c, 30.0f * seconds, method));
}

void World139218(void* obj) {
    SCreature* leader;
    SCreature* c = CurrentWorld13C();
    if (obj) {
        leader = WorldLookup(obj);
        World13689C(c);
        SPlayer* p = WorldKeyB(leader);
        if (p->mZone) {
            c->StartMove(new (c) MoveAlgorithmFollow(c, p));
        }
    }
}

void World1392B4(void* obj, f32 range) {
    SCreature* c = CurrentWorld13C();
    if (!obj) {
        HANG();
    }
    SCreature* target = WorldLookup(obj);
    c->StartMove(new (c) MoveAlgorithmAttention(c, range, target->mId));
}

void World139340(f32 x, f32 y) {
    SCreature* c = CurrentWorld13C();
    c->SetMove(new (c) MoveAlgorithmMoveTo(c, &Vec2(x, y)));
}

void World1393BC(int point) {
    Vec2 to;
    if (!RouteRandomPoint(((Camera*)CurrentWorld13C()->mZone)->GetField(), point, &to)) {
        HANG();
    }
    World139340(to.x, to.y);
}

void World139414(f32 x, f32 y) {
    SCreature* c = CurrentWorld13C();
    c->SetMove(new (c) MoveAlgorithmMoveVia(c, &Vec2(x, y)));
}

void World139490(int point) {
    Vec2 to;
    if (!RouteRandomPoint(((Camera*)CurrentWorld13C()->mZone)->GetField(), point, &to)) {
        HANG();
    }
    World139414(to.x, to.y);
}

void World1394E8(f32 x, f32 y) {
    SCreature* c = CurrentWorld13C();
    c->SetMove(new (c) MoveAlgorithmSlide(c, &Vec2(x, y)));
}

void World139564(int point) {
    SCreature* c = CurrentWorld13C();
    Vec2 to;
    if (!RouteRandomPoint(((Camera*)c->mZone)->GetField(), point, &to)) {
        HANG();
    }
    c->SetMove(new (c) MoveAlgorithmSlide(c, &to));
}

void World1395E8(f32 dx, f32 dy) {
    SCreature* c = CurrentWorld13C();
    Vec2 to(c->mPos.x + dx, c->mPos.y + dy);
    c->SetMove(new (c) MoveAlgorithmSlide(c, &to));
}

void World139684(f32 distance) {
    SCreature* c = CurrentWorld13C();
    Vec2 to = c->mPos;
    StepAlongAnglePtr(&to, &c->mFacing, distance);
    if (distance > 0.0f) {
        c->SetMove(new (c) MoveAlgorithmMoveTo(c, &to));
    } else {
        c->SetMove(new (c) MoveAlgorithmBackTo(c, &to));
    }
}

void World139750(f32 distance) {
    SCreature* c = CurrentWorld13C();
    Vec2 to = c->mPos;
    StepAlongAnglePtr(&to, &c->mFacing, distance);
    c->SetMove(new (c) MoveAlgorithmSlide(c, &to));
}

void World1397DC(f32 distance) {
    SCreature* c = CurrentWorld13C();
    Vec2 to = c->mPos;
    f32 back = NormalizeAngle(3.1415927f + c->mFacing);
    StepAlongAnglePtr(&to, &back, distance);
    c->SetMove(new (c) MoveAlgorithmBackTo(c, &to));
}

void World139880() {
    SCreature* c = CurrentWorld13C();
    c->SetMove(new (c) MoveAlgorithmNull(c));
}

u8 World1398EC() {
    void* temp_r3;

    temp_r3 = M2C_FIELD(((void*)SBC_11AA24()), void **, 0x26C);
    return (u8) (((M2CV_4_14__int*)(temp_r3))->f() == 0);
}

void World139928(int arg0) {
#ifdef MODULE_SERVER
    u16 temp_r31_2;
    void* temp_r31;

    temp_r31 = ((void*)SBC_11AA24());
    if (arg0 != 0) {
        M2C_FIELD(temp_r31, u8*, 0x22) = (u8) (M2C_FIELD(temp_r31, u8*, 0x22) | 4);
    } else {
        M2C_FIELD(temp_r31, u8*, 0x22) = (u8) (M2C_FIELD(temp_r31, u8*, 0x22) & 0xFFFFFFFB);
    }
    SBC_A341C((int)(M2C_FIELD(temp_r31, void**, 0x110)));
    temp_r31_2 = M2C_FIELD(temp_r31, u16*, 0);
    if (((u8)SBC_A35EC((int)(0x194))) != 0) {
        ((M2CV_0_10_u16_int*)((*(void***)&SBD_4ACB8)))->f(temp_r31_2);
        ((M2CV_0_20_s8_int*)((*(void***)&SBD_4ACB8)))->f(arg0);
        SBC_A3668();
    }

#else
    u16 temp_r31_2;
    void* temp_r31;

    temp_r31 = ((void*)SBC_11AA24());
    if (arg0 != 0) {
        M2C_FIELD(temp_r31, u8*, 0x22) = (u8) (M2C_FIELD(temp_r31, u8*, 0x22) | 4);
    } else {
        M2C_FIELD(temp_r31, u8*, 0x22) = (u8) (M2C_FIELD(temp_r31, u8*, 0x22) & 0xFFFFFFFB);
    }
    SBC_A341C((int)(M2C_FIELD(temp_r31, void**, 0x110)));
    temp_r31_2 = M2C_FIELD(temp_r31, u16*, 0);
    if (((u8)SBC_A35EC((int)(0x194))) != 0) {
        SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)((s16) temp_r31_2));
        SBC_80018A64((void*)((*(void**)&SBD_4ACB8)), (s8)(arg0));
        SBC_A3668();
    }

#endif
}

void World1399CC(int arg0) {
#ifdef MODULE_SERVER
    u16 temp_r31_2;
    void* temp_r31;

    temp_r31 = ((void*)SBC_11AA24());
    if (arg0 != 0) {
        M2C_FIELD(temp_r31, u8*, 0x22) = (u8) (M2C_FIELD(temp_r31, u8*, 0x22) | 8);
    } else {
        M2C_FIELD(temp_r31, u8*, 0x22) = (u8) (M2C_FIELD(temp_r31, u8*, 0x22) & 0xFFFFFFF7);
    }
    SBC_A341C((int)(M2C_FIELD(temp_r31, void**, 0x110)));
    temp_r31_2 = M2C_FIELD(temp_r31, u16*, 0);
    if (((u8)SBC_A35EC((int)(0x195))) != 0) {
        ((M2CV_0_10_u16_int*)((*(void***)&SBD_4ACB8)))->f(temp_r31_2);
        ((M2CV_0_20_s8_int*)((*(void***)&SBD_4ACB8)))->f(arg0);
        SBC_A3668();
    }

#else
    u16 temp_r31_2;
    void* temp_r31;

    temp_r31 = ((void*)SBC_11AA24());
    if (arg0 != 0) {
        M2C_FIELD(temp_r31, u8*, 0x22) = (u8) (M2C_FIELD(temp_r31, u8*, 0x22) | 8);
    } else {
        M2C_FIELD(temp_r31, u8*, 0x22) = (u8) (M2C_FIELD(temp_r31, u8*, 0x22) & 0xFFFFFFF7);
    }
    SBC_A341C((int)(M2C_FIELD(temp_r31, void**, 0x110)));
    temp_r31_2 = M2C_FIELD(temp_r31, u16*, 0);
    if (((u8)SBC_A35EC((int)(0x195))) != 0) {
        SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)((s16) temp_r31_2));
        SBC_80018A64((void*)((*(void**)&SBD_4ACB8)), (s8)(arg0));
        SBC_A3668();
    }

#endif
}

void World139A70(int on) {
    SCreature* c = CurrentWorld13C();
    bool b = on;
    u8 flag = b;
    SlotA it;
    it.Set(c);
    while (it.mPtr) {
        it.Get()->SetFlag22x10(flag);
        ((CreatureRef*)&it)->Refresh();
    }
}

int World139AE0(int p0) {
    return SBC_AA438(SBC_11AA24(), (u8)(p0 != 0));
}

int World139B1C() {
    return ((u8) M2C_FIELD(((void*)SBC_11AA24()), u8 *, 0x22) >> 4U) & 1;
}

int World139B44(int p0) {
    int t0 = SBC_11AA24();
    int t1 = SBC_11EA74(p0);
    return (u8)(SBC_1EB00(t0, (int)((u8*)t1 + 0x28)));
}

void World139B94(int arg0, int arg1, int arg_sp0) {
#ifdef MODULE_SERVER
    u16 temp_r31_2;
    void* temp_r31;

    temp_r31 = ((void*)SBC_11AA24());
    if (arg0 >= 0x15) {
loop_1:
        goto loop_1;
    }
    if (arg1 < 0) {
        M2C_FIELD(temp_r31, s8*, 0x161) = arg0;
    } else {
        M2C_FIELD(temp_r31, s8*, 0x161) = -1;
    }
    SBC_A341C((int)(M2C_FIELD(temp_r31, void**, 0x110)));
    temp_r31_2 = M2C_FIELD(temp_r31, u16*, 0);
    if (((u8)SBC_A35EC((int)(0x1E0))) != 0) {
        ((M2CV_0_10_u16_int*)((*(void***)&SBD_4ACB8)))->f(temp_r31_2);
        ((M2CV_0_20_s8_int*)((*(void***)&SBD_4ACB8)))->f(arg0);
        ((M2CV_0_24_s16_int*)((*(void***)&SBD_4ACB8)))->f(arg1);
        SBC_A3668();
    }

#else
    u16 temp_r31_2;
    void* temp_r31;

    temp_r31 = ((void*)SBC_11AA24());
    if (arg0 >= 0x15) {
loop_1:
        goto loop_1;
    }
    if (arg1 < 0) {
        M2C_FIELD(temp_r31, s8*, 0x161) = arg0;
    } else {
        M2C_FIELD(temp_r31, s8*, 0x161) = -1;
    }
    SBC_A341C((int)(M2C_FIELD(temp_r31, void**, 0x110)));
    temp_r31_2 = M2C_FIELD(temp_r31, u16*, 0);
    if (((u8)SBC_A35EC((int)(0x1E0))) != 0) {
        SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)((s16) temp_r31_2));
        SBC_80018A64((void*)((*(void**)&SBD_4ACB8)), (s8)(arg0));
        SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)(arg1));
        SBC_A3668();
    }

#endif
}

void World139C50() {
#ifdef MODULE_SERVER
    u16 temp_r31;
    void* temp_r3;

    temp_r3 = ((void*)SBC_11AA24());
    M2C_FIELD(temp_r3, s8*, 0x161) = -1;
    SBC_A341C((int)(M2C_FIELD(temp_r3, void**, 0x110)));
    temp_r31 = M2C_FIELD(temp_r3, u16*, 0);
    if (((u8)SBC_A35EC((int)(0x1E1))) != 0) {
        ((M2CV_0_10_u16_int*)((*(void***)&SBD_4ACB8)))->f(temp_r31);
        SBC_A3668();
    }

#else
    u16 temp_r31;
    void* temp_r3;

    temp_r3 = ((void*)SBC_11AA24());
    M2C_FIELD(temp_r3, s8*, 0x161) = -1;
    SBC_A341C((int)(M2C_FIELD(temp_r3, void**, 0x110)));
    temp_r31 = M2C_FIELD(temp_r3, u16*, 0);
    if (((u8)SBC_A35EC((int)(0x1E1))) != 0) {
        SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)((s16) temp_r31));
        SBC_A3668();
    }

#endif
}

void World139CB8(u8 arg0, int arg1, int arg2, int arg_sp0) {
#ifdef MODULE_SERVER
    u16 temp_r31_2;
    void* temp_r31;

    temp_r31 = ((void*)SBC_11AA24());
    if (arg1 < 0) {
loop_1:
        goto loop_1;
    }
    if (arg2 < 0) {
loop_3:
        goto loop_3;
    }
    SBC_A341C((int)(M2C_FIELD(temp_r31, void**, 0x110)));
    temp_r31_2 = M2C_FIELD(temp_r31, u16*, 0);
    if (((u8)SBC_A35EC((int)(0x1E2))) != 0) {
        ((M2CV_0_10_u16_int*)((*(void***)&SBD_4ACB8)))->f(temp_r31_2);
        ((M2CV_0_C_u8_int*)((*(void***)&SBD_4ACB8)))->f((u8)(s8)arg0);
        ((M2CV_0_24_s16_int*)((*(void***)&SBD_4ACB8)))->f(arg1);
        ((M2CV_0_24_s16_int*)((*(void***)&SBD_4ACB8)))->f(arg2);
        SBC_A3668();
    }

#else
    u16 temp_r31_2;
    void* temp_r31;

    temp_r31 = ((void*)SBC_11AA24());
    if (arg1 < 0) {
loop_1:
        goto loop_1;
    }
    if (arg2 < 0) {
loop_3:
        goto loop_3;
    }
    SBC_A341C((int)(M2C_FIELD(temp_r31, void**, 0x110)));
    temp_r31_2 = M2C_FIELD(temp_r31, u16*, 0);
    if (((u8)SBC_A35EC((int)(0x1E2))) != 0) {
        SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)((s16) temp_r31_2));
        SBC_80018A7C((int)((*(void**)&SBD_4ACB8)), (u8)(arg0));
        SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)(arg1));
        SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)(arg2));
        SBC_A3668();
    }

#endif
}

void World139D80(int arg0) {
#ifdef MODULE_SERVER
    u8 temp_r31;
    u16 temp_r30;
    void* temp_r3;

    temp_r3 = ((void*)SBC_11AA24());
    M2C_FIELD(temp_r3, int*, 0x44) = arg0;
    SBC_A341C((int)(M2C_FIELD(temp_r3, void**, 0x110)));
    temp_r30 = M2C_FIELD(temp_r3, u16*, 0);
    temp_r31 = (u8) M2C_FIELD(temp_r3, int*, 0x44);
    if (((u8)SBC_A35EC((int)(0x1E3))) != 0) {
        ((M2CV_0_10_u16_int*)((*(void***)&SBD_4ACB8)))->f(temp_r30);
        ((M2CV_0_C_u8_int*)((*(void***)&SBD_4ACB8)))->f(temp_r31);
        SBC_A3668();
    }

#else
    u16 temp_r31;
    u8 temp_r30;
    void* temp_r3;

    temp_r3 = ((void*)SBC_11AA24());
    M2C_FIELD(temp_r3, int*, 0x44) = arg0;
    SBC_A341C((int)(M2C_FIELD(temp_r3, void**, 0x110)));
    temp_r31 = M2C_FIELD(temp_r3, u16*, 0);
    temp_r30 = (u8) M2C_FIELD(temp_r3, int*, 0x44);
    if (((u8)SBC_A35EC((int)(0x1E3))) != 0) {
        SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)((s16) temp_r31));
        SBC_80018A7C((int)((*(void**)&SBD_4ACB8)), (u8)(temp_r30));
        SBC_A3668();
    }

#endif
}

void World139E0C() {
#ifdef MODULE_SERVER
    u8 temp_r31;
    u16 temp_r30;
    void* temp_r3;

    temp_r3 = ((void*)SBC_11AA24());
    M2C_FIELD(temp_r3, int*, 0x44) = 0xFF;
    SBC_A341C((int)(M2C_FIELD(temp_r3, void**, 0x110)));
    temp_r30 = M2C_FIELD(temp_r3, u16*, 0);
    temp_r31 = (u8) M2C_FIELD(temp_r3, int*, 0x44);
    if (((u8)SBC_A35EC((int)(0x1E3))) != 0) {
        ((M2CV_0_10_u16_int*)((*(void***)&SBD_4ACB8)))->f(temp_r30);
        ((M2CV_0_C_u8_int*)((*(void***)&SBD_4ACB8)))->f(temp_r31);
        SBC_A3668();
    }

#else
    u16 temp_r31;
    u8 temp_r30;
    void* temp_r3;

    temp_r3 = ((void*)SBC_11AA24());
    M2C_FIELD(temp_r3, int*, 0x44) = 0xFF;
    SBC_A341C((int)(M2C_FIELD(temp_r3, void**, 0x110)));
    temp_r31 = M2C_FIELD(temp_r3, u16*, 0);
    temp_r30 = (u8) M2C_FIELD(temp_r3, int*, 0x44);
    if (((u8)SBC_A35EC((int)(0x1E3))) != 0) {
        SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)((s16) temp_r31));
        SBC_80018A7C((int)((*(void**)&SBD_4ACB8)), (u8)(temp_r30));
        SBC_A3668();
    }

#endif
}

int World139E98(int p0) {
    return SBC_B22B8(SBC_11AA24(), (u8)(p0 != 0));
}

void World139ED4() {
#ifdef MODULE_SERVER
    int t0 = SBC_11AA24();
    SBC_A341C(*(int*)((u8*)t0 + 0x110));
    u16 l0 = *(u16*)((u8*)t0 + 0x0);
    if ((u8)SBC_A35EC(486)) {
        ((VT0*)SBD_4ACB8)->v10(l0);
        SBC_A3668();
    }
#else
    int t0 = SBC_11AA24();
    SBC_A341C(*(int*)((u8*)t0 + 0x110));
    u16 l0 = *(u16*)((u8*)t0 + 0x0);
    if ((u8)SBC_A35EC(486)) {
        SBC_80018A94(SBD_4ACB8, (s16)l0);
        SBC_A3668();
    }
#endif
}

void World139F34(int arg0, int arg1, u32 arg2, u8 arg3, u8 arg4, u8 arg5, u8 arg6, int arg7, f32 farg0) {
    u16 temp_r26_2;
    void* temp_r26;

    temp_r26 = ((void*)SBC_11AA24());
    if (arg0 < 0) {
loop_1:
        goto loop_1;
    }
    if (arg1 < 0) {
loop_3:
        goto loop_3;
    }
    SBC_A341C((int)(M2C_FIELD(temp_r26, void**, 0x110)));
    temp_r26_2 = M2C_FIELD(temp_r26, u16*, 0);
    if (((u8)SBC_A35EC((int)(0x1E7))) != 0) {
#ifdef MODULE_SERVER
        WSTREAM->W16(temp_r26_2);
        WSTREAM->W32(arg2);
        WSTREAM->S16(arg0);
        WSTREAM->S16(arg1);
        WSTREAM->F32(farg0);
        WSTREAM->U8((u8)(s8)arg4);
        WSTREAM->U8((u8)(s8)arg5);
        WSTREAM->U8((u8)(s8)arg6);
        WSTREAM->U8((u8)(s8)arg3);
        WSTREAM->S8(arg7);
        WSTREAM->S8(0);
#else
        SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)((s16) temp_r26_2));
        SBC_80018ACC((int)((*(void**)&SBD_4ACB8)), (int)(arg2));
        SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)(arg0));
        SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)(arg1));
        SBC_80018B2C((int)((*(void**)&SBD_4ACB8)), (f32)(farg0));
        SBC_80018A7C((int)((*(void**)&SBD_4ACB8)), (u8)(arg4));
        SBC_80018A7C((int)((*(void**)&SBD_4ACB8)), (u8)(arg5));
        SBC_80018A7C((int)((*(void**)&SBD_4ACB8)), (u8)(arg6));
        SBC_80018A7C((int)((*(void**)&SBD_4ACB8)), (u8)(arg3));
        SBC_80018A64((void*)((*(void**)&SBD_4ACB8)), (s8)(arg7));
        SBC_80018A64((void*)((*(void**)&SBD_4ACB8)), (s8)(0));
#endif
        SBC_A3668();
    }
}

int World13A0A8() {
    return SBC_AFCFC(SBC_11AA24(), 1);
}

int World13A0D0() {
    return SBC_AFCFC(SBC_11AA24(), 0);
}

int World13A0F8() {
    return SBC_AFD9C(SBC_11AA24());
}

void World13A11C(u32 arg0) {
    int world = SBC_11AA24();
    if (arg0 < 0xFU) {
        SBC_AD178(world, (u32)(arg0));
    }
}

void World13A158(u32 arg0) {
    int world = SBC_11AA24();
    if (arg0 < 0xFU) {
        SBC_AD20C(world, (u32)(arg0));
    }
}

int World13A194(int p0) {
    return SBC_AFE04(SBC_11AA24(), (u8)(p0 != 0));
}

int World13A1D0(int p0) {
    return SBC_AFEA4(SBC_11AA24(), (u8)(p0 != 0));
}

int World13A20C(int p0) {
    return SBC_AFF44(SBC_11AA24(), (u8)(p0 != 0));
}

int World13A248(int p0) {
    return SBC_AFFE4(SBC_11AA24(), (u8)(p0 != 0));
}

int World13A284(int p0) {
    return SBC_B0084(SBC_11AA24(), (u8)(p0 != 0), 0);
}

int World13A2C4() {
    return ((u8) M2C_FIELD(((void*)SBC_11AA24()), u8 *, 0x22) >> 6U) & 1;
}

int World13A2EC(int p0, f32 fp0) {
    int t0 = SBC_11AA24();
    return SBC_AEF70(t0, (int)((u8*)t0 + 0x28), (s16)p0, 0, fp0);
}

void World13A338(int motion, f32 speed, f32 x, f32 y) {
    SCreature* c = CurrentWorld13C();
    Vec2 to;
    to.x = x;
    to.y = y;
    c->MoveTo(&to, motion, 1, speed);
}

void World13A39C(int motion, f32 speed, f32 dx, f32 dy) {
    SCreature* c = CurrentWorld13C();
    Vec2 to(c->mPos.x + dx, c->mPos.y + dy);
    c->MoveTo(&to, motion, 1, speed);
}

void World13A430(s16 arg0, u16 arg1, f32 farg0) {
    int sp8;
    void* temp_r3;

    temp_r3 = ((void*)SBC_11AA24());
    if (SBC_18240(SBC_B1AC((int)(M2C_FIELD(temp_r3, void**, 0x110))), (u16)(arg1), (int*)(&sp8)) == 0) {
loop_1:
        goto loop_1;
    }
    SBC_AEF70((int)(temp_r3), (int)(&sp8), (s16)(arg0), (int)(1), (f32)(farg0));
}

void World13A4B0(int motion, f32 speed, f32 dx, f32 dy) {
    SCreature* c = CurrentWorld13C();
    Vec2 to(c->mPos.x + dx, c->mPos.y + dy);
    c->MoveTo(&to, motion, 0, speed);
}

void World13A544(s16 arg0, u16 arg1, f32 farg0) {
    int sp8;
    void* temp_r3;

    temp_r3 = ((void*)SBC_11AA24());
    if (SBC_18240(SBC_B1AC((int)(M2C_FIELD(temp_r3, void**, 0x110))), (u16)(arg1), (int*)(&sp8)) == 0) {
loop_1:
        goto loop_1;
    }
    SBC_AEF70((int)(temp_r3), (int)(&sp8), (s16)(arg0), (int)(0), (f32)(farg0));
}

void World13A5C4() {
#ifdef MODULE_SERVER
    int t0 = SBC_11AA24();
    SBC_A341C(*(int*)((u8*)t0 + 0x110));
    u16 l0 = *(u16*)((u8*)t0 + 0x0);
    if ((u8)SBC_A35EC(495)) {
        ((VT0*)SBD_4ACB8)->v10(l0);
        SBC_A3668();
    }
#else
    int t0 = SBC_11AA24();
    SBC_A341C(*(int*)((u8*)t0 + 0x110));
    u16 l0 = *(u16*)((u8*)t0 + 0x0);
    if ((u8)SBC_A35EC(495)) {
        SBC_80018A94(SBD_4ACB8, (s16)l0);
        SBC_A3668();
    }
#endif
}

void World13A624(int p0, f32 fp0, f32 fp1, f32 fp2) {
#ifdef MODULE_SERVER
    int t0 = SBC_11AA24();
    SBC_A341C(*(int*)((u8*)t0 + 0x110));
    u16 l0 = *(u16*)((u8*)t0 + 0x0);
    if ((u8)SBC_A35EC(496)) {
        ((VT0*)SBD_4ACB8)->v10(l0);
        ((VT0*)SBD_4ACB8)->v14(p0);
        ((VT0*)SBD_4ACB8)->v18(fp0);
        ((VT0*)SBD_4ACB8)->v18(fp1);
        ((VT0*)SBD_4ACB8)->v18(fp2);
        SBC_A3668();
    }
#else
    int t0 = SBC_11AA24();
    SBC_A341C(*(int*)((u8*)t0 + 0x110));
    u16 l0 = *(u16*)((u8*)t0 + 0x0);
    if ((u8)SBC_A35EC(496)) {
        SBC_80018A94(SBD_4ACB8, (s16)l0);
        SBC_80018ACC(SBD_4ACB8, p0);
        SBC_80018B2C(SBD_4ACB8, fp0);
        SBC_80018B2C(SBD_4ACB8, fp1);
        SBC_80018B2C(SBD_4ACB8, fp2);
        SBC_A3668();
    }
#endif
}

void World13A6FC(int arg0, f32 farg0) {
    if (arg0 < 0) {
loop_1:
        goto loop_1;
    }
    SBC_AF12C((int)(((void*)SBC_11AA24())), (int)(arg0), (int)(0U), (int)(0), (f32)(farg0), (f32)(0.0f), (f32)(0.0f));
}

void World13A768(int arg0, f32 farg0, f32 farg1) {
    if (arg0 < 0) {
loop_1:
        goto loop_1;
    }
    SBC_AF12C((int)(((void*)SBC_11AA24())), (int)(arg0), (int)(0U), (int)(0), (f32)(farg0), (f32)(0.0f), (f32)(farg1));
}

int World13A7E4(f32 fp0, f32 fp1, f32 fp2) {
    return SBC_AF12C(SBC_11AA24(), -1, 0, 0, fp0, fp1, fp2);
}

void World13A83C(int arg0, int arg1) {
    if (arg0 < 0) {
loop_1:
        goto loop_1;
    }
    SBC_AF12C((int)(((void*)SBC_11AA24())), (int)(arg0), (int)(1U), (int)(arg1), (f32)(5.0f), (f32)(0.0f), (f32)(0.0f));
}

void World13A8A4(int arg0, f32 farg0, f32 farg1) {
#ifdef MODULE_SERVER
    u16 temp_r31_2;
    void* temp_r31;

    temp_r31 = ((void*)SBC_11AA24());
    if (arg0 < 0) {
        M2C_FIELD(temp_r31, s8*, 0x162) = 1;
        M2C_FIELD(temp_r31, f32*, 0x58) = farg0;
        M2C_FIELD(temp_r31, f32*, 0x5C) = farg1;
    } else {
        M2C_FIELD(temp_r31, s8*, 0x162) = 0;
    }
    SBC_A341C((int)(M2C_FIELD(temp_r31, void**, 0x110)));
    temp_r31_2 = M2C_FIELD(temp_r31, u16*, 0);
    if (((u8)SBC_A35EC((int)(0x1EC))) != 0) {
        ((M2CV_0_10_u16_int*)((*(void***)&SBD_4ACB8)))->f(temp_r31_2);
        ((M2CV_0_18_f32_int*)((*(void***)&SBD_4ACB8)))->f(farg0);
        ((M2CV_0_18_f32_int*)((*(void***)&SBD_4ACB8)))->f(farg1);
        ((M2CV_0_24_s16_int*)((*(void***)&SBD_4ACB8)))->f(arg0);
        SBC_A3668();
    }

#else
    u16 temp_r31_2;
    void* temp_r31;

    temp_r31 = ((void*)SBC_11AA24());
    if (arg0 < 0) {
        M2C_FIELD(temp_r31, s8*, 0x162) = 1;
        M2C_FIELD(temp_r31, f32*, 0x58) = farg0;
        M2C_FIELD(temp_r31, f32*, 0x5C) = farg1;
    } else {
        M2C_FIELD(temp_r31, s8*, 0x162) = 0;
    }
    SBC_A341C((int)(M2C_FIELD(temp_r31, void**, 0x110)));
    temp_r31_2 = M2C_FIELD(temp_r31, u16*, 0);
    if (((u8)SBC_A35EC((int)(0x1EC))) != 0) {
        SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)((s16) temp_r31_2));
        SBC_80018B2C((int)((*(void**)&SBD_4ACB8)), (f32)(farg0));
        SBC_80018B2C((int)((*(void**)&SBD_4ACB8)), (f32)(farg1));
        SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)(arg0));
        SBC_A3668();
    }

#endif
}

void World13A988(int arg0, f32 farg0, f32 farg1) {
#ifdef MODULE_SERVER
    u16 temp_r31_2;
    void* temp_r31;

    temp_r31 = ((void*)SBC_11AA24());
    if (arg0 < 0) {
        M2C_FIELD(temp_r31, s8*, 0x162) = 2;
        M2C_FIELD(temp_r31, f32*, 0x58) = farg0;
        M2C_FIELD(temp_r31, f32*, 0x5C) = farg1;
    } else {
        M2C_FIELD(temp_r31, s8*, 0x162) = 0;
    }
    SBC_A341C((int)(M2C_FIELD(temp_r31, void**, 0x110)));
    temp_r31_2 = M2C_FIELD(temp_r31, u16*, 0);
    if (((u8)SBC_A35EC((int)(0x1ED))) != 0) {
        ((M2CV_0_10_u16_int*)((*(void***)&SBD_4ACB8)))->f(temp_r31_2);
        ((M2CV_0_18_f32_int*)((*(void***)&SBD_4ACB8)))->f(farg0);
        ((M2CV_0_18_f32_int*)((*(void***)&SBD_4ACB8)))->f(farg1);
        ((M2CV_0_24_s16_int*)((*(void***)&SBD_4ACB8)))->f(arg0);
        SBC_A3668();
    }

#else
    u16 temp_r31_2;
    void* temp_r31;

    temp_r31 = ((void*)SBC_11AA24());
    if (arg0 < 0) {
        M2C_FIELD(temp_r31, s8*, 0x162) = 2;
        M2C_FIELD(temp_r31, f32*, 0x58) = farg0;
        M2C_FIELD(temp_r31, f32*, 0x5C) = farg1;
    } else {
        M2C_FIELD(temp_r31, s8*, 0x162) = 0;
    }
    SBC_A341C((int)(M2C_FIELD(temp_r31, void**, 0x110)));
    temp_r31_2 = M2C_FIELD(temp_r31, u16*, 0);
    if (((u8)SBC_A35EC((int)(0x1ED))) != 0) {
        SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)((s16) temp_r31_2));
        SBC_80018B2C((int)((*(void**)&SBD_4ACB8)), (f32)(farg0));
        SBC_80018B2C((int)((*(void**)&SBD_4ACB8)), (f32)(farg1));
        SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)(arg0));
        SBC_A3668();
    }

#endif
}

void World13AA6C() {
#ifdef MODULE_SERVER
    u16 temp_r31;
    void* temp_r3;

    temp_r3 = ((void*)SBC_11AA24());
    M2C_FIELD(temp_r3, s8*, 0x162) = 0;
    SBC_A341C((int)(M2C_FIELD(temp_r3, void**, 0x110)));
    temp_r31 = M2C_FIELD(temp_r3, u16*, 0);
    if (((u8)SBC_A35EC((int)(0x1EE))) != 0) {
        ((M2CV_0_10_u16_int*)((*(void***)&SBD_4ACB8)))->f(temp_r31);
        SBC_A3668();
    }

#else
    u16 temp_r31;
    void* temp_r3;

    temp_r3 = ((void*)SBC_11AA24());
    M2C_FIELD(temp_r3, s8*, 0x162) = 0;
    SBC_A341C((int)(M2C_FIELD(temp_r3, void**, 0x110)));
    temp_r31 = M2C_FIELD(temp_r3, u16*, 0);
    if (((u8)SBC_A35EC((int)(0x1EE))) != 0) {
        SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)((s16) temp_r31));
        SBC_A3668();
    }

#endif
}

void World13AAD4(f32 fp0) {
#ifdef MODULE_SERVER
    int t0 = SBC_11AA24();
    SBC_A341C(*(int*)((u8*)t0 + 0x110));
    u16 l0 = *(u16*)((u8*)t0 + 0x0);
    if ((u8)SBC_A35EC(490)) {
        ((VT0*)SBD_4ACB8)->v10(l0);
        ((VT0*)SBD_4ACB8)->v18(fp0);
        SBC_A3668();
    }
#else
    int t0 = SBC_11AA24();
    SBC_A341C(*(int*)((u8*)t0 + 0x110));
    u16 l0 = *(u16*)((u8*)t0 + 0x0);
    if ((u8)SBC_A35EC(490)) {
        SBC_80018A94(SBD_4ACB8, (s16)l0);
        SBC_80018B2C(SBD_4ACB8, fp0);
        SBC_A3668();
    }
#endif
}

void World13AB54(int p0, f32 fp0, f32 fp1) {
#ifdef MODULE_SERVER
    int t0 = SBC_11AA24();
    SBC_A341C(*(int*)((u8*)t0 + 0x110));
    u16 l0 = *(u16*)((u8*)t0 + 0x0);
    if ((u8)SBC_A35EC(491)) {
        ((VT0*)SBD_4ACB8)->v10(l0);
        ((VT0*)SBD_4ACB8)->v28(p0);
        ((VT0*)SBD_4ACB8)->v18(fp0);
        ((VT0*)SBD_4ACB8)->v18(fp1);
        SBC_A3668();
    }
#else
    int t0 = SBC_11AA24();
    SBC_A341C(*(int*)((u8*)t0 + 0x110));
    u16 l0 = *(u16*)((u8*)t0 + 0x0);
    if ((u8)SBC_A35EC(491)) {
        SBC_80018A94(SBD_4ACB8, (s16)l0);
        SBC_80018ACC(SBD_4ACB8, p0);
        SBC_80018B2C(SBD_4ACB8, fp0);
        SBC_80018B2C(SBD_4ACB8, fp1);
        SBC_A3668();
    }
#endif
}

void World13AC14(int p0, int p1, int p2) {
#ifdef MODULE_SERVER
    int t0 = SBC_11AA24();
    SBC_A341C(*(int*)((u8*)t0 + 0x110));
    u16 l0 = *(u16*)((u8*)t0 + 0x0);
    if ((u8)SBC_A35EC(499)) {
        ((VT0*)SBD_4ACB8)->v10(l0);
        ((VT0*)SBD_4ACB8)->v28(p0);
        ((VT0*)SBD_4ACB8)->vC((u8)p1);
        ((VT0*)SBD_4ACB8)->v24((s16)p2);
        SBC_A3668();
    }
#else
    int t0 = SBC_11AA24();
    SBC_A341C(*(int*)((u8*)t0 + 0x110));
    u16 l0 = *(u16*)((u8*)t0 + 0x0);
    if ((u8)SBC_A35EC(499)) {
        SBC_80018A94(SBD_4ACB8, (s16)l0);
        SBC_80018ACC(SBD_4ACB8, p0);
        SBC_80018A7C(SBD_4ACB8, (u8)p1);
        SBC_80018A94(SBD_4ACB8, (s16)p2);
        SBC_A3668();
    }
#endif
}

void World13ACC4(void* obj, int frames, int show) {
    SCreature* c = CurrentWorld13C();
    SCreature* other = WorldLookup(obj);
    while (c->V78()) {
        c = c->GetLinked(1);
    }
    Vec2 mine;
    Vec2 theirs;
    if (!c->FindHandsPos(&mine, &theirs, other, 0) && !c->FindHandsPos(&mine, &theirs, other, 1)) {
        HANG();
    }
    c->mPos = mine;
    other->mPos = theirs;
    c->ConnectHands(other, frames, 0, (u8)(show != 0));
}

int World13ADE4() {
    return SBC_A90B0(SBC_11AA24(), 1, 0);
}

int World13AE10() {
    return SBC_A94FC(SBC_11AA24(), 0);
}

bool World13AE38() {
    return !IsUnlinked(CurrentWorld13C());
}

AmeCreature* World13AEB4() {
    SCreature* other = CurrentWorld13C()->GetLinked(1);
    if (other) {
        return &other->mScriptObj;
    }
    return 0;
}

bool World13AEF0(int p0) {
    int t0 = SBC_11AA24();
    int t1 = SBC_11EA74(p0);
    bool r = (u8)(SBC_20714(t0, t1)) != 0; return r;
}

int World13AF48() {
    return (int)((u8*)SBC_206C0(SBC_11AA24()) + 0x60);
}

int World13AF70() {
    return (s8)SBC_A9784(SBC_11AA24());
}

bool World13AF98(void* obj) {
    SCreature* c = CurrentWorld13C();
    Vec2 mine;
    Vec2 theirs;
    SCreature* t = WorldLookup(obj);
    return c->FindHandsPos(&mine, &theirs, t, 1) ? true : false;
}

int World13AFFC(int p0, int p1) {
    return SBC_A9DA0(SBC_11AA24(), (u16)p0, (u8)(p1 != 0));
}

void World13B048() {
    CurrentWorld13C()->SetM3E(0xFFFF, 0);
}

void World13B078(int on) {
    SCreature* c = CurrentWorld13C();
    c->mCanStepAside = on != 0;
}

bool World13B0B0() {
    SCreature* c = CurrentWorld13C();
    u8 ok = 0;
    if (!c->V4C()->IsActionLocked() && c->mParams.mSlots[2] != 3) {
        ok = 1;
    }
    return ok != 0;
}

int World13B120(int p0) {
    return SBC_B0FEC(SBC_11AA24(), p0);
}

int World13B154(int p0) {
    return SBC_B1028(SBC_11AA24(), p0);
}

void World13B188(void* arg0) {
    int world = SBC_11AA24();
    int id = 0xFFFF;
    if (arg0 != NULL) {
        id = *(u16*)SBC_11EA74((int)arg0);
    }
    SBC_AAC64(world, 8, id);
}

int World13B1E8(int p0) {
    int t0 = SBC_11AA24();
    int t1 = SBC_11EA74(p0);
    SBC_13689C(t0);
    return SBC_AA698(t0, t1);
}

int World13B248() {
    return SBC_AA9CC(SBC_11AA24());
}

int World13B26C(int p0) {
    int t0 = SBC_11AA24();
    int t1 = SBC_11EA74(p0);
    return SBC_AA710(t0, *(u16*)((u8*)t1 + 0x0));
}

void World13B2B8(int id, void* target) {
    World13B2E0(id, 0, target);
}

// (The original keeps the id in a local of its own next to the parameter, and binds the checked
// class to a reference: its temporary is stored at 0x8(r1) and never read back.)
void World13B2E0(int tech, int arg, void* target) {
    const int id = tech;
    SCreature* c = CurrentWorld13C();
    if (ActionId(c) == 2) {
        HANG();
    }
    u16 tid;
    if (target) {
        int cls = WTechniqueClassId(tech);
        if ((u32)(WTechniqueFlags(cls) & 3) != 1) {
            tid = 0xFFFF;
        } else {
            tid = WorldLookup(target)->mId;
        }
    } else {
        const int& cls = WTechniqueClassChecked(id);
        if (id != 0xF8 && (u32)(gTechniqueClass[cls].mFlags & 3) == 1) {
            return;
        }
        tid = 0xFFFF;
    }
    c->UseTechniqueById(id, tid, arg);
}

void World13B440(int arg0) {
#ifdef MODULE_SERVER
    u16 temp_r31;
    u16 temp_r31_2;
    void* temp_r3;

    temp_r3 = ((void*)SBC_11AA24());
    SBC_A341C((int)(M2C_FIELD(temp_r3, void**, 0x110)));
    if (arg0 != 0) {
        temp_r31 = M2C_FIELD(temp_r3, u16*, 0);
        if (((u8)SBC_A35EC((int)(0x1DD))) != 0) {
            ((M2CV_0_10_u16_int*)((*(void***)&SBD_4ACB8)))->f(temp_r31);
            ((M2CV_0_20_int_int*)((*(void***)&SBD_4ACB8)))->f(1);
            SBC_A3668();
        }
    } else {
        temp_r31_2 = M2C_FIELD(temp_r3, u16*, 0);
        if (((u8)SBC_A35EC((int)(0x1DE))) != 0) {
            ((M2CV_0_10_u16_int*)((*(void***)&SBD_4ACB8)))->f(temp_r31_2);
            ((M2CV_0_20_int_int*)((*(void***)&SBD_4ACB8)))->f(1);
            SBC_A3668();
        }
    }

#else
    u16 temp_r31;
    u16 temp_r31_2;
    void* temp_r3;

    temp_r3 = ((void*)SBC_11AA24());
    SBC_A341C((int)(M2C_FIELD(temp_r3, void**, 0x110)));
    if (arg0 != 0) {
        temp_r31 = M2C_FIELD(temp_r3, u16*, 0);
        if (((u8)SBC_A35EC((int)(0x1DD))) != 0) {
            SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)((s16) temp_r31));
            SBC_80018A64((void*)((*(void**)&SBD_4ACB8)), (s8)(1));
            SBC_A3668();
        }
    } else {
        temp_r31_2 = M2C_FIELD(temp_r3, u16*, 0);
        if (((u8)SBC_A35EC((int)(0x1DE))) != 0) {
            SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)((s16) temp_r31_2));
            SBC_80018A64((void*)((*(void**)&SBD_4ACB8)), (s8)(1));
            SBC_A3668();
        }
    }

#endif
}

void World13B50C(int arg0) {
#ifdef MODULE_SERVER
    u16 temp_r31;
    u16 temp_r31_2;
    void* temp_r3;

    temp_r3 = ((void*)SBC_11AA24());
    SBC_A341C((int)(M2C_FIELD(temp_r3, void**, 0x110)));
    if (arg0 != 0) {
        temp_r31 = M2C_FIELD(temp_r3, u16*, 0);
        if (((u8)SBC_A35EC((int)(0x1DD))) != 0) {
            ((M2CV_0_10_u16_int*)((*(void***)&SBD_4ACB8)))->f(temp_r31);
            ((M2CV_0_20_int_int*)((*(void***)&SBD_4ACB8)))->f(0);
            SBC_A3668();
        }
    } else {
        temp_r31_2 = M2C_FIELD(temp_r3, u16*, 0);
        if (((u8)SBC_A35EC((int)(0x1DE))) != 0) {
            ((M2CV_0_10_u16_int*)((*(void***)&SBD_4ACB8)))->f(temp_r31_2);
            ((M2CV_0_20_int_int*)((*(void***)&SBD_4ACB8)))->f(0);
            SBC_A3668();
        }
    }

#else
    u16 temp_r31;
    u16 temp_r31_2;
    void* temp_r3;

    temp_r3 = ((void*)SBC_11AA24());
    SBC_A341C((int)(M2C_FIELD(temp_r3, void**, 0x110)));
    if (arg0 != 0) {
        temp_r31 = M2C_FIELD(temp_r3, u16*, 0);
        if (((u8)SBC_A35EC((int)(0x1DD))) != 0) {
            SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)((s16) temp_r31));
            SBC_80018A64((void*)((*(void**)&SBD_4ACB8)), (s8)(0));
            SBC_A3668();
        }
    } else {
        temp_r31_2 = M2C_FIELD(temp_r3, u16*, 0);
        if (((u8)SBC_A35EC((int)(0x1DE))) != 0) {
            SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)((s16) temp_r31_2));
            SBC_80018A64((void*)((*(void**)&SBD_4ACB8)), (s8)(0));
            SBC_A3668();
        }
    }

#endif
}

int World13B5D8(int p0) {
    return SBC_AAD98(SBC_11AA24(), p0);
}

bool World13B60C(int p0) {
    int t0 = SBC_11AA24();
    int t2 = SBC_11EA74(SBC_11EAB0(p0));
    bool r = (u8)(SBC_AAE54(t0, t2)) != 0; return r;
}

int World13B668() {
    return SBC_AAF98(SBC_11AA24());
}

bool World13B68C(int p0) {
    int t0 = SBC_11AA24();
    int t1 = SBC_11EA74(p0);
    bool r = (u8)((VT54*)t0)->v64(t1) != 0; return r;
}

bool World13B6F0(int id, void* target) {
    SCreature* c = CurrentWorld13C();
    if (c->mZone->mActions.Has(c->mId)) {
        return 0;
    }
    if (TechniqueCost(W_COST_OF(c), id) > c->mPower) {
        return 0;
    }
    if (c->mParams.mSlots[2] == 3) {
        u8 ok = 0;
        if (id >= 0xB0 && id <= 0xF0) {
            ok = 1;
        }
        if (!ok) {
            return 0;
        }
    }
    int cls = WTechniqueClassId(id);
    if ((u32)(WTechniqueFlags(cls) & 3) != 1) {
        return 1;
    }
    if (target) {
        SCreature* t = WorldLookup(target);
        TargetFilter* filter = TargetFilter::Create(TechniqueFilterKind(cls), (CCreature*)c, 3);
        if (!filter) {
            HANG();
        }
        CCreature* list[TargetFilter::kMax];
        TargetFilter::Clear(list);
        filter->Collect(list, 0);
        delete filter;
        u8 found;
        for (int i = 0; i < TargetFilter::kMax; i++) {
            if (list[i] == (CCreature*)t) {
                found = 1;
                goto done;
            }
        }
        found = 0;
    done:
        return found != 0;
    }
    return 0;
}

bool World13B8C0(int arg0) {
    void* temp_r31;

    temp_r31 = ((void*)SBC_11AA24());
    return (s16)SBC_C21C((int)(temp_r31), (int)(arg0)) <= M2C_FIELD(temp_r31, s16*, 0x1A);
}

int World13B918(int id) {
    SCondition* cond = &CurrentWorld13C()->mParams;
    if (cond->mSlots[6] == 10) {
        return 0;
    }
    if (cond->mSlots[6] == 9 && cond->IsTextSealed(W_TECHNIQUE_MASKS[id])) {
        return 0;
    }
    return 1;
}

bool World13B98C(int id) {
    u8 ok = 0;
    if (SBC_13B8C0(id) == 1 && World13B918(id) == 1) {
        ok = 1;
    }
    return ok ? true : false;
}

void World13B9EC(int model) {
    SCreature* c = CurrentWorld13C();
    PhenomenonTransform ph(0x3E, c, 0, model);
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    TechniqueMsg msg;
    c->Receive(&ph, &result, c);
    result.mByteC = 0;
    msg.Add(&result);
    SendTechniqueAs(c, 0x3E, &msg);
}

void World13BAC4() {
    SCreature* c = CurrentWorld13C();
    SCondition* cond = &c->mParams;
    if (cond->mSlots[0xB] != CONDITION_NONE) {
        cond->Remove(0xB);
        PhenomenonRevertDisguise ph(0x3F, c, 0, 0);
        PhenomenonResult result;
        result.mFlags = 0;
        result.mDamageResult = 0;
        TechniqueMsg msg;
        c->Receive(&ph, &result, c);
        result.mByteC = 0;
        msg.Add(&result);
        SendTechniqueAs(c, 0x3F, &msg);
    }
}

u16 World13BBAC() {
    SMonster* m = AsMonster(CurrentWorld13C());
    if (!m) {
        return 0;
    }
    return m->mStolenItem;
}

bool World13BBF4(int p0, int p1) {
    int t0 = SBC_11AA24();
    int t1 = SBC_11EA74(p1);
    bool r = (u8)(SBC_F3B0C(t0, t1, p0)) != 0; return r;
}

bool World13BC5C(int p0) {
    int t0 = SBC_11AA24();
    int t1 = SBC_11EA74(p0);
    bool r = (u8)(SBC_F4BEC(t0, t1)) != 0; return r;
}

int World13BCB4() {
    return M2C_FIELD(((void*)SBC_11AA24()), s16 *, 0x458) > 0;
}

bool World13BCE4() {
    return (u8)SBC_2088C(SBC_11AA24()) != 0;
}

int World13BD14() {
    SCreature* c = CurrentWorld13C();
    if (!c) {
        HANG();
    }
    return c->mTeam;
}

bool World13BD48(void* obj, f32 degrees, f32 near, f32 reach) {
    SCreature* c = CurrentWorld13C();
    SCreature* t = WorldLookup(obj);
    if (((Camera*)c->mZone)->GetField()->IsBlocked(&c->mPos, &t->mPos)) {
        return 0;
    }
    f32 d = ReachDistance((CCreature*)c, (CCreature*)t);
    f32 a;
    AngleBetween(&a, (CCreature*)c, (CCreature*)t);
    if (IsAngleNear(c->mFacing, a, 6.2831855f * (degrees / 2.0f) / 360.0f) && d < near) {
        return 1;
    }
    if (d < reach) {
        return 1;
    }
    return 0;
}

void World13BE7C() {
    SBC_14A408((void*)(&(*(void*)&SBD_AC0C4)));
}

void World13BEA4(int arg0, int arg1, u32 arg2) {
    SBC_14A440((void*)(&(*(void*)&SBD_AC0C4)), (int)(arg0), (int)(arg1), (u32)(arg2), (int)(0x7FFFFFFF));
}

void World13BEE0(int arg0, int arg1, u32 arg2, int arg3) {
    SBC_14A440((void*)(&(*(void*)&SBD_AC0C4)), (int)(arg0), (int)(arg1), (u32)(arg2), (int)(arg3));
}

void World13BF1C() {
    M2C_FIELD(&(*(int*)&SBD_AC0C4), s32 *, 0x78) = 0;
}

void World13BF30() {
    SBC_14A6C4((void*)(&(*(void*)&SBD_AC0C4)));
}

void World13BF58() {
    int i = W_CHOICE.mChosen;
    int id = W_CHOICE.Technique(i);
    void* key = (void*)W_CHOICE.Key(i);
    World13B2B8(id, key);
}

int World13BFB8() {
    return W_CHOICE.Technique(W_CHOICE.mChosen);
}

int World13BFE4() {
    return W_CHOICE.Key(W_CHOICE.mChosen);
}

int World13C010() {
    return SBC_14A7E4(&SBD_AC0C4, ((VT54*)SBC_11AA24())->v10());
}

int World13C050(int p0) {
    return SBC_13B8C0(p0);
}

void World13C070() {

}
