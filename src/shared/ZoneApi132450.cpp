// Host-side script API on the current zone (alone unk_132450, server unk_0C6868),
// and the table of all the script builtins (ScriptBuiltinTable.inc). In the
// target's order. The callees are reached through game/ScriptBuiltinCallees.h by
// their alone address. Function names are placeholders (their alone address).
// NONMATCHING (server only): .bss and .rodata; every function is exact.
#include "types.h"
#include "game/MaxPlayers.h"
#define SBD_DECLARE
#include "game/ScriptBuiltinCallees.h"

struct VT0 {
    virtual int v8();
    virtual int vC();
    virtual int v10(int);
    virtual int v14();
    virtual int v18();
    virtual int v1C();
    virtual int v20();
    virtual int v24();
    virtual int v28(int);
};

// The unit's .rodata starts with the shared host constants, then 8 words of
// its own (unreferenced so far).
#include "game/HostRodata.h"
static const u32 sZoneUnk[8] = {0x6000, 0x6000, 0xC000, 0x4000, 0x10000, 0x4000, 0x14000, 0xC000};

// The current self's script class list.
#ifdef MODULE_SERVER
#define SELF_CLASSES 0x580
#else
#define SELF_CLASSES 0x540
#endif

// An angle (radians) to one of 16 directions; the original rounds with pi/16.
static inline int ToDir16(f32 angle) {
    return (int)(0.19634955f + 16.0f * angle / 6.2831855f) % 16;
}

// The message stream: direct calls in alone, virtual in the server.
#ifdef MODULE_SERVER
struct HostStream {
    virtual void V8();
    virtual void WriteU8(u8 v);
    virtual void WriteS16(u16 v);
    virtual void V14();
    virtual void WriteFloat(f32 v);
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual void WriteU32(int v);
};
#define STREAM ((HostStream*)SBD_4ACB8)
#define SEND_U8(x) STREAM->WriteU8(x)
#define SEND_S16(x) STREAM->WriteS16(x)
#define SEND_F32(x) STREAM->WriteFloat(x)
#define SEND_U32(x) STREAM->WriteU32(x)
#else
#define SEND_U8(x) SBC_80018A7C(SBD_4ACB8, x)
#define SEND_S16(x) SBC_80018A94(SBD_4ACB8, x)
#define SEND_F32(x) SBC_80018B2C(SBD_4ACB8, x)
#define SEND_U32(x) SBC_80018ACC(SBD_4ACB8, x)
#endif

// Seconds to frames (30 per second).
#define FRAMES(t) (int)(30.0f * (t))

#ifndef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#endif
#ifndef NULL
#define NULL 0
#endif

#ifdef MODULE_SERVER
#include "game/ScriptStreamV.h"
#endif

#define ZHANG() for (;;)

// Offsets in SZone that are 0x40 higher in the server.
#ifdef MODULE_SERVER
#define ZOFF(x) ((x) + 0x40)
#else
#define ZOFF(x) (x)
#endif

class SAccountPlayer;
class SZone {
public:
    void DropPlayer(SAccountPlayer* player);
    void* SpawnObject(void* cls, int a, int dir, f32 x, f32 y);
    void Send288(struct Vec3* from, struct Vec3* to, f32 f);
    void Send289(struct Vec3* at, u32 a, u32 b);
    void Send28A(struct Vec3* at, u32 a, u32 b);
    void Send291(f32 f, u32 a, u32 b);
    void Send293(struct Vec3* at, f32 a, f32 b, f32 c, u32 d, u32 e);
    void Send295(struct Vec3* at);
    void SetColors01(const struct ZoneColor* a, const struct ZoneColor* b, int frames);
    void SetColors23(const struct ZoneColor* a, const struct ZoneColor* b, int frames);
    void SetFog(s16 frames, const struct ZoneColor* color, u8 on);
    void SlotsOn(u16 a, u16 b, u16 c, u16 d, u16 e);
};
extern "C" int lbl_804D6DA4;

// The zone's marked IDs (cleared by Zone1338B8).
struct MarkEntry {
    u16 mId;
    u8 mHit;
};
u16 gZoneMarkCount;
MarkEntry gZoneMarks[33];

struct ScriptValue {
    ScriptValue() {}

    int mRaw;

    static ScriptValue Make(int raw);
    int ToInt() const;
};

struct ScriptObject;
struct CameraField;
class Camera;
struct ZoneColor;
class SCreature;
class SPlayer;

// A host creature's virtuals (vtable at +0x54).
struct WCreatureVT {
    u8 unk0[0x54];
    virtual void v8();
    virtual void vC();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7C();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v8C();
    virtual void v90();
    virtual void v94();
    virtual void v98();
    virtual void v9C();
    virtual void vA0();
    virtual void vA4();
    virtual void vA8();
    virtual void vAC();
    virtual void vB0();
    virtual void vB4();
    virtual void vB8();
    virtual void vBC();
    virtual void vC0();
    virtual void vC4();
    virtual void vC8();
    virtual void vCC();
    virtual void vD0();
    virtual void vD4();
    virtual void vD8();
    virtual void vDC();
    virtual void vE0();
    virtual void vE4();
    virtual void vE8();
    virtual void vEC();
    virtual void vF0();
    virtual void vF4();
    virtual void vF8();
    virtual void vFC();
    virtual void v100();
    virtual void v104();
    virtual void v108();
    virtual void v10C();
    virtual void v110();
    virtual void v114();
    virtual void v118();
    virtual void v11C();
    virtual void v120();
    virtual void v124();
    virtual void v128();
    virtual void v12C();
    virtual void v130();
    virtual void v134();
    virtual void v138();
    virtual void v13C();
    virtual void v140();
    virtual void v144(int a, int b);
};

struct MapSet;

ScriptObject* CheckScriptZero(ScriptValue* v);
ScriptObject* GetScriptObject(void* p);
void SetScriptSlot(ScriptObject* obj, int index, ScriptValue value);
void SetScriptElement(ScriptObject* obj, int index, ScriptValue value);
ScriptValue GetScriptSlot(ScriptObject* obj, int index);
ScriptValue GetScriptElement(ScriptObject* obj, int index);
int ScriptRawOf(void* p);
u8 ScriptArrayContains(ScriptObject* obj, ScriptValue* value);
const char* ScriptValueText(ScriptValue* v);
void* ScriptNameId(const char* name);
void* WorldLookup(void* obj);
SPlayer* WorldKeyB(void* obj);

f32 NormalizeAngle(f32 angle);

// The creature objects of an area (CreatureIter.cpp).
struct CreatureIter {
    CreatureIter(Camera* area);
    CreatureIter(void* table, int from, int count);
    void Next();

    void** mBegin;
    void** mEnd;
    void** mCur;
};

// The creature objects of one type.
struct KindIter {
    KindIter(void* table, int from, int count, int type);
    void Next();

    void** mBegin;
    void** mEnd;
    void** mCur;
    int mType;
};

// The zones (ZoneManager1088DC.cpp).
struct CellArray {
    struct Iterator {
        Iterator(CellArray* array);
        u8 IsEnd() const;
        void* Get() const;
        void Next();

