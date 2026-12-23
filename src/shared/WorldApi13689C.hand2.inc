// Hand-written part of WorldApi13689C.cpp (batch 53).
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
u8 CanWalkTo(SCreature* c, SZone* zone, Vec2* to, int flag);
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
    return (SZone*)(*(AmeThreadArray**)SBD_A8FBC)->mA;
}

static char sCitizenName[0x24];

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

char* World136A4C() {
    int model = CurrentWorld13C()->unk2;
    if (model == 0) {
        HANG();
    }
    if (model >= 0x26C) {
        HANG();
    }
    strcpy(sCitizenName, CITIZEN_NAMES[model]);
    return sCitizenName;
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

int World136D80() {
    SCreature* c = CurrentWorld13C();
    return c->mPower * 100 / (s16)((CCreature*)c)->GetMaxPower();
}

void World136E80(f32 scale) {
    World136E4C(scale * MODEL_INFO[CurrentWorld13C()->unk2].mSpeed);
}

void World136ED0(f32 size) {
    int radius = MODEL_INFO[CurrentWorld13C()->unk2].mSpeed;
    if (radius < size) {
        World136E4C(size);
    } else {
        World136E4C(radius);
    }
}

void World136F6C() {
    World136E4C(MODEL_INFO[CurrentWorld13C()->unk2].mSpeed);
}

void World13704C(int amount) {
    SCreature* c = CurrentWorld13C();
    if (c->mType == 0x8011 || c->mType == 0x8014) {
        c->AddExpInfo(amount, (ExpInfo*)sRodataHead6);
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

bool World137314(int id) {
    SCondition* cond = &CurrentWorld13C()->mParams;
    return cond->Has(id) != 0;
}

bool World137370() {
    return CurrentWorld13C()->mParams.mSlots[0xC] != CONDITION_NONE;
}

bool World137418() {
    SCreature* c = CurrentWorld13C();
    if (c->unk4A) {
        return 1;
    }
    return c->mBlockLevel != 0;
}

static inline int ActionId(SCreature* c) {
    return c->mActionStates.Cur() ? c->mActionStates.Cur()->GetId() : 0;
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

bool World1377C4(void* obj) {
    if (!obj) {
        return 0;
    }
    SCreature* c = CurrentWorld13C();
    SCreature* o = WorldLookup(obj);
    return c->V130(o) != 0;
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

void World137964(int point) {
    SCreature* c = CurrentWorld13C();
    Vec2 pos;
    c->mZone->PickPos(c->unk2, point, 1, &pos);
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
    c->mZone->PickPos(c->unk2, point, 1, &pos);
    c->PlaceAt(&pos, (int)&c->mFacing);
}

bool World137A60(f32 x, f32 y) {
    SCreature* c = CurrentWorld13C();
    Vec2 pos;
    pos.x = x;
    pos.y = y;
    return CanWalkTo(c, c->mZone, &pos, 0) != 0;
}

// An angle normalized into its range.
static inline Angle MakeAngle(f32 v) {
    Angle a;
    a.value = NormalizeAngle(v);
    return a;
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

void World137B84(f32 angle) {
    SCreature* c = CurrentWorld13C();
    Angle b = MakeAngle(angle);
    c->SetFacing(&b.value);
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

void World137F08(u16 point, f32 speed);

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

void World1384F0(ScriptValue* out, int self) {
    ScriptObject* obj = CheckScriptZero(out);
    WorldKeyB(CurrentWorld13C())->NearChain((struct ScriptObject*)obj, (bool)self, 100000.0f);
}

AmeZone* World138828() {
    SZone* zone = CurrentWorld13C()->mZone;
    return !zone ? 0 : &zone->mScript;
}

// The move algorithms built here (MoveAlgorithm*.cpp).
class MoveAlgorithmTowardPoint : public MoveAlgorithm {
public:
    MoveAlgorithmTowardPoint(SCreature* owner, const Vec2* point);
    virtual int V14();
    u8 unk18[0x20 - 0x18];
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

void World138AB8(f32 x, f32 y) {
    SCreature* c = CurrentWorld13C();
    Vec2 to;
    to.x = x;
    to.y = y;
    World13689C(c);
    c->StartMove(new (c) MoveAlgorithmTowardPoint(c, &to));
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

void World138F34(f32 radius, f32 watchRange, f32 lookRange) {
    SCreature* c = CurrentWorld13C();
    World13689C(c);
    c->StartMove(new (c) MoveAlgorithmWandering(c, radius, watchRange, lookRange));
}

void World13900C() {
    SCreature* c = CurrentWorld13C();
    c->StartMove(new (c) MoveAlgorithmRunAway(c, 0x46));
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

void World13A4B0(int motion, f32 speed, f32 dx, f32 dy) {
    SCreature* c = CurrentWorld13C();
    Vec2 to(c->mPos.x + dx, c->mPos.y + dy);
    c->MoveTo(&to, motion, 0, speed);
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

void World13A83C(int arg0, int arg1) {
    if (arg0 < 0) {
loop_1:
        goto loop_1;
    }
    SBC_AF12C((int)(((void*)SBC_11AA24())), (int)(arg0), (int)(1U), (int)(arg1), (f32)(5.0f), (f32)(0.0f), (f32)(0.0f));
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

// Whether a creature holds no hand and is held by none.
static inline bool IsUnlinked(SCreature* c) {
    u8 linked = 0;
    if (c->V74() || c->V78()) {
        linked = 1;
    }
    return linked == 0;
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

bool World13AF98(void* obj) {
    SCreature* c = CurrentWorld13C();
    Vec2 mine;
    Vec2 theirs;
    SCreature* t = WorldLookup(obj);
    return c->FindHandsPos(&mine, &theirs, t, 1) ? true : false;
}

void World13B048() {
    CurrentWorld13C()->SetM3E(0xFFFF, 0);
}

void World13B078(int on) {
    SCreature* c = CurrentWorld13C();
    c->m168 = on != 0;
}

bool World13B0B0() {
    SCreature* c = CurrentWorld13C();
    u8 ok = 0;
    if (!c->V4C()->IsActionLocked() && c->mParams.mSlots[2] != 3) {
        ok = 1;
    }
    return ok != 0;
}

void World13B2E0(int id, int arg, void* target);

void World13B2B8(int id, void* target) {
    World13B2E0(id, 0, target);
}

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

#ifdef MODULE_SERVER
s16 TechniqueCost(SCreature* creature, int technique);
#define W_COST_OF(c) (c)
#else
s16 TechniqueCost(CCreature* creature, int technique);
#define W_COST_OF(c) ((CCreature*)(c))
#endif
int TechniqueFilterKind(int id);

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

bool World13B8C0(int id);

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

int World13BD14() {
    SCreature* c = CurrentWorld13C();
    if (!c) {
        HANG();
    }
    return c->m4C;
}

u8 IsAngleNear(f32 a, f32 b, f32 range);
f32 ReachDistance(CCreature* a, CCreature* b);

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

// The technique a creature's script picked (TechniqueChoice14A408.cpp).
struct TechniqueChoice {
    u8 unk0[0x78];
    int mChosen;

    int Technique(int i);
    u32 Key(int i);
};
#define W_CHOICE (*(TechniqueChoice*)&SBD_AC0C4)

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
