// Hand-written part 3 of ZoneApi132450.cpp (batch 53). Names are
// placeholders (alone address). Included last, as part 2.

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
u8 ScriptArrayContains(ScriptObject* obj, const ScriptValue* value);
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
    ((SCreature*)c)->CallMethod((const char*)&SBD_2F530, 0, 0);
    ((SCreature*)c)->CallMethod((const char*)&SBD_2F540, 0, 0);
    if (*(int*)(self + PLAYER_EVENT)) {
        ((WCreatureVT*)c)->v144(*(int*)(self + PLAYER_EVENT_ARG), 100000);
    }
    return c + 0x60;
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

static inline void SetCountZ(ScriptObject* obj, int n) {
    SetScriptSlot(obj, 0, ScriptValue::Make((n << 2) | 1));
}

static inline int AliveId(u8* c) {
    int* s = *(int**)(c + 0x258);
    return s ? ((VT0*)s)->v14() : 0;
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

void Zone13395C() {
    for (u16 i = 0; i < sMarkCount; i++) {
        MarkEntry* m = &sMarks[i];
        if (*(s8*)&m->mHit) {
            SBC_133660(m->mId);
        } else {
            SBC_1336F4(m->mId);
        }
    }
    sMarkCount = 0;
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

void Zone134744(int r, int g, int b, int a, int on, f32 time) {
    SZone* self = W_ZONE();
    self->SetFog(30.0f * time, (ZoneColor*)&Color(r, g, b, a), on);
}

static inline void* BeginMsg(u16 id) {
    return W_SENDER->Begin(id);
}

void Zone1351A8(const char* text) {
    SBC_A341C(SBC_11AA58());
    void* s = BeginMsg(0x2A3);
    u32 n = SBC_800D685C((int)text) + 1;
    SBC_80018ACC((int)s, n);
    SBC_80018B8C(s, (void*)text, n);
    W_SENDER->Send();
}

// The zone id in a zone-list cell (server cells are 0x44 bigger before it).
#ifdef MODULE_SERVER
#define CELL_ZONE_ID 0x104
#else
#define CELL_ZONE_ID 0xC0
#endif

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
    // (read as a u32, as in PartyIter and SAccountPlayer.cpp's FollowerIter:
    // the original reloads the index here but reuses the loop's count, and
    // keeps the iterator on the stack; those two add an empty destructor,
    // which changes nothing here)
    SCreature* Get() { return mRing->At(*(u32*)&mIndex); }
    void Next() {
        if (mIndex < mRing->mCount) {
            mIndex++;
        }
    }

    FollowerRing* mRing;
    int mIndex;
};

// NONMATCHING (98.7%): the players array and the base register swap (r30/r31),
// the name temp sits above the Make copy (0x14 against 0x10), and `point`
// is narrowed at the call (an int parameter, as Zone13553C; scored 97.4%
// with the symbol renamed, so not kept). Tried without gain: the follower
// walk as an inline function, a named or reference-bound name value, the
// locals declared in other orders.
void Zone1357D0(ScriptValue* names, int map, int point, int a, int b) {
    SPlayer* p;
    ScriptObject* obj = CheckScriptZero(names);
    SCreature* players[MAX_PLAYERS];
    for (int k = MAX_PLAYERS; k-- > 0;) {
        players[k] = 0;
    }
    u32 zone = 0;
    for (int i = 0; i < GetScriptSlot(obj, 0).ToInt(); i++) {
        p = WorldKeyB(WorldLookup(ScriptNameId(ScriptValueText(&GetScriptElement(obj, i)))));
        FollowerIter it((FollowerRing*)((u8*)p + 0x504));
        for (; it.More(); it.Next()) {
            SCreature* f = it.Get();
            ScriptValue v = ScriptValue::Make(ScriptRawOf((u8*)f + 0x60));
            if (!ScriptArrayContains(obj, &v)) {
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
    MovePlayers(players, map, 0, a, (bool)b, point);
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

void Zone135E64(u32 a, u32 b) {
    W_ZONE()->Send291(0.0f, a, b);
}

void Zone135EE8(u32 a, u32 b, f32 x, f32 z, f32 y, f32 f0, f32 f1, f32 f2) {
    SZone* self = W_ZONE();
    Vec3 at;
    at.x = x;
    at.y = y;
    at.z = z;
    self->Send293(&at, f0, f1, f2, a, b);
}

void Zone135FB4(const char* name) {
    SZone* self = W_ZONE();
    u8* c = (u8*)WorldLookup(ScriptNameId(name));
    Vec3 at(*(f32*)(c + 0x28), 0.0f, *(f32*)(c + 0x2C));
    self->Send295(&at);
}

void Zone136198(int r0, int g0, int b0, int r1, int g1, int b1, int frames) {
    W_ZONE()->SetColors01((ZoneColor*)&Color(r0, g0, b0, 0xFF), (ZoneColor*)&Color(r1, g1, b1, 0xFF), frames);
}

void Zone136220(int r0, int g0, int b0, int r1, int g1, int b1, int frames) {
    W_ZONE()->SetColors23((ZoneColor*)&Color(r0, g0, b0, 0xFF), (ZoneColor*)&Color(r1, g1, b1, 0xFF), frames);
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