        int m0;
        int m4;
        int m8;
    };
};
#define W_ZONES ((CellArray*)&SBD_57B00)
void MoveZone(int zone, int a, int b, int c);
void MoveMaps(MapSet* maps, int map, int a, int b, u8 c, u16 d, const char* e);
void MovePlayers(SCreature** players, int map, int a, int b, u8 c, u16 d);

class SCreature {
public:
    ScriptValue CallMethod(const char* name, int argc, int args);
    void SetNoWarp(s16 frames, void (*done)(SCreature*));
    void ClearFlags21x10(int a);
};

class SPlayer {
public:
    void RemoveFollower(SCreature* c);
};

#define W_ZONE() ((SZone*)SBC_11AA58())

int DropFrames(int kind);

struct WStream8 {
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void WriteS8(s8 v);
};

// The host's chunked sender (SManualMsgSender.cpp).
class ManualMsgSender {
public:
    void* Begin(u16 id);
    void Send();
};
#define W_SENDER ((ManualMsgSender*)&SBD_4ACC8)

#ifdef MODULE_SERVER
#define SEND_S8(x) ((WStream8*)SBD_4ACB8)->WriteS8(x)
#define PLAYER_EVENT 0x524
#define PLAYER_EVENT_ARG 0x52C
#else
#define SEND_S8(x) SBC_80018A64((void*)SBD_4ACB8, x)
#define PLAYER_EVENT 0x4E4
#define PLAYER_EVENT_ARG 0x4EC
#endif

// Callees whose table rows have other prototypes.
#define W_ROUTE_POINT ((u8 (*)(int, u16, Vec2*))SBC_16D20)
#define W_ROUTE_SPOT ((u8 (*)(int, u16, Vec2*, f32*))SBC_16E3C)
#define W_GROUND_Y ((f32 (*)(int, Vec3*, f32))SBC_14A84)
#define W_ROUTE_RANDOM ((u8 (*)(int, u16, Vec2*))SBC_18240)

void* Zone132B74(int kind, f32 angle, f32 x, f32 y);

static inline void SetCountZ(ScriptObject* obj, int n) {
    SetScriptSlot(obj, 0, ScriptValue::Make((n << 2) | 1));
}

static inline int AliveId(u8* c) {
    int* s = *(int**)(c + 0x258);
    return s ? ((VT0*)s)->v14() : 0;
}

static inline void* BeginMsg(u16 id) {
    return W_SENDER->Begin(id);
}

// The zone id in a zone-list cell (server cells are 0x44 bigger before it).
#ifdef MODULE_SERVER
#define CELL_ZONE_ID 0x104
#else
#define CELL_ZONE_ID 0xC0
#endif

struct MapSet {
    int mMaps[0x28];
    int mCount;

    int IndexOf(int map) {
        for (int i = 0; i < mCount; i++) {
            if (map == mMaps[i]) {
                return i;
            }
        }
        return -1;
    }

    u8 Add(int map) {
        if (IndexOf(map) >= 0) {
            return 0;
        }
        if (mCount < 0x28) {
            mMaps[mCount++] = map;
            return 1;
        }
        return 0;
    }
};

// A player's followers (SPlayer+0x504; a ring of 4).
struct FollowerRing {
    SCreature* mItems[4];
    int mHead;
    int mCount;

    SCreature* At(int i) {
        if (i >= mCount) {
            ZHANG();
        }
        u32 k = mHead + i;
        if (k >= 4) {
            k -= 4;
        }
        return mItems[k];
    }
};

// Walks a follower ring by index (as PartyIter in
// STechniqueSpellPlasmaDash.cpp).
struct FollowerIter {
    FollowerIter(FollowerRing* ring) {
        mRing = ring;
        mIndex = 0;
    }
    bool More() { return mIndex < mRing->mCount; }
    SCreature* Get() { return Get(mIndex); }
    SCreature* Get(int i) {
        if (i >= mRing->mCount) {
            ZHANG();
        }
        u32 k = mRing->mHead + i;
        if (k >= 4) {
            k -= 4;
        }
        return mRing->mItems[k];
    }
    void Next() {
        if (mIndex < mRing->mCount) {
            mIndex++;
        }
    }

    FollowerRing* mRing;
    long mIndex; // (long, so passing it to Get converts it: the original reloads it there)
};

static inline u8 ContainsValue(ScriptObject* obj, ScriptValue v) {
    return ScriptArrayContains(obj, &v);
}

static inline int ElementCount(ScriptObject* obj) {
    return GetScriptSlot(obj, 0).ToInt();
}

// One player of the list: the followers not listed leave the party.
static inline void CollectPlayer(ScriptObject* obj, SPlayer* p, SCreature** players, u32& zone) {
    for (FollowerIter it((FollowerRing*)((u8*)p + 0x504)); it.More(); it.Next()) {
        SCreature* f = it.Get();
        const ScriptValue& v = ScriptValue::Make(ScriptRawOf((u8*)f + 0x60));
        if (!ContainsValue(obj, v)) {
            p->RemoveFollower(f);
        }
    }
    for (int k = 0; k < MAX_PLAYERS; k++) {
        if (!players[k]) {
            players[k] = (SCreature*)p;
            break;
        }
    }
    u32 z = *(u32*)((u8*)p + 0x110);
    if (!z) {
        ZHANG();
    }
    if (!zone) {
        zone = z;
    }
    if (zone != z) {
        ZHANG();
    }
}

#include "shared/ScriptBuiltinTable.inc"

// Called before they are defined.
void Zone134A24(int p0, int p1, int p2, f32 time, f32 f);
void Zone134B34(int p0, int p1, int p2, f32 time, f32 f);

u8* Zone132450(int id) {
    u8* c = (u8*)SBC_103EFC((void*)SBC_11AA58(), id);
    return !c ? 0 : c + 0x60;
}

void Zone132498(int p0, int p1, int p2, f32 angle) {
    int self = SBC_11AA58();
    int cls = SBC_119FB0(self + SELF_CLASSES, p0);
    SBC_103524((void*)self, (void*)cls, p1, ToDir16(angle), (u16)p2, 0);
}

void Zone132550(int p0, int p1, f32 angle, f32 f1, f32 f2) {
    int self = SBC_11AA58();
    int cls = SBC_119FB0(self + SELF_CLASSES, p0);
    SBC_1034E8((void*)self, (void*)cls, p1, ToDir16(angle), 0, f1, f2);
}

void Zone132630(int p0, int p1, int p2, f32 angle) {
    int self = SBC_11AA58();
    int cls = SBC_119FB0(self + SELF_CLASSES, p0);
    SBC_1035A4((void*)self, (void*)cls, p1, ToDir16(angle), (u16)p2, 0);
}

void Zone1326E8(int p0, int p1, f32 angle, f32 f1, f32 f2) {
    int self = SBC_11AA58();
    int cls = SBC_119FB0(self + SELF_CLASSES, p0);
    SBC_103568((void*)self, (void*)cls, p1, ToDir16(angle), 0, f1, f2);
}

void Zone1327C8(int p0, int p1, int p2, f32 angle) {
    int self = SBC_11AA58();
    int cls = SBC_119FB0(self + SELF_CLASSES, p0);
    SBC_103624((void*)self, (void*)cls, p1, ToDir16(angle), (u16)p2, 0);
}

void Zone132880(int p0, int p1, f32 angle, f32 f1, f32 f2) {
    int self = SBC_11AA58();
    int cls = SBC_119FB0(self + SELF_CLASSES, p0);
    SBC_1035E8((void*)self, (void*)cls, p1, ToDir16(angle), 0, f1, f2);
}

void Zone132960(int p0, int p1, int p2, f32 angle) {
    int self = SBC_11AA58();
    int cls = SBC_119FB0(self + SELF_CLASSES, p0);
    SBC_1036A4((void*)self, (void*)cls, p1, ToDir16(angle), (u16)p2, 0);
}

void Zone132A18(int p0, int p1, f32 angle, f32 f1, f32 f2) {
    int self = SBC_11AA58();
    int cls = SBC_119FB0(self + SELF_CLASSES, p0);
    SBC_103668((void*)self, (void*)cls, p1, ToDir16(angle), 0, f1, f2);
}

void* Zone132AF8(int kind, int point, f32 angle) {
    Vec2 pos;
    if (!W_ROUTE_POINT(SBC_B1AC(SBC_11AA58()), point, &pos)) {
        ZHANG();
    }
    return Zone132B74(kind, angle, pos.x, pos.y);
}

void* Zone132B74(int kind, f32 angle, f32 x, f32 y) {
    if (kind == 0x11 && SBC_10225C()) {
        kind = 0x12;
    }
    u8* self = (u8*)SBC_11AA58();
    u8* c = ((u8* (*)(int))SBC_C9BB4)(kind);
    if (*(void**)(c + 0x500) || (c[0x48] & 1)) {
        return 0;
    }
    Vec2 pos;
    pos.x = x;
    pos.y = y;
    f32 a = NormalizeAngle(angle);
    SBC_C4A0C((s8*)c, self, &a, &pos.x);
    ((WCreatureVT*)c)->vFC();
    ((SCreature*)c)->CallMethod("_onInitialize", 0, 0);
    ((SCreature*)c)->CallMethod("onInitialize", 0, 0);
    if (*(int*)(self + PLAYER_EVENT)) {
        ((WCreatureVT*)c)->v144(*(int*)(self + PLAYER_EVENT_ARG), 100000);
    }
    return c + 0x60;
}

void* Zone132CB4(int a, f32 f) {
    return SBC_132AF8(SBC_80006BD0(), f, a);
}

void* Zone132CF8(f32 fp0, f32 fp1, f32 fp2) {
    return SBC_132B74(SBC_80006BD0(), fp0, fp1, fp2);
}

void* Zone132D44(int kind) {
    if (kind == 0x11 && SBC_10225C()) {
        kind = 0x12;
    }
    u32 self = SBC_11AA58();
    u8* c = ((u8* (*)(int))SBC_C9BB4)(kind);
    if (self == *(u32*)(c + 0x110)) {
        return c + 0x60;
    }
    return 0;
}

s8* Zone132DB4() {
    int self = SBC_11AA58();
    SBC_80006BD0();
    s8* p = SBC_C9BB4();
    if ((u32)self == *(u32*)(p + 0x110)) {
        return p + 0x60;
    }
    return 0;
}

void Zone132E00(int p0, int p1, int p2, int p3, int p4, int p5, f32 angle) {
    int self = SBC_11AA58();
    int cls = SBC_119FB0(self + SELF_CLASSES, p0);
    SBC_10378C((void*)self, (void*)cls, p1, ToDir16(angle), (u16)p2, (u8)p3, p4, (u16)p5);
}

void* Zone132ECC(int index, int a, f32 angle, f32 x, f32 y) {
#ifdef MODULE_SERVER
    ZHANG();
#else
    if (lbl_804D6DA4 != 0) {
        int self = SBC_11AA58();
        int cls = SBC_119FB0(self + SELF_CLASSES, index);
        u8* o = (u8*)((SZone*)self)->SpawnObject((void*)cls, a, ToDir16(angle), x, y);
        return !o ? 0 : o + 0x60;
    }
    ZHANG();
#endif
}

// Server: a stub that hangs.
void Zone132FD4(int name) {
#ifdef MODULE_SERVER
    ZHANG();
#else
    if (lbl_804D6DA4 != 0) {
        SAccountPlayer* p = (SAccountPlayer*)SBC_C388C(SBC_11EA74(SBC_11EAB0(name)));
        ((SZone*)SBC_11AA58())->DropPlayer(p);
    } else {
        ZHANG();
    }
#endif
}

bool Zone13302C(f32 x, f32 y) {
    Camera* self = (Camera*)SBC_11AA58();
    CreatureIter it = CreatureIter(self);
    for (; it.mCur < it.mEnd; it.Next()) {
        u8* c = (u8*)*it.mCur;
        if (*(u16*)(c + 4) & 0x20) {
            Vec2 pos;
            pos.x = x;
            pos.y = y;
            if (SBC_8000874C(c + 0x28, &pos.x) < 40.0f) {
                return 0;
            }
        }
    }
    return 1;
}

void Zone133108(ScriptValue* out) {
    u8* c;
    void* self = (void*)SBC_11AA58();
    ScriptObject* obj = CheckScriptZero(out);
    int n = 0;
    CreatureIter it = CreatureIter(self, 0, MAX_PLAYERS);
    for (; it.mCur < it.mEnd; it.Next()) {
        c = (u8*)*it.mCur;
        if (*(u16*)(c + 4) != 0x8012 || AliveId(c) != 2) {
            SetScriptElement(obj, n, ScriptValue::Make(ScriptRawOf(c + 0x60)));
            n++;
        }
    }
    SetCountZ(obj, n);
}

int Zone133230() {
#ifdef MODULE_SERVER
    return SBC_B5C4(*(int*)((u8*)SBC_11AA58() + 0x104));
#else
    return SBC_B5C4(*(int*)((u8*)SBC_11AA58() + 0xC0));
#endif
}

int Zone133258() {
    int n = 0;
    CreatureIter it = CreatureIter((void*)SBC_11AA58(), 0, MAX_PLAYERS);
    for (; it.mCur < it.mEnd; it.Next()) {
        u8* c = (u8*)*it.mCur;
        if (*(u16*)(c + 4) != 0x8012 || AliveId(c) != 2) {
            n++;
        }
    }
    return n;
}

int Zone133310() {
    return (s16)SBC_20CF4(SBC_11AA58());
}

void Zone133338(ScriptValue* out) {
    void* self = (void*)SBC_11AA58();
    ScriptObject* obj = CheckScriptZero(out);
    int n = 0;
    KindIter it = KindIter(self, 0, MAX_PLAYERS, 0x8011);
    for (; it.mCur < it.mEnd; it.Next()) {
        SetScriptElement(obj, n, ScriptValue::Make(ScriptRawOf((u8*)*it.mCur + 0x60)));
        n++;
    }
    SetCountZ(obj, n);
}

void Zone133438(ScriptValue* out) {
    Camera* self = (Camera*)SBC_11AA58();
    ScriptObject* obj = CheckScriptZero(out);
    int n = 0;
    CreatureIter it = CreatureIter(self);
    for (; it.mCur < it.mEnd; it.Next()) {
        u8* c = (u8*)*it.mCur;
        if (!(*(u16*)(c + 4) & 0x10)) {
            SetScriptElement(obj, n, ScriptValue::Make(ScriptRawOf(c + 0x60)));
            n++;
        }
    }
    SetCountZ(obj, n);
}

void Zone13352C() {
    KindIter it = KindIter((void*)SBC_11AA58(), MAX_PLAYERS, 0x1E, 0x8020);
    for (; it.mCur < it.mEnd; it.Next()) {
        ((WCreatureVT*)*it.mCur)->v98();
    }
}

void Zone1335B8() {
    Camera* self = (Camera*)SBC_11AA58();
    CreatureIter it = CreatureIter(self);
    for (; it.mCur < it.mEnd; it.Next()) {
        u8* c = (u8*)*it.mCur;
        if (*(s8*)(c + 0x16A)) {
            ((WCreatureVT*)c)->v98();
        }
    }
}

int Zone13363C() {
#ifdef MODULE_SERVER
    return *(int*)((u8*)SBC_11AA58() + 0x104);
#else
    return *(int*)((u8*)SBC_11AA58() + 0xC0);
#endif
}

int Zone133660(int p0) {
    return SBC_105F00(SBC_11AA58(), (u16)p0, 0, 0, 0);
}

int Zone1336A0(int p0, int p1) {
    return SBC_105F00(SBC_11AA58(), (u16)p0, 1, (u8)(p1 != 0), 0);
}

int Zone1336F4(int p0) {
    return SBC_10621C(SBC_11AA58(), (u16)p0);
}

int Zone133728(int p0) {
    return SBC_1062B0(SBC_11AA58(), (u16)p0);
}

int Zone13375C(int p0, int p1) {
    return SBC_106324(SBC_11AA58(), (u16)p0, (u16)p1);
}

void Zone1337A0(int a, int b, int c, int d, int e) {
    int self = SBC_11AA58();
    u16 sa = 0xFFFF;
    if (a != -1) {
        sa = a;
    }
    u16 sb = 0xFFFF;
    if (b != -1) {
        sb = b;
    }
    u16 sc = 0xFFFF;
    if (c != -1) {
        sc = c;
    }
    u16 sd = 0xFFFF;
    if (d != -1) {
        sd = d;
    }
    u16 se = 0xFFFF;
    if (e != -1) {
        se = e;
    }
    ((SZone*)self)->SlotsOn(sa, sb, sc, sd, se);
}

int Zone13384C(int p0, f32 fp0) {
    return SBC_106474(SBC_11AA58(), (u16)p0, fp0);
}

int Zone133890() {
    return *(int*)((u8*)SBC_B1AC(SBC_11AA58()) + 0x4);
}

void Zone1338B8() {
    gZoneMarkCount = 0;
}

void Zone1338C8(int id) {
    if (gZoneMarkCount < 0x20) {
        gZoneMarks[gZoneMarkCount].mId = id;
        gZoneMarks[gZoneMarkCount].mHit = 0;
        gZoneMarkCount++;
    }
}

void Zone133904(int id) {
    for (u16 i = 0; i < gZoneMarkCount; i++) {
        if (id == gZoneMarks[i].mId) {
            gZoneMarks[i].mHit = 1;
            return;
        }
    }
}

void Zone13395C() {
    for (u16 i = 0; i < gZoneMarkCount; i++) {
        MarkEntry* m = &gZoneMarks[i];
        if (*(s8*)&m->mHit) {
            SBC_133660(m->mId);
        } else {
            SBC_1336F4(m->mId);
        }
    }
    gZoneMarkCount = 0;
}

bool Zone1339E8(f32 x, f32 y) {
    int self = SBC_11AA58();
    Vec3 p;
    p.x = x;
    p.y = 0.0f;
    p.z = y;
    return !(W_GROUND_Y(SBC_B1AC(self), &p, -1.0f) == -1.0f);
}

f32 Zone133A74(f32 x, f32 y) {
    int self = SBC_11AA58();
    Vec3 p;
    p.x = x;
    p.y = 0.0f;
    p.z = y;
    return W_GROUND_Y(SBC_B1AC(self), &p, 0.0f);
}

f32 Zone133AE4(int point) {
    int self = SBC_11AA58();
    Vec2 pos;
    f32 angle;
    u8 ok = W_ROUTE_POINT(SBC_B1AC(self), point, &pos);
    if (!ok) {
        ok = W_ROUTE_SPOT(SBC_B1AC(self), point, &pos, &angle);
    }
    if (!ok) {
        ZHANG();
    }
    Vec3 p;
    p.x = pos.x;
    p.y = 0.0f;
    p.z = pos.y;
    return W_GROUND_Y(SBC_B1AC(self), &p, 0.0f);
}

void Zone133B8C(int point, f32 height, f32 f) {
    int self = SBC_11AA58();
    Vec2 pos;
    if (!W_ROUTE_POINT(SBC_B1AC(self), point, &pos)) {
        ZHANG();
    }
    Vec3 p;
    p.x = pos.x;
    p.y = height;
    p.z = pos.y;
    SBC_B1C8(self, &p.x, point, f);
    SBC_A341C(self);
    if ((u8)SBC_A35EC(0x280)) {
        SEND_S16((u16)point);
        SEND_F32(height);
        SEND_F32(f);
        SBC_A3668();
    }
}

void Zone133C8C(int point) {
    int self = SBC_11AA58();
    SBC_B234(self, point);
    SBC_A341C(self);
    if ((u8)SBC_A35EC(0x281)) {
        SEND_S16((u16)point);
        SBC_A3668();
    }
}

int Zone133D00(int p0, int p1, int p2) {
    return SBC_1044B8(SBC_11AA58(), (u16)p0, (u8)(p1 != 0), p2);
}

int Zone133D54() {
    return SBC_104550(SBC_11AA58());
}

int Zone133D78(int p0, int p1, int p2) {
    return SBC_103B2C(SBC_11AA58(), (u16)p0, p1, p2);
}

int Zone133DC4(int p0, int p1, int p2, int p3) {
#ifdef MODULE_SERVER
    int t0 = SBC_11AA58();
    int t1 = SBC_119FB0((int)((u8*)t0 + 0x580), p1);
    return SBC_103BC8(t0, (u16)p0, t1, p2, p3);
#else
    int t0 = SBC_11AA58();
    int t1 = SBC_119FB0((int)((u8*)t0 + 0x540), p1);
    return SBC_103BC8(t0, (u16)p0, t1, p2, p3);
#endif
}

int Zone133E30(int p0, int p1) {
    return SBC_103C40(SBC_11AA58(), (u16)p0, p1);
}

int Zone133E74(int p0, int p1) {
    return SBC_103DDC(SBC_11AA58(), (u16)p0, p1);
}

int Zone133EB8() {
    return (u8)SBC_103EC4(SBC_11AA58());
}

int Zone133EE0(int point) {
    Vec2 pos;
    if (!W_ROUTE_RANDOM(SBC_B1AC(SBC_11AA58()), point, &pos)) {
        ZHANG();
    }
    return SBC_14506C(pos.x, pos.y);
}

f32 Zone133F34(u32 at) {
    int self = SBC_11AA58();
    f32 z = SBC_1450DC(at);
    Vec3 p;
    p.x = SBC_1450B8(at);
    p.y = 0.0f;
    p.z = z;
    return W_GROUND_Y(SBC_B1AC(self), &p, 0.0f);
}

int Zone133FC4(int p0) {
    return SBC_101B6C(p0, 1);
}

void Zone133FE8(ScriptObject* list, int kind) {
    int self = SBC_11AA58();
    switch (kind) {
    case 0:
    case 0xB:
        return;
    }
    SCreature* cs[MAX_PLAYERS];
    int n;
    SBC_14A260((void*)list, (void**)cs, &n);
    SBC_A341C(self);
    const int k = kind;
    for (int i = 0; i < n; i++) {
        s16 f = DropFrames(k);
        SCreature* c = cs[i];
        c->SetNoWarp(f, 0);
        c->ClearFlags21x10(k);
    }
}

int Zone1340A8() {
    return SBC_104744(SBC_11AA58(), 1, SBD_A8FBC);
}

int Zone1340DC() {
    return SBC_104744(SBC_11AA58(), 2, SBD_A8FBC);
}

int Zone134110() {
    return SBC_104768(SBC_11AA58(), SBD_A8FBC, 1);
}

int Zone134144() {
    return SBC_104768(SBC_11AA58(), SBD_A8FBC, 0);
}

int Zone134178() {
#ifdef MODULE_SERVER
    return (u8)(*(int*)((u8*)SBC_11AA58() + 0x524) != 0);
#else
    return (u8)(*(int*)((u8*)SBC_11AA58() + 0x4E4) != 0);
#endif
}

int Zone1341A8(int p0, int p1) {
#ifdef MODULE_SERVER
    return SBC_106DB4((int)((u8*)SBC_11AA58() + 0x520), p0, p1);
#else
    return SBC_106DB4((int)((u8*)SBC_11AA58() + 0x4E0), p0, p1);
#endif
}

void Zone1341F0(s16 arg0) {
#ifdef MODULE_SERVER
    M2C_FIELD(((void*)SBC_11AA58()), s16 *, 0x54C) = arg0;

#else
    M2C_FIELD(((void*)SBC_11AA58()), s16 *, 0x50C) = arg0;

#endif
}

void Zone134220() {
    u8* self = (u8*)SBC_11AA58();
    *(u16*)(self + ZOFF(0x50C)) = 0xFFFF;
}

int Zone13424C(int p0) {
    return SBC_104850(SBC_11AA58(), (u16)p0);
}

int Zone134280() {
    return SBC_104910(SBC_11AA58(), 1);
}

int Zone1342A8(int p0) {
    int t0 = SBC_11AA58();
    return SBC_1049FC(t0, 1, SBC_BD92C(SBC_11EA74(p0)));
}

int Zone1342F8() {
    return SBC_104910(SBC_11AA58(), 0);
}

void Zone134320(s16 bit) {
    if ((u32)bit >= 0x146U) ZHANG();
    ((u8*)&SBD_57B4C)[(u32)bit >> 3] |= 1 << (bit & 7);
}

void Zone134358(s16 arg0) {
    u32 temp_r6;

    if ((u32) arg0 >= 0x146U) {
loop_1:
        goto loop_1;
    }
    temp_r6 = (u32) arg0 >> 3U;
    ((u8*)&SBD_57B4C)[temp_r6] = ((u8*)&SBD_57B4C)[temp_r6] & ~(1 << (arg0 & 7));
}

void Zone134390(s16 bit) {
    if ((u32)bit >= 0x146U) ZHANG();
    ((u8*)&SBD_57B20)[(u32)bit >> 3] |= 1 << (bit & 7);
}

void Zone1343C8(s16 arg0) {
    u32 temp_r6;

    if ((u32) arg0 >= 0x146U) {
loop_1:
        goto loop_1;
    }
    temp_r6 = (u32) arg0 >> 3U;
    ((u8*)&SBD_57B20)[temp_r6] = ((u8*)&SBD_57B20)[temp_r6] & ~(1 << (arg0 & 7));
}

void Zone134400() {
    SBC_A341C(SBC_11AA58());
    if ((u8)SBC_A35EC(693)) {
        SBC_A3668();
    }
}

void Zone134438() {
    SBC_A341C(SBC_11AA58());
    if ((u8)SBC_A35EC(691)) {
        SBC_A3668();
    }
}

void Zone134470() {
    SBC_A341C(SBC_11AA58());
    if ((u8)SBC_A35EC(692)) {
        SBC_A3668();
    }
}

void Zone1344A8(int p0) {
#ifdef MODULE_SERVER
    SBC_A341C(SBC_11AA58());
    if ((u8)SBC_A35EC(676)) {
        ((VT0*)SBD_4ACB8)->v28(p0);
        SBC_A3668();
    }
#else
    SBC_A341C(SBC_11AA58());
    if ((u8)SBC_A35EC(676)) {
        SBC_80018ACC(SBD_4ACB8, p0);
        SBC_A3668();
    }
#endif
}

void Zone134500(f32 time) {
    SBC_A341C(SBC_11AA58());
    if ((u8)SBC_A35EC(0x2A5)) {
        SEND_U32(FRAMES(time));
        SBC_A3668();
    }
}

void Zone134574(f32 time) {
    SBC_A341C(SBC_11AA58());
    if ((u8)SBC_A35EC(0x2A6)) {
        SEND_U32(FRAMES(time));
        SBC_A3668();
    }
}

void Zone1345E8(f32 time) {
    SBC_A341C(SBC_11AA58());
    if ((u8)SBC_A35EC(0x2A7)) {
        SEND_U32(FRAMES(time));
        SBC_A3668();
    }
}

void Zone13465C(f32 time) {
    SBC_A341C(SBC_11AA58());
    if ((u8)SBC_A35EC(0x2A8)) {
        SEND_U32(FRAMES(time));
        SBC_A3668();
    }
}

void Zone1346D0(f32 time) {
    SBC_A341C(SBC_11AA58());
    if ((u8)SBC_A35EC(0x2A9)) {
        SEND_U32(FRAMES(time));
        SBC_A3668();
    }
}

void Zone134744(int r, int g, int b, int a, int on, f32 time) {
    SZone* self = W_ZONE();
    self->SetFog(30.0f * time, (ZoneColor*)&Color(r, g, b, a), on);
}

void Zone1347E4(int p0, int p1, int p2, f32 time, f32 f) {
    SBC_A341C(SBC_11AA58());
    if ((u8)SBC_A35EC(0x2AB)) {
        SEND_U32(FRAMES(time));
        SEND_F32(f);
        SEND_U8((u8)p0);
        SEND_S16((u16)p1);
        SEND_S16((u16)p2);
        SBC_A3668();
    }
}

void Zone1348E0(int p0, int p1, int p2, f32 time, f32 f) {
    SBC_A341C(SBC_11AA58());
    if ((u8)SBC_A35EC(0x2AC)) {
        SEND_U32(FRAMES(time));
        SEND_F32(f);
        SEND_U8((u8)p0);
        SEND_S16((u16)p1);
        SEND_S16((u16)p2);
        SBC_A3668();
    }
}

void Zone1349DC(int a, int b, f32 x, f32 y) {
    Zone134A24(a, b, 0, x, y);
}

void Zone134A00(int a, int b, f32 x, f32 y) {
    Zone134B34(a, b, 0, x, y);
}

// An object starts with its ID.
static inline u16 ObjectId(const u16* obj) {
    return *obj;
}

void Zone134A24(int p0, int p1, int p2, f32 time, f32 f) {
    int self = SBC_11AA58();
    const u16* obj = (const u16*)SBC_11EA74(p1);
    SBC_A341C(self);
    u16 id = ObjectId(obj);
    if ((u8)SBC_A35EC(0x2AD)) {
        SEND_U32(FRAMES(time));
        SEND_F32(f);
        SEND_U8((u8)p0);
        SEND_S16(id);
        SEND_U8((u8)p2);
        SBC_A3668();
    }
}

void Zone134B34(int p0, int p1, int p2, f32 time, f32 f) {
    int self = SBC_11AA58();
    const u16* obj = (const u16*)SBC_11EA74(p1);
    SBC_A341C(self);
    u16 id = ObjectId(obj);
    if ((u8)SBC_A35EC(0x2AE)) {
        SEND_U32(FRAMES(time));
        SEND_F32(f);
        SEND_U8((u8)p0);
        SEND_S16(id);
        SEND_U8((u8)p2);
        SBC_A3668();
    }
}

void Zone134C44(int p0, int p1, f32 time, f32 f) {
    SBC_A341C(SBC_11AA58());
    if ((u8)SBC_A35EC(0x2AF)) {
        SEND_U32(FRAMES(time));
        SEND_F32(f);
        SEND_U8((u8)p0);
        SEND_S16((u16)p1);
        SBC_A3668();
    }
}

void Zone134D24(int p0, int p1, f32 time, f32 f) {
    SBC_A341C(SBC_11AA58());
    if ((u8)SBC_A35EC(0x2B0)) {
        SEND_U32(FRAMES(time));
        SEND_F32(f);
        SEND_U8((u8)p0);
        SEND_S16((u16)p1);
        SBC_A3668();
    }
}

void Zone134E04(int on) {
    u8* self = (u8*)SBC_11AA58();
    self[ZOFF(0x53A)] = on != 0;
}

void Zone134E3C(int on) {
    u8* self = (u8*)SBC_11AA58();
    self[ZOFF(0x53B)] = on != 0;
}

void Zone134E74() {
    SBC_A341C(SBC_11AA58());
    if ((u8)SBC_A35EC(667)) {
        SBC_A3668();
    }
}

void Zone134EAC(int p0, int p1) {
#ifdef MODULE_SERVER
    SBC_A341C(SBC_11AA58());
    if ((u8)SBC_A35EC(668)) {
        ((VT0*)SBD_4ACB8)->v28(p0);
        ((VT0*)SBD_4ACB8)->v28(p1);
        SBC_A3668();
    }
#else
    SBC_A341C(SBC_11AA58());
    if ((u8)SBC_A35EC(668)) {
        SBC_80018ACC(SBD_4ACB8, p0);
        SBC_80018ACC(SBD_4ACB8, p1);
        SBC_A3668();
    }
#endif
}

void Zone134F24(int p0) {
#ifdef MODULE_SERVER
    SBC_A341C(SBC_11AA58());
    if ((u8)SBC_A35EC(669)) {
        ((VT0*)SBD_4ACB8)->v28(p0);
        SBC_A3668();
    }
#else
    SBC_A341C(SBC_11AA58());
    if ((u8)SBC_A35EC(669)) {
        SBC_80018ACC(SBD_4ACB8, p0);
        SBC_A3668();
    }
#endif
}

void Zone134F7C(int p0, int p1, int p2, int p3) {
#ifdef MODULE_SERVER
    SBC_A341C(SBC_11AA58());
    if ((u8)SBC_A35EC(670)) {
        ((VT0*)SBD_4ACB8)->v28(p0);
        ((VT0*)SBD_4ACB8)->v28(p1);
        ((VT0*)SBD_4ACB8)->v28(p2);
        ((VT0*)SBD_4ACB8)->v28(p3);
        SBC_A3668();
    }
#else
    SBC_A341C(SBC_11AA58());
    if ((u8)SBC_A35EC(670)) {
        SBC_80018ACC(SBD_4ACB8, p0);
        SBC_80018ACC(SBD_4ACB8, p1);
        SBC_80018ACC(SBD_4ACB8, p2);
        SBC_80018ACC(SBD_4ACB8, p3);
        SBC_A3668();
    }
#endif
}

void Zone135024(int p0) {
#ifdef MODULE_SERVER
    SBC_A341C(SBC_11AA58());
    if ((u8)SBC_A35EC(671)) {
        ((VT0*)SBD_4ACB8)->v10((u16)p0);
        SBC_A3668();
    }
#else
    SBC_A341C(SBC_11AA58());
    if ((u8)SBC_A35EC(671)) {
        SBC_80018A94(SBD_4ACB8, (s16)(u16)p0);
        SBC_A3668();
    }
#endif
}

void Zone135080(int p0) {
#ifdef MODULE_SERVER
    SBC_A341C(SBC_11AA58());
    if ((u8)SBC_A35EC(672)) {
        ((VT0*)SBD_4ACB8)->v28(p0);
        SBC_A3668();
    }
#else
    SBC_A341C(SBC_11AA58());
    if ((u8)SBC_A35EC(672)) {
        SBC_80018ACC(SBD_4ACB8, p0);
        SBC_A3668();
    }
#endif
}

void Zone1350D8(int p0, int p1) {
#ifdef MODULE_SERVER
    SBC_A341C(SBC_11AA58());
    if ((u8)SBC_A35EC(673)) {
        ((VT0*)SBD_4ACB8)->v28(p0);
        ((VT0*)SBD_4ACB8)->v28(p1);
        SBC_A3668();
    }
#else
    SBC_A341C(SBC_11AA58());
    if ((u8)SBC_A35EC(673)) {
        SBC_80018ACC(SBD_4ACB8, p0);
        SBC_80018ACC(SBD_4ACB8, p1);
        SBC_A3668();
    }
#endif
}

void Zone135150(int p0) {
#ifdef MODULE_SERVER
    SBC_A341C(SBC_11AA58());
    if ((u8)SBC_A35EC(674)) {
        ((VT0*)SBD_4ACB8)->v28(p0);
        SBC_A3668();
    }
#else
    SBC_A341C(SBC_11AA58());
    if ((u8)SBC_A35EC(674)) {
        SBC_80018ACC(SBD_4ACB8, p0);
        SBC_A3668();
    }
#endif
}

void Zone1351A8(const char* text) {
    SBC_A341C(SBC_11AA58());
    void* s = BeginMsg(0x2A3);
    u32 n = SBC_800D685C((int)text) + 1;
    SBC_80018ACC((int)s, n);
    SBC_80018B8C(s, (void*)text, n);
    W_SENDER->Send();
}

int Zone135228() {
#ifdef MODULE_SERVER
    return SBC_1091D4(*(int*)((u8*)SBC_11AA58() + 0x104), 0, 0, 4);
#else
    return SBC_1091D4(*(int*)((u8*)SBC_11AA58() + 0xC0), 0, 0, 4);
#endif
}

int Zone13525C() {
#ifdef MODULE_SERVER
    return SBC_1091D4(*(int*)((u8*)SBC_11AA58() + 0x104), 0, 0, 3);
#else
    return SBC_1091D4(*(int*)((u8*)SBC_11AA58() + 0xC0), 0, 0, 3);
#endif
}

int Zone135290(int p0) {
    SBC_11AA58();
    return SBC_1091D4(p0, 0, 0, 4);
}

void Zone1352D0(int arg0) {
#ifdef MODULE_SERVER
    if (arg0 == (s32) M2C_FIELD(((void*)SBC_11AA58()), s32 *, 0x104)) {
loop_1:
        goto loop_1;
    }
    SBC_1091D4((int)(arg0), (int)(0), (int)(0), (int)(3));

#else
    if (arg0 == (s32) M2C_FIELD(((void*)SBC_11AA58()), s32 *, 0xC0)) {
loop_1:
        goto loop_1;
    }
    SBC_1091D4((int)(arg0), (int)(0), (int)(0), (int)(3));

#endif
}

int Zone135320() {
#ifdef MODULE_SERVER
    int t0 = SBC_11AA58();
    SBC_1091D4(*(int*)((u8*)t0 + 0x104), 0, 0, 4);
    return SBC_106D88((int)((u8*)t0 + 0x520));
#else
    int t0 = SBC_11AA58();
    SBC_1091D4(*(int*)((u8*)t0 + 0xC0), 0, 0, 4);
    return SBC_106D88((int)((u8*)t0 + 0x4E0));
#endif
}

void Zone135368() {
    CellArray::Iterator it = CellArray::Iterator(W_ZONES);
    for (; !it.IsEnd(); it.Next()) {
        MoveZone(*(int*)((u8*)it.Get() + CELL_ZONE_ID), 0, 0, 4);
    }
}

void Zone1353E4(void* list) {
    ScriptObject* obj = GetScriptObject(list);
    CellArray::Iterator it = CellArray::Iterator(W_ZONES);
    for (; !it.IsEnd(); it.Next()) {
        ScriptValue v = ScriptValue::Make((*(int*)((u8*)it.Get() + CELL_ZONE_ID) << 2) | 1);
        if (!ScriptArrayContains(obj, &v)) {
            MoveZone(*(int*)((u8*)it.Get() + CELL_ZONE_ID), 0, 0, 4);
        }
    }
}

void Zone1354AC(int p0, int p1, int p2, int p3) {
#ifdef MODULE_SERVER
    SBC_135504(*(int*)((u8*)SBC_11AA58() + 0x104), p0, p1, p2, p3);
#else
    SBC_135504(*(int*)((u8*)SBC_11AA58() + 0xC0), p0, p1, p2, p3);
#endif
}

int Zone135504(int p0, int p1, int p2, int p3, int p4) {
    return SBC_1094D4(p0, p1, 0, p3, (u8)(p4 != 0), (u16)p2);
}

void Zone13553C(void* list, int map, int point, int a, int b) {
    ScriptObject* obj = GetScriptObject(list);
    MapSet maps;
    maps.mCount = 0;
    for (int i = 0; i < GetScriptSlot(obj, 0).ToInt(); i++) {
        int m = GetScriptElement(obj, i).ToInt();
        if (!maps.Add(m)) {
            ZHANG();
        }
        if (m == map) {
            ZHANG();
        }
    }
    MoveMaps(&maps, map, 0, a, (bool)b, point, 0);
}

void Zone135684(void* list, int map, int point, int a, int b, const char* c) {
    ScriptObject* obj = GetScriptObject(list);
    MapSet maps;
    maps.mCount = 0;
    for (int i = 0; i < GetScriptSlot(obj, 0).ToInt(); i++) {
        int m = GetScriptElement(obj, i).ToInt();
        if (!maps.Add(m)) {
            ZHANG();
        }
        if (m == map) {
            ZHANG();
        }
    }
    MoveMaps(&maps, map, 0, a, (bool)b, point, c);
}

// (names: the players to move)
void Zone1357D0(ScriptValue* names, int map, int point, int a, int b) {
    ScriptObject* obj = CheckScriptZero(names);
    SCreature* players[MAX_PLAYERS];
    for (int k = MAX_PLAYERS; k-- > 0;) {
        players[k] = 0;
    }
    u32 zone = 0;
    for (int i = 0; i < ElementCount(obj); i++) {
        CollectPlayer(obj, WorldKeyB(WorldLookup(ScriptNameId(ScriptValueText(&GetScriptElement(obj, i))))), players, zone);
    }
    MovePlayers(players, map, 0, a, (bool)b, point);
}

int Zone1359B0(int p0, int p1) {
    return SBC_109C58(p0, 0, 0, (u16)p1);
}

int Zone1359E0(int p0) {
    return SBC_1091D4(p0, 0, 0, 3);
}

void Zone135A0C(f32 f, f32 x0, f32 y0, f32 z0, f32 x1, f32 y1, f32 z1) {
    SZone* self = W_ZONE();
    Vec3 from;
    from.x = x0;
    from.y = y0;
    from.z = z0;
    Vec3 to;
    to.x = x1;
    to.y = y1;
    to.z = z1;
    self->Send288(&from, &to, f);
}

void Zone135A80(u32 a, u32 b, f32 x, f32 y, f32 z) {
    SZone* self = W_ZONE();
    Vec3 at;
    at.x = x;
    at.y = y;
    at.z = z;
    self->Send289(&at, a, b);
}

void Zone135AF0(u32 a, u32 b, f32 x, f32 y, f32 z) {
    SZone* self = W_ZONE();
    Vec3 at;
    at.x = x;
    at.y = y;
    at.z = z;
    self->Send28A(&at, a, b);
}

void Zone135B60(int point, u32 a, u32 b, f32 height) {
    int self = SBC_11AA58();
    Vec2 pos;
    f32 angle;
    u8 ok = W_ROUTE_POINT(SBC_B1AC(self), point, &pos);
    if (!ok) {
        ok = W_ROUTE_SPOT(SBC_B1AC(self), point, &pos, &angle);
    }
    if (!ok) {
        ZHANG();
    }
    Vec3 at;
    at.x = pos.x;
    at.y = height;
    at.z = pos.y;
    ((SZone*)self)->Send289(&at, a, b);
}

int Zone135C18(int p0, int p1, int p2) {
    int t0 = SBC_11AA58();
    int t2 = SBC_11EA74(SBC_11EAB0(p0));
    return SBC_104E80(t0, t2, p1, p2);
}

int Zone135C80(int p0, int p1) {
    return SBC_104F20(SBC_11AA58(), p0, p1);
}

void Zone135CC4(int arg0, int arg1, f32 farg0) {
    if (!(farg0 > 0.0f)) {
loop_1:
        goto loop_1;
    }
    SBC_1050CC(SBC_11AA58(), (int)(arg0), (int)(arg1), (f32)(farg0));
}

int Zone135D34(int p0, int p1) {
    return SBC_105170(SBC_11AA58(), p0, p1);
}

int Zone135D78(int p0, int p1, f32 fp0) {
    return SBC_104FA4(SBC_11AA58(), p0, p1, fp0);
}

int Zone135DCC(int p0, int p1) {
    return SBC_105048(SBC_11AA58(), p0, p1);
}

int Zone135E10(int p0, int p1, f32 fp0) {
    return SBC_105434(SBC_11AA58(), p0, p1, fp0);
}

void Zone135E64(u32 a, u32 b) {
    W_ZONE()->Send291(0.0f, a, b);
}

int Zone135EB4(f32 fp0) {
    return SBC_1051F4(SBC_11AA58(), fp0);
}

void Zone135EE8(u32 a, u32 b, f32 x, f32 z, f32 y, f32 f0, f32 f1, f32 f2) {
    SZone* self = W_ZONE();
    Vec3 at;
    at.x = x;
    at.y = y;
    at.z = z;
    self->Send293(&at, f0, f1, f2, a, b);
}

int Zone135F70(int p0, int p1) {
    return SBC_1053C0(SBC_11AA58(), p0, p1);
}

void Zone135FB4(const char* name) {
    SZone* self = W_ZONE();
    u8* c = (u8*)WorldLookup(ScriptNameId(name));
    Vec3 at(*(f32*)(c + 0x28), 0.0f, *(f32*)(c + 0x2C));
    self->Send295(&at);
}

int Zone13601C(f32 fp0) {
    return SBC_1055A0(SBC_11AA58(), fp0);
}

int Zone136050() {
    return SBC_105614(SBC_11AA58(), 0, 0);
}

int Zone13607C(f32 fp0) {
    return SBC_105434(SBC_11AA58(), 0, 0, fp0);
}

int Zone1360B8(f32 fp0) {
    return SBC_105688(SBC_11AA58(), fp0);
}

int Zone1360EC(int p0) {
    return SBC_1056EC(SBC_11AA58(), p0);
}

int Zone136120(int p0) {
    return SBC_1059E0(SBC_11AA58(), (u8)(p0 != 0));
}

int Zone13615C(int p0) {
    return SBC_105A58(SBC_11AA58(), (u8)(p0 != 0));
}

void Zone136198(int r0, int g0, int b0, int r1, int g1, int b1, int frames) {
    W_ZONE()->SetColors01((ZoneColor*)&Color(r0, g0, b0, 0xFF), (ZoneColor*)&Color(r1, g1, b1, 0xFF), frames);
}

void Zone136220(int r0, int g0, int b0, int r1, int g1, int b1, int frames) {
    W_ZONE()->SetColors23((ZoneColor*)&Color(r0, g0, b0, 0xFF), (ZoneColor*)&Color(r1, g1, b1, 0xFF), frames);
}

int Zone1362A8(int p0) {
    return SBC_105D30(SBC_11AA58(), p0);
}

int Zone1362DC(int p0) {
    return SBC_105D5C(SBC_11AA58(), p0);
}

void Zone136310(int arg0, int arg1, u32 arg2, u8 arg3, int arg4, f32 farg0, f32 farg1, f32 farg2, f32 farg3, int arg_sp0) {
    if (arg0 < 0) {
loop_1:
        goto loop_1;
    }
    if (arg1 < 0) {
loop_3:
        goto loop_3;
    }
    SBC_A341C((int)(((void*)SBC_11AA58())));
    if (((u8)SBC_A35EC((int)(0x2BA))) != 0) {
#ifdef MODULE_SERVER
        WSTREAM->W32(arg2);
        WSTREAM->S16(arg0);
        WSTREAM->S16(arg1);
        WSTREAM->F32(farg0);
        WSTREAM->F32(farg1);
        WSTREAM->F32(farg2);
        WSTREAM->F32(farg3);
        WSTREAM->U8((u8)(s8)arg3);
        WSTREAM->S8(arg4);
#else
        SBC_80018ACC((int)((*(void**)&SBD_4ACB8)), (int)(arg2));
        SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)((s16) arg0));
        SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)(arg1));
        SBC_80018B2C((int)((*(void**)&SBD_4ACB8)), (f32)(farg0));
        SBC_80018B2C((int)((*(void**)&SBD_4ACB8)), (f32)(farg1));
        SBC_80018B2C((int)((*(void**)&SBD_4ACB8)), (f32)(farg2));
        SBC_80018B2C((int)((*(void**)&SBD_4ACB8)), (f32)(farg3));
        SBC_80018A7C((int)((*(void**)&SBD_4ACB8)), (u8)(arg3));
        SBC_80018A64((void*)((*(void**)&SBD_4ACB8)), (s8)(arg4));
#endif
        SBC_A3668();
    }
}

void Zone136454(int a, int b, u32 c, int d, int e, int f, f32 g, f32 h) {
    if (a < 0) {
        ZHANG();
    }
    if (b < 0) {
        ZHANG();
    }
    SBC_A341C(SBC_11AA58());
    if ((u8)SBC_A35EC(0x2BB)) {
#ifdef MODULE_SERVER
        WSTREAM->W32(c);
        WSTREAM->S16(a);
        WSTREAM->S16(b);
        WSTREAM->W16(e);
        WSTREAM->F32(g);
        WSTREAM->F32(h);
        WSTREAM->U8(d);
        WSTREAM->S8(f);
#else
        SEND_U32(c);
        SEND_S16(a);
        SEND_S16(b);
        SEND_S16((u16)e);
        SEND_F32(g);
        SEND_F32(h);
        SEND_U8(d);
        SEND_S8(f);
#endif
        SBC_A3668();
    }
}

void Zone136584(int arg0, int arg1, u32 arg2, u8 arg3, int arg_sp0) {
    if (arg0 < 0) {
loop_1:
        goto loop_1;
    }
    if (arg1 < 0) {
loop_3:
        goto loop_3;
    }
    SBC_A341C((int)(((void*)SBC_11AA58())));
    if (((u8)SBC_A35EC((int)(0x2BC))) != 0) {
#ifdef MODULE_SERVER
        WSTREAM->W32(arg2);
        WSTREAM->S16(arg0);
        WSTREAM->S16(arg1);
        WSTREAM->U8((u8)(s8)arg3);
#else
        SBC_80018ACC((int)((*(void**)&SBD_4ACB8)), (int)(arg2));
        SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)((s16) arg0));
        SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)(arg1));
        SBC_80018A7C((int)((*(void**)&SBD_4ACB8)), (u8)(arg3));
#endif
        SBC_A3668();
    }
}

void Zone136640(int arg0, u32 arg1) {
    if (arg0 < 0) {
loop_1:
        goto loop_1;
    }
    SBC_A341C((int)(((void*)SBC_11AA58())));
    if (((u8)SBC_A35EC((int)(0x2BD))) != 0) {
#ifdef MODULE_SERVER
        WSTREAM->W32(arg1);
        WSTREAM->S16(arg0);
#else
        SBC_80018ACC((int)((*(void**)&SBD_4ACB8)), (int)(arg1));
        SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)((s16) arg0));
#endif
        SBC_A3668();
    }
}

void Zone1366C0() {
    SBC_A341C(SBC_11AA58());
    if ((u8)SBC_A35EC(702)) {
        SBC_A3668();
    }
}

void Zone1366F8() {
    SBC_A341C(SBC_11AA58());
    if ((u8)SBC_A35EC(703)) {
        SBC_A3668();
    }
}

void Zone136730(int on) {
    u8* self = (u8*)SBC_11AA58();
    if (on) {
        self[ZOFF(0x23C)] |= 1;
    } else {
        ((s8*)self)[ZOFF(0x23C)] &= ~1;
    }
}

u8* Zone136780(void* p) {
    u8* q = (u8*)SBC_1017EC(p);
    return q ? q + ZOFF(0x2266C) : 0;
}
