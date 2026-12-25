// A zone on the host (alone and ->): its creatures, script image and
// action queue. Placeholder names.
// NONMATCHING: a draft; most functions are not written yet. The layout is in
// game/SCreature.h (class SZone).
// Server CanSleep (87.5%): the original keeps the players loop's shape (b to
// the test, body `li r3,0; b end`) with no found flag or Next call left.
// Batch 59 tried: `return 0` in a for/while body (becomes an if), the flag as
// int/u8/s32 or a count, a goto, the loop in an inline returning bool.
// Exact with a test the compiler folds late: `found = true; if (found) return 0;`
// in the loop. Not kept: always true, and what the original tested is unknown.
// Also exact, and not kept for the same reason: a null test of a pointer to the iterator.
// Batch 2026-12-24, about 50 forms, none exact: an unused creature local, switch or
// do/while bodies, the loop condition behind iterator methods, a bool or count helper
// (also nested, or joined with the lock test in one return), a result variable, a
// filter functor. A plain `return 0` body is one instruction short (the loop
// becomes an if).
// 2026-12-25: exact under optimization_level 2 with a for loop over the players that reads
// an unused creature and returns 0 (mvit/homeland at 7f53389). Not kept: the loop always
// leaves on its first pass. Without the unused read, or without the pragma, 67.6%; a plain
// `if` 72.4%.
#include "game/SCreature.h"
#include "game/main/CellArray.h"
#include "game/StateS.h"
#include "game/HostMsg.h"
#include "game/Random.h"
#include "PowerPC_EABI_Support/include/float.h"

// Unreferenced file statics (as in AppearanceCCreature).
static u32 sRed = 0xA40025FF;
static u32 sYellow = 0xFFD63FFF;
static u32 sGreen = 0x67CC67FF;
static u8 sUnkC = 1;
static f64 sUnk10 = 3.0;
static f64 sUnk18 = 0.5;
#include "game/ServerPtmf.h"

// A script value (as in RandomScript145948.cpp).
struct ScriptValue {
    ScriptValue() {}
    static ScriptValue Make(int raw);
    int ToInt() const;
    int mRaw;
};
void* ScriptCreate(void* table, const char* name, char* text, int argc, ScriptValue* argv);
int GetModeFrameCount();
void ZoneLoad(SZone* zone);            // alone 0x10722C (placeholder)
void ZoneUpdate1017BC(SZone* zone);    // alone 0x1017BC (placeholder)
void ScriptRelease(void* self);        // alone 0x11E870 (placeholder)
void FindPlace(Vec2* out, struct Camera* area, const Vec2* pos, struct PlaceObject* obj, u8 strict);
void Host106B04(ZoneTask* task, int mode, u8* script); // unk_106A78.cpp (placeholder)
extern s8 gZonesActive;                // alone .bss 0x49A3A (placeholder)

extern CellArray sZones; // the zones (TObjArray<SZone>)
extern CellArray gNetObjects; // the net objects (creatures and items)
extern ScriptImage gScriptClasses;
ScriptClass* FindScriptClass(void* table, const char* name);
void Host106AE8(void* task); // unk_106A78.cpp (placeholder)
struct ScriptObject;
void ScriptCall11E770(ScriptObject* obj);

// A walk over the creatures in the object table (ObjectIters00B71C.cpp).
struct ObjectRange {
    ObjectRange(Camera* area);
    ObjectRange(void* table, int from, int count);
    void Next();

    SCreature** mBegin;
    SCreature** mEnd;
    SCreature** mCur;
};

#ifdef MODULE_SERVER
#define ZONE_PLAYER_MAX 0x23
#else
#define ZONE_PLAYER_MAX 0x12
#endif

// A walk over the creatures in an area (ObjectIters00B71C.cpp).
struct CreatureIter {
    CreatureIter(Camera* area);
    CreatureIter(void* table, int from, int count);
    void Next();

    SCreature** mBegin;
    SCreature** mEnd;
    SCreature** mCur;
};










// The creatures here that pass a test, sorted by an order (placeholders).
struct CreaturePredicate {
    virtual u8 Test(SCreature* c); // slot 0x08
};
struct CreatureOrder {
    virtual int Compare(SCreature* a, SCreature* b); // slot 0x08
};
#ifdef MODULE_SERVER
#define lbl_2_bss_57D74 lbl_4_bss_535C4
#endif
extern CreatureOrder* lbl_2_bss_57D74; // the order qsort uses (unk_10711C.cpp)
extern "C" void qsort(void* base, u32 count, u32 size, int (*compare)(const void*, const void*));
static int CompareCreatures(const void* a, const void* b);



int UnkModeFrameFunc(int start);
void Host106F04(ZoneTask* task); // unk_106A78.cpp (placeholder)
void EventTick(ZoneEvent* ev);               // Host10DBD4.cpp








// SerLoader.cpp's route lookups, called with this unit's argument types.
#define fn_2_18240 RouteRandomPoint__FPC11CameraFieldUsP4Vec2
#define fn_2_18370 RouteRandomAreaPoint__FP11CameraFieldP4Vec2
#define fn_2_16D20 RoutePoint__FP11CameraFieldUsP4Vec2
int TakeZoneSlot(Zone* zone, SCreature* c, int from, int to); // ZoneSlots.cpp
extern "C" u8 fn_2_18240(CameraField* loader, u16 entry, Vec2* out);
extern "C" void fn_2_18370(CameraField* loader, Vec2* out);
extern "C" u8 fn_2_16D20(void* field, int point, Vec2* out);
f32 GetModelSize(int kind);

static inline bool HasSlot(Zone* zone, SCreature* c) {
    for (int i = 0; i < ZONE_SLOTS; i++) {
        if (zone->mTable.mSlots[i] == c) {
            return true;
        }
    }
    return false;
}

static inline int ClearSlot(Zone* zone, SCreature* c) {
    int i = ZONE_SLOTS;
    while (i--) {
        if (zone->mTable.mSlots[i] == c) {
            zone->mTable.mSlots[i] = 0;
            return i;
        }
    }
    return -1;
}





void ScriptInit(void* self, void* cls, SCreature* owner); // alone 0x11EA1C (placeholder)
f32 GetDirAngle(s8 dir);

#ifdef MODULE_SERVER
#define ZONE_TASK_THREAD 0x524
#else
#define ZONE_TASK_THREAD 0x4E4
#endif


#ifdef MODULE_SERVER
#define fn_2_C945C fn_4_142C8
#define fn_2_C94B4 fn_4_14320
#endif
extern "C" SCreature* fn_2_C945C(int kind, int arg);           // unk_0C8F48.cpp (placeholder)
extern "C" SCreature* fn_2_C94B4(int id, int a, int b, int c); // unk_0C8F48.cpp (placeholder)



// The creature tables a zone creates from (unk_0C8F48.cpp; placeholders).
SCreature* MakeCreature0(int id);
SCreature* MakeCreature1(int id);
SCreature* MakeCreature2(int id);
SCreature* MakeCreature3(int id);




// The zone events (ZoneEvent, Host10DBD4.cpp; placeholders).
void Host10DD30(void* event, s16 id, u16 a, s16 b);
void Host10DD80(void* event);
void Host10E0B0(void* event);
u8 EventHasEntries(ZoneEvent* ev);
u8 EventCheckSpawn(ZoneEvent* ev);
void EventAddEntry(ZoneEvent* ev, ScriptClass* cls, int kind, u16 weight);
SCreature* EventSpawnAt(ZoneEvent* ev, const Vec2* pos, int b);
void EventTrySpawn(ZoneEvent* ev);

static inline void RepeatHost10DD80(ZoneEvent* ev, int n) {
    while (n-- > 0) {
        Host10DD80(ev);
    }
}

static inline void RepeatEventTrySpawn(ZoneEvent* ev, int n) {
    while (n-- > 0) {
        EventTrySpawn(ev);
    }
}








// FindPlace seen as returning its spot (the out pointer is the hidden
// return slot), which lets Place hand its own return slot through.
extern "C" Vec2 FindPlace__FP4Vec2P6CameraPC4Vec2P11PlaceObjectUc(struct Camera* area, const Vec2* pos, struct PlaceObject* obj, u8 strict);





















// ---- batch 13 ----

struct ScriptObject;
struct ScriptManager;
void* ScriptObjArrayAlloc(void* p);                                // alone 0x11EF0C
void FillCreatureArray(ScriptObject* obj, u8** creatures, int count); // CreatureArray14A140.cpp
int ScriptRawOf(void* p);
void ScriptCall11E7A0(void* p, ScriptManager* mgr);
void ScriptCall11E770(ScriptObject* obj);
SAccountPlayer* FirstAccountPlayer(); // alone 0xC9C70 (placeholder)
u8 IsCaptureZone(int zone);           // Host118864.cpp
void CallCaptureSub(SZone* zone);     // Host118864.cpp
extern u8 gCaptureWaiting;            // Host118864.cpp
extern int lbl_804D6DA4;              // online (main.dol)
#ifdef MODULE_SERVER
#define fn_2_101C24 fn_4_58428
#define fn_2_B2D0 fn_4_9F84
#endif
extern "C" void fn_2_101C24(SZone* zone);            // SZoneManager.cpp (placeholder)
extern "C" void fn_2_B2D0(SZone* zone, u16 a, int b, int c); // (placeholder)
extern "C" void ClearUnlinkedRouteNodes(SZone* zone);              // (placeholder)

// The creature table walked by kind (ObjectIters00B71C.cpp).
struct KindRange {
    KindRange(void* table, int from, int count, int kind);
    void Next();

    SCreature** mBegin;
    SCreature** mEnd;
    SCreature** mCur;
    int mKind;
};


inline KindRange ZonePlayers(SZone* zone) {
    return KindRange(zone, 0, ZONE_PLAYER_MAX, 0x8011);
}

// Whether the zone may stop running: no player in it and not locked.
extern "C" void* fn_8001983C(void* array, u16 id); // a net object by ID (main.dol)
extern CellArray gNetObjects; // the net objects (creatures and items)






#ifdef MODULE_SERVER
#define ZONE_OBJ_ARRAY 0x22748
#else
#define ZONE_OBJ_ARRAY 0x22708
#endif


#ifdef MODULE_SERVER
#define ZONE_CAPTURE_BUSY 0x524
#else
#define ZONE_CAPTURE_BUSY 0x4E4
#endif







#ifdef MODULE_SERVER
#define ZONE_OBJ_4E0 0x520
#else
#define ZONE_OBJ_4E0 0x4E0
#endif
void Host106C88(ZoneTask* task, int unused, int result); // unk_106A78.cpp (placeholder)



// The zone camera messages 0x286-0x299: they need the camera object at
// +0x4E0 to be active (its word at +0x4E4). Alone has all of them; the
// -> only 0x295-0x299.
#define ZONE_CAMERA_ACTIVE (ZONE_OBJ_4E0 + 4)
#define ZONE_NEED_CAMERA()                                 \
    if (*(int*)((u8*)this + ZONE_CAMERA_ACTIVE) == 0) {    \
        HANG();                                            \
    }

#ifdef MODULE_SERVER
#endif
extern "C" void SetFixedView(void* obj, Vec3* a, Vec3* b, f32 c); // (placeholder)





















#ifdef MODULE_SERVER
#define fn_2_A3E6C fn_4_70CF0
#endif
extern "C" u32 fn_2_A3E6C(void* account); // (placeholder)
extern u32 lbl_804D9534;                  // main.dol (placeholder)


// Client messages 0x166/0x167 (GameObject.cpp's table; placeholder layout).
struct CreatureMsg {
    /* 0x0 */ u16 m0;
    /* 0x2 */ u16 mPlayer;
    /* 0x4 */ s16 mIndex;
};
extern "C" int sprintf(char* out, const char* format, ...);



u8 ScriptValueIsTrue(ScriptValue* v);





static inline void SendColors(u16 id, u8 r0, u8 g0, u8 b0, u8 r1, u8 g1, u8 b1, int time) {
    if (BeginHostMsg(id)) {
        HostWriteU8(r0);
        HostWriteU8(g0);
        HostWriteU8(b0);
        HostWriteU8(r1);
        HostWriteU8(g1);
        HostWriteU8(b1);
        HostWriteS16(time);
        EndHostMsg();
    }
}





static inline void SendFog(s16 time, u8 r, u8 g, u8 b, u8 a, u8 x) {
    if (BeginHostMsg(0x2AA)) {
        HostWriteS16(time);
        HostWriteU8(r);
        HostWriteU8(g);
        HostWriteU8(b);
        HostWriteU8(a);
        HostWriteU8(x);
        EndHostMsg();
    }
}




#ifdef MODULE_SERVER
#define fn_2_1641C fn_4_10DD0
#define fn_2_162B8 fn_4_10C6C
#endif
extern "C" void fn_2_1641C(CameraField* loader, u16 id, int a, int b); // (placeholder)
extern "C" void fn_2_162B8(CameraField* loader, u16 id);               // (placeholder)








static inline void SendSlotTime(u16 id, f32 time) {
    if (BeginHostMsg(0x27E)) {
        HostWriteU16(id);
        HostWriteFloat(time);
        EndHostMsg();
    }
}


#ifdef MODULE_SERVER
#define fn_2_C9E5C fn_4_14E08
#define fn_2_101B6C fn_4_58370
#define lbl_2_rodata_5EE10 lbl_4_rodata_26400
#endif
extern int gWorldId;
extern "C" u8 fn_2_C9E5C();                    // (placeholder)
extern "C" void WorldCall1__Fv(int a);         // HostWorldState1431C8.cpp
int HostSay(const char* text, bool a, int b);  // alone 0xA07F0 (placeholder)
extern const char* const lbl_2_rodata_5EE10;   // the ending message (placeholder)
extern "C" void fn_2_101B6C(int map, int a);   // SZoneManager.cpp (placeholder)
void MoveAll(int map, int a, int b, u16 g);    // ZoneManager1088DC.cpp

// (ZoneEntry, where the game's ending leads, is in game/SCreature.h.)


void* SZone::operator new(u32 size) {
    return sZones.Alloc(size);
}
void SZone::Free() {
    if (mState == kStateLoading) {
        HANG();
    }
    CellArray* pool = &sZones;
    pool->Free(pool->IndexOf(this));
}
SZone::SZone(int map) : mTask(this), mSound(this) {
    Init(map);
}
void SZone::Init(int map) {
    mMap = map;
    mState = kStateNew;
    m23C = 0;
    Host106AE8(&mTask);
    m50C = 0xFFFF;
    m538 = 0;
    mLocks = 0;
    m539 = 0;
    m53A = 0;
    m53B = 0;
    m2D190 = 1;
    m2D191 = 1;
    *(Color*)&mColor8 = COLOR_CLEAR;
    m53C = 0;
    for (int i = 0; i < 0x10; i++) {
        mEvents[i].Init(this);
    }
    ResetSlots();
    mImage.SetBuffer(mScriptBuffer, sizeof(mScriptBuffer));
    mInstances.Setup();
    mThreads.Setup((int)this, (int)&mInstances);
    mScript.Init(FindScriptClass(&gScriptClasses, "Zone"), this);
    m534 = 0xFFFF;
    m536 = 0;
    unk4D4 = GetModeFrameCount();
    ResetFrames();
}
void SZone::ResetFrames() {
    mFrames = 0;
    mFrameStart = GetModeFrameCount();
}
SZone::~SZone() {
    if (mState == kStateRunning) {
        mState = kStateSleeping;
        Deactivate();
    }
    if (gNetObjects.mFlags & CellArray::FLAG_INIT) {
        ObjectRange range = ObjectRange((Camera*)this);
        while (range.mCur < range.mEnd) {
            SCreature* c = *range.mCur;
            SFellow* fellow = FellowOf(c);
            if (fellow) {
                fellow->ReturnHome();
            } else {
#ifndef MODULE_SERVER
                SAccountPlayer* player = AsAccountPlayer(c);
                if (player) {
                    DropPlayer(player);
                } else
#endif
                {
                    if (c->mType & 0x10) {
                        HANG();
                    }
                    delete c;
                }
            }
            range.Next();
        }
    }
    if (mThreads.mPool.CountUsed() > 0) {
        mThreads.StopAll();
    }
    ScriptCall11E770((ScriptObject*)&mScript);
    mThreads.Reset();
    mInstances.Release();
    mLoader.Release();
}
void SZone::Load() {
    if (mState == kStateNew) {
        ZoneLoad(this);
        mState = kStateLoading;
    }
}
void SZone::LoadScript(u8* data) {
    mImage.Load(data);
    mScript.Init(FindScriptClass(&mImage, "MyZone"), this);
}
void SZone::OnDiscLoaded() {
    mState = kStateLoaded;
    CallMethod("_onDiscLoaded", 0, 0);
}
ZoneTable SZone::Collect(CreaturePredicate* test, CreatureOrder* order) {
    ZoneTable list;
    for (CreatureIter it = CreatureIter((Camera*)this); it.mCur < it.mEnd; it.Next()) {
        SCreature* c = *it.mCur;
        if (!test || test->Test(c)) {
            for (int i = 0; i < ZONE_SLOTS; i++) {
                if (!list.mSlots[i]) {
                    list.mSlots[i] = c;
                    break;
                }
            }
        }
    }
    if (order) {
        lbl_2_bss_57D74 = order;
        u16 n = 0;
        for (int i = 0; i < ZONE_SLOTS; i++) {
            if (list.mSlots[i]) {
                n++;
            }
        }
        qsort(&list, n, 4, CompareCreatures);
    }
    return list;
}
static int CompareCreatures(const void* a, const void* b) {
    return lbl_2_bss_57D74->Compare(*(SCreature**)a, *(SCreature**)b);
}
void SZone::Update() {
#ifdef MODULE_SERVER
    SCreature* c;
    u16 id;
    u8 stop;
#else
    u16 id;
    SCreature* c;
    u8 stop;
#endif
    u32 now = GetModeFrameCount();
    mFrames = UnkModeFrameFunc(mFrameStart);
    mFrameStart = now;
    if (m534 != 0xFFFF) {
        m536 -= mFrames;
        if (m536 <= 0) {
            OnTimer(m534);
            m534 = 0xFFFF;
        }
    }
    stop = 0;
    switch (mState) {
    case kStateLoaded:
        return;
    case kStateRunning:
        Host106F04(&mTask);
        for (ObjectRange it = ObjectRange((Camera*)this); it.mCur < it.mEnd; it.Next()) {
            c = *it.mCur;
            if (!(c->mFlags48 & 8) && !c->mFlags48) {
                c->V94();
            }
            if (c->mFlags48 & 8) {
                Touch();
#ifdef MODULE_SERVER
                id = c->mId;
#else
                // A volatile read gives the id a late vreg, so it is allocated
                // before `now` (alone only; register order).
                id = *(volatile u16*)&c->mId;
#endif
                if (BeginHostMsg(0x187)) {
                    HostWriteU16(id);
                    EndHostMsg();
                }
                delete c;
            }
            if (mState != kStateRunning) {
                stop = 1;
                break;
            }
        }
        if (!stop) {
            mThreads.RunAll();
            if (*(int*)((u8*)&mTask + 4) == 0) {
                for (int i = 0; i < 0x10; i++) {
                    EventTick(&mEvents[i]);
                }
            }
            CheckEnding();
        }
        break;
    }
}
void SZone::Update1017BC() {
    ZoneUpdate1017BC(this);
}
void SZone::ReleaseScript() {
    ScriptRelease(ScriptSelf());
}
ScriptValue SZone::CallMethod(const char* name, int argc, ScriptValue* args) {
    return ((AmeThreadArray*)Threads())->CallMember((ScriptInstance*)ScriptSelf(), name, argc, args);
}
ScriptValue SZone::CallClassMethod(const char* cls, const char* name, int argc, ScriptValue* args) {
    return mThreads.CallMethod(FindScriptClass(&mImage, cls), name, argc, args);
}
void* SZone::StartScript(const char* name, int argc, ScriptValue* args) {
    return ScriptCreate(Threads(), (const char*)ScriptSelf(), (char*)name, argc, args);
}
ScriptObj* SZone::CallScript(const char* name, int count, ScriptValue* args, int mode) {
    void* obj = StartScript(name, count, args);
    StartTask(mode, obj);
    return (ScriptObj*)obj;
}
void SZone::AddCreature(SCreature* c, const Vec2* pos) {
    if (HasSlot(this, c)) {
        HANG();
    }
    if (mState == kStateSleeping) {
        HANG();
    }
    int slot;
    if (c->mType & 0x10) {
        slot = TakeZoneSlot(this, c, 0, ZONE_PLAYER_MAX);
    } else {
        slot = TakeZoneSlot(this, c, ZONE_PLAYER_MAX, ZONE_SLOTS);
    }
    if (slot < 0) {
        HANG();
    }
    c->mPos = *pos;
    c->EnterZone(this, *pos);
}
void SZone::RemoveCreature(SCreature* c) {
    if (ClearSlot(this, c) < 0) {
        HANG();
    }
    c->ClearZone();
}
u8 SZone::PickPos(int id, u16 entry, int flag, Vec2* out) {
    f32 size = GetModelSize(id);
    int n = 5;
    while (n-- > 0) {
        if (!fn_2_18240(&mLoader, entry, out)) {
            HANG();
        }
        if (IsFreeSpot(out, flag, size)) {
            return 1;
        }
    }
    return 0;
}
u8 SZone::GetWarpPos(int model, Vec2* out) {
    f32 size = GetModelSize(model);
    int n = 5;
    while (n-- > 0) {
        fn_2_18370(&mLoader, out);
        if (IsFreeSpot(out, 0, size)) {
            return 1;
        }
    }
    return 0;
}
Vec2 SZone::PlaceAt(struct PlaceObject* obj, int point) {
    Vec2 pos;
    if (!fn_2_16D20(((Camera*)this)->GetField(), point, &pos)) {
        HANG();
    }
    return FindPlace__FP4Vec2P6CameraPC4Vec2P11PlaceObjectUc((struct Camera*)this, &pos, obj, 0);
}
Vec2 SZone::Place(struct PlaceObject* obj, const Vec2* pos) {
    return FindPlace__FP4Vec2P6CameraPC4Vec2P11PlaceObjectUc((struct Camera*)this, pos, obj, 0);
}
SCreature* SZone::Spawn(struct ScriptClass* cls, int id, int a, int b, f32 x, f32 y) {
    SCreature* c = FindLinked(0, cls, id, a, b, x, y);
    if (c) {
        c->m16A = 1;
    }
    return c;
}
void* SZone::CreateScript0(void* cls, int id, int a, int b, f32 x, f32 y) {
    return FindScriptOf(0, cls, id, a, b, x, y);
}
void* SZone::CreateScriptAt0(void* cls, int id, int a, u16 entry, int b) {
    return CreateScriptAt(0, cls, id, a, entry, b);
}
void* SZone::CreateScript1(void* cls, int id, int a, int b, f32 x, f32 y) {
    return FindScriptOf(1, cls, id, a, b, x, y);
}
void* SZone::CreateScriptAt1(void* cls, int id, int a, u16 entry, int b) {
    return CreateScriptAt(1, cls, id, a, entry, b);
}
void* SZone::CreateScript2(void* cls, int id, int a, int b, f32 x, f32 y) {
    return FindScriptOf(2, cls, id, a, b, x, y);
}
void* SZone::CreateScriptAt2(void* cls, int id, int a, u16 entry, int b) {
    return CreateScriptAt(2, cls, id, a, entry, b);
}
void* SZone::CreateScript3(void* cls, int id, int a, int b, f32 x, f32 y) {
    return FindScriptOf(3, cls, id, a, b, x, y);
}
void* SZone::CreateScriptAt3(void* cls, int id, int a, u16 entry, int b) {
    return CreateScriptAt(3, cls, id, a, entry, b);
}
SCreature* SZone::CreateBox(int dir, Vec2* pos, int arg) {
    if (IsFull()) {
        return 0;
    }
    void* cls = FindScriptClass(&gScriptClasses, "BoxUnstable");
    SCreature* c = fn_2_C945C(0x256, arg);
    if (!c) {
        HANG();
    }
    SetUpCreature(c, cls, dir, 10, pos->x, pos->y);
    return c;
}
void* SZone::CreateAtEntry(void* cls, int id, int dir, u16 entry, int a, int b, int c) {
    SCreature* cr = fn_2_C94B4(id, a, b, c);
    if (cr) {
        Vec2 pos;
        if (!fn_2_18240(&mLoader, entry, &pos)) {
            HANG();
        }
        SetUpCreature(cr, cls, dir, 0, pos.x, pos.y);
        return cr->ScriptSelf();
    }
    return 0;
}
SCreature* SZone::FindLinked(int table, void* cls, int id, int a, int b, f32 x, f32 y) {
    if (IsFull()) {
        return 0;
    }
    SCreature* c;
    switch (table) {
    case 0:
        if (!(c = MakeCreature0(id))) {
            HANG();
        }
        break;
    case 1:
        if (!(c = MakeCreature1(id))) {
            HANG();
        }
        break;
    case 2:
        if (!(c = MakeCreature2(id))) {
            HANG();
        }
        break;
    case 3:
        if (!(c = MakeCreature3(id))) {
            HANG();
        }
        break;
    default:
        HANG();
    }
    return SetUpCreature(c, cls, a, b, x, y);
}
SCreature* SZone::SetUpCreature(SCreature* c, void* cls, int dir, int noWarp, f32 x, f32 y) {
    if (!c) {
        return 0;
    }
    ScriptInit(c->ScriptSelf(), cls, c);
    if (!(c->mFlags23 & 0x10)) {
        c->mFacing = GetDirAngle(dir);
    }
    Vec2 pos(x, y);
    AddCreature(c, &pos);
    c->BlockWarp(noWarp);
    Touch();
    c->V90(noWarp);
    c->Escape();
    c->CallMethod("_onInitialize", 0, 0);
    c->CallMethod("onInitialize", 0, 0);
    if (*(int*)((u8*)this + ZONE_TASK_THREAD)) {
        c->V144(*(void**)((u8*)this + ZONE_TASK_THREAD + 8), 100000);
    }
    return c;
}
void* SZone::FindScriptOf(int table, void* cls, int id, int a, int b, f32 x, f32 y) {
    SCreature* c = FindLinked(table, cls, id, a, b, x, y);
    if (c) {
        return c->ScriptSelf();
    }
    return 0;
}
void* SZone::CreateScriptAt(int table, void* cls, int id, int a, u16 entry, int b) {
    Vec2 pos;
    PickPos(id, entry, 1, &pos);
    return FindScriptOf(table, cls, id, a, b, pos.x, pos.y);
}
u8 SZone::SetEvent(s16 id, u16 a, s16 b) {
    int i;
    for (i = 0; i < 0x10; i++) {
        if ((u16)id == mEvents[i].mId) {
            Host10DD30(&mEvents[i], id, a, b);
            return 1;
        }
    }
    for (i = 0; i < 0x10; i++) {
        if (mEvents[i].mId == 0xFFFF) {
            Host10DD30(&mEvents[i], id, a, b);
            return 1;
        }
    }
    HANG();
}
u8 SZone::AddEventEntry(int id, ScriptClass* cls, int kind, u16 weight) {
    if ((u16)id == 0xFFFF) {
        HANG();
    }
    for (int i = 0; i < 0x10; i++) {
        if ((u16)id == mEvents[i].mId) {
            EventAddEntry(&mEvents[i], cls, kind, weight);
            return 1;
        }
    }
    HANG();
}
void SZone::AdvanceEvent(int id, int n) {
    if ((u16)id == 0xFFFF) {
        HANG();
    }
    for (int i = 0; i < 0x10; i++) {
        if ((u16)id == mEvents[i].mId) {
            RepeatHost10DD80(&mEvents[i], n);
            return;
        }
    }
}
SCreature* SZone::SpawnRandom(const Vec2* pos, int b) {
    u8 ready[0x10];
    ZoneEvent* ev;
    u32 count = 0;
    u32 i;
    for (i = 0; i < 0x10; i++) {
        ev = &mEvents[i];
        if (EventHasEntries(ev) && EventCheckSpawn(ev)) {
            ready[i] = 1;
            count++;
        } else {
            ready[i] = 0;
        }
    }
    if (count == 0) {
        return 0;
    }
    u32 r = RandomRangeU32(&lbl_801ACAA4, 1, count);
    for (int j = 0; j < 0x10; j++) {
        if (ready[j] && --r == 0) {
            return EventSpawnAt(&mEvents[j], pos, b);
        }
    }
    return 0;
}
void SZone::StepEvent(int id, int n) {
    if ((u16)id == 0xFFFF) {
        HANG();
    }
    for (int i = 0; i < 0x10; i++) {
        if ((u16)id == mEvents[i].mId) {
            RepeatEventTrySpawn(&mEvents[i], n);
            return;
        }
    }
}

#ifdef MODULE_SERVER
int EventAverageLevel(ZoneEvent* ev); // Host10DBD4.cpp

int SZone::EventAverage() {
    ZoneEvent* ev;
    int sum = 0;
    int n = 0;
    int i;
    for (i = 0; i < 0x10; i++) {
        ev = &mEvents[i];
        if (EventHasEntries(ev)) {
            sum += EventAverageLevel(ev);
            n++;
        }
    }
    return sum / n;
}
#endif
void SZone::RewindEvent(int id) {
    if ((u16)id != 0xFFFF) {
        for (int i = 0; i < 0x10; i++) {
            if ((u16)id == mEvents[i].mId) {
                Host10E0B0(&mEvents[i]);
                return;
            }
        }
    }
}
u8 SZone::HasEvent() {
    for (int i = 0; i < 0x10; i++) {
        if (EventId(i) != 0xFFFF) {
            return 1;
        }
    }
    return 0;
}
// A creature of this zone by net ID (not one being removed).
SCreature* SZone::Find(u16 id) {
    SCreature* c = (SCreature*)fn_8001983C(&gNetObjects, id);
    if (c && c->mZone == this && !c->mFlags48) {
        return c;
    }
    return 0;
}
// The same, also one being removed.
SCreature* SZone::FindCreature(u16 id) {
    SCreature* c = (SCreature*)fn_8001983C(&gNetObjects, id);
    if (c && c->mZone == this) {
        return c;
    }
    return 0;
}
// A living creature of this zone by net ID.
void* SZone::FindObject(u16 id) {
    SCreature* c = (SCreature*)fn_8001983C(&gNetObjects, id);
    if (c && c->mHp > 0 && c->mZone == this && !c->mFlags48) {
        return c;
    }
    return 0;
}
SAccountPlayer* SZone::FindPlayerIdle(u16 id) {
    SAccountPlayer* p = FindPlayer(id);
    if (p && p->mZone == this && p->mFlags48 == 0) {
        return p;
    }
    return 0;
}
SAccountPlayer* SZone::FindPlayerHere(u16 id) {
    SAccountPlayer* p = FindPlayer(id);
    if (p && p->mZone == this) {
        return p;
    }
    return 0;
}

#ifdef MODULE_SERVER
// The net object pool walked by kind (CellIters00C77C.cpp).
struct PoolIter {
    PoolIter(void* array, int start, int count, int kind);
    void Next();

    void* mArray;
    int mKind;
    int mStart;
    int mEnd;
    int mIndex;
};

int SZone::CountPlayers() {
    int n = 0;
    for (PoolIter it = PoolIter(&gNetObjects, 0, ZONE_PLAYER_MAX, 0x8011); it.mIndex < it.mEnd; it.Next()) {
        n++;
    }
    return n;
}
#endif
void SZone::Start() {
    if (gZonesActive && mState != kStateRunning) {
        if (mState != kStateLoaded) {
            HANG();
        }
        mState = kStateRunning;
        Activate();
    }
}
void SZone::Activate() {
    if (mState != kStateRunning) {
        HANG();
    }
#ifdef MODULE_SERVER
    gActingList.mHandler.AddZone(this);
#endif
}
void SZone::Deactivate() {
    if (mState == kStateRunning) {
        HANG();
    }
#ifdef MODULE_SERVER
    gActingList.mHandler.RemoveZone(this);
#endif
}
bool SZone::CanSleep() {
#ifndef MODULE_SERVER
    if (lbl_804D6DA4 == 0 && MapId() == 0x12B) {
        return 0;
    }
#endif
    if (mState != kStateRunning && mState != kStateSleeping) {
        return 0;
    }
#ifdef MODULE_SERVER
    KindRange it = ZonePlayers(this);
    bool found = false;
    for (; it.mCur < it.mEnd; it.Next()) {
        found = true;
        break;
    }
    if (found) {
        return 0;
    }
#else
    if (FirstAccountPlayer()->mZone == this) {
        return 0;
    }
#endif
    return mLocks <= 0;
}
void SZone::Sleep() {
    if (mState != kStateSleeping) {
        if (!CanSleep()) {
            HANG();
        }
        int old = mState;
        mState = kStateSleeping;
        if (old == kStateRunning) {
            Deactivate();
        }
    }
}
void SZone::Lock() {
    s16 n = mLocks;
    if (n < 0 || n >= 0x7FFF) {
        HANG();
    }
    mLocks = n + 1;
}
void SZone::Unlock() {
    mLocks--;
    if (mLocks < 0) {
        HANG();
    }
}
void SZone::SetFlag538() {
    m538 = 1;
}
void SZone::PlacePlayers(SCreature** creatures, int count) {
    if (creatures[0]->mType == 0x8011) {
        ScriptObject* arr = (ScriptObject*)ScriptObjArrayAlloc((u8*)this + ZONE_OBJ_ARRAY);
        FillCreatureArray(arr, (u8**)creatures, count);
        ScriptValue v = ScriptValue::Make(ScriptRawOf(arr));
        CallMethod("onPlacePlayers", 1, &v);
        ScriptCall11E770(arr);
    }
}
void SZone::EnterPlayers(SCreature** creatures, int count, int arg, u8 script, const char* name) {
    if (creatures[0]->mType == 0x8011) {
        fn_2_101C24(this);
    }
    if (creatures[0]->mType == 0x8011) {
        if (script) {
            ScriptObject* arr = (ScriptObject*)ScriptObjArrayAlloc((u8*)this + ZONE_OBJ_ARRAY);
            FillCreatureArray(arr, (u8**)creatures, count);
            ScriptValue args[2];
            args[0].mRaw = -1;
            args[1].mRaw = -1;
            args[0] = ScriptValue::Make(ScriptRawOf(arr));
            args[1] = ScriptValue::Make(arg << 2 | 1);
            ScriptManager* mgr = (ScriptManager*)CallScript(name, 2, args, 1);
            ScriptCall11E7A0(arr, mgr);
        } else if (IsCaptureZone(MapId()) && gCaptureWaiting &&
                   *(int*)((u8*)this + ZONE_CAPTURE_BUSY) == 0) {
            CallCaptureSub(this);
        }
    }
}
void SZone::LeaveHero(SCreature* hero) {
    if (lbl_804D6DA4 == 0 && hero->mType == 0x8011) {
        ScriptValue v = ScriptValue::Make(ScriptRawOf(hero->ScriptSelf()));
        CallMethod("onLeaveHero", 1, &v);
    }
}
void SZone::Send282(u16 a, int b, int c) {
    fn_2_B2D0(this, a, b, c);
    Touch();
    if (BeginHostMsg(0x282)) {
        HostWriteU16(a);
        HostWriteU8(b);
        HostWriteU8(c);
        EndHostMsg();
    }
}
void SZone::Send283() {
    ClearUnlinkedRouteNodes(this);
    Touch();
    if (BeginHostMsg(0x283)) {
        EndHostMsg();
    }
}
void SZone::GenEvent(SCreature* by, u16 kind, u8 own) {
    ScriptValue args[2];
    args[0].mRaw = -1;
    args[1].mRaw = -1;
    args[0] = ScriptValue::Make(ScriptRawOf(by->ScriptSelf()));
    args[1] = ScriptValue::Make(kind << 2 | 1);
    if (own) {
        by->StartScript(ScriptSelf(), "onGenEvent", 2, args);
    } else {
        StartScript("onGenEvent", 2, args);
    }
}
void SZone::Search(SCreature* c, int point) {
    Vec2 pos;
    if (fn_2_16D20(&mLoader, point, &pos)) {
        f32 facing;
        f32 a;
        fn_800087E0(&a, &c->mPos, &pos);
        *(u32*)&facing = *(u32*)&a;
        c->SendPlace(&facing);
    }
    ScriptValue args[2];
    args[0].mRaw = -1;
    args[1].mRaw = -1;
    args[0] = ScriptValue::Make(ScriptRawOf(c->ScriptSelf()));
    args[1] = ScriptValue::Make((u16)point << 2 | 1);
    void* obj = StartScript("onSearch", 2, args);
    if (obj) {
        c->V144(obj, 10);
    }
}
void SZone::StartTask(int mode, void* obj) {
    Host106B04(&mTask, mode, (u8*)obj);
}
// Tells the clients each player here is released (message 0x1D2), then
// passes a and b on to the object at +0x4E0 (placeholder).
void SZone::ReleasePlayers(int a, int b) {
    for (ObjectRange it = ObjectRange(this, 0, ZONE_PLAYER_MAX); it.mCur < it.mEnd; it.Next()) {
        SCreature* c = *it.mCur;
        if (c->mType == 0x8011) {
            Touch();
            u16 id = c->mId;
            if (BeginHostMsg(0x1D2)) {
                HostWriteU16(id);
                HostWriteS8(0);
                EndHostMsg();
            }
        }
    }
    Host106C88((ZoneTask*)((u8*)this + ZONE_OBJ_4E0), a, b);
}
void SZone::PlacePlayersAt(u16 entry) {
    if (*(int*)((u8*)this + ZONE_OBJ_4E0 + 4) == 0) {
        HANG();
    }
    ((Camera*)this)->GetField();
    for (CreatureIter it = CreatureIter((Camera*)this); it.mCur < it.mEnd; it.Next()) {
        SCreature* c = *it.mCur;
        if (c->mType & 0x10) {
            Vec2 pos;
            PickPos(c->unk2, entry, 1, &pos);
            c->SetHeading(&pos, (int)((u8*)c + 0x50));
        }
    }
}
// Sets or clears flag 0x20 at +0x21 of every creature here (placeholder).
void SZone::Send286(int on) {
    ZONE_NEED_CAMERA();
    ((Camera*)this)->GetField();
    for (CreatureIter it = CreatureIter(this, 0, ZONE_PLAYER_MAX); it.mCur < it.mEnd; it.Next()) {
        SCreature* c = *it.mCur;
        if ((u8)on) {
            c->unk21 |= 0x20;
        } else {
            c->unk21 &= ~0x20;
        }
    }
    Touch();
    if (BeginHostMsg(0x286)) {
        HostWriteU8(on);
        EndHostMsg();
    }
}
static inline u16 IdOf(const SCreature* c) {
    return c->mId;
}

// The same for every creature but one (placeholder).
void SZone::Send287(int on, SCreature* except) {
    ZONE_NEED_CAMERA();
    ((Camera*)this)->GetField();
    for (CreatureIter it = CreatureIter(this, 0, ZONE_PLAYER_MAX); it.mCur < it.mEnd; it.Next()) {
        SCreature* c = *it.mCur;
        if (c != except) {
            if ((u8)on) {
                c->unk21 |= 0x20;
            } else {
                c->unk21 &= ~0x20;
            }
        }
    }
    Touch();
    u16 id = IdOf(except);
    if (BeginHostMsg(0x287)) {
        HostWriteU8(on);
        HostWriteU16(id);
        EndHostMsg();
    }
}
void SZone::Send288(Vec3* a, Vec3* b, f32 f) {
    SetFixedView((u8*)&mLoader + 8, a, b, f);
    Touch();
    f32 bx = b->x;
    f32 by = b->y;
    f32 bz = b->z;
    f32 ax = a->x;
    f32 ay = a->y;
    f32 az = a->z;
    if (BeginHostMsg(0x288)) {
        HostWriteFloat(f);
        HostWriteFloat(ax);
        HostWriteFloat(ay);
        HostWriteFloat(az);
        HostWriteFloat(bx);
        HostWriteFloat(by);
        HostWriteFloat(bz);
        EndHostMsg();
    }
}
void SZone::Send289(Vec3* pos, u32 a, u32 b) {
    ZONE_NEED_CAMERA();
    Touch();
    f32 x = pos->x;
    f32 y = pos->y;
    f32 z = pos->z;
    if (BeginHostMsg(0x289)) {
        HostWriteFloat(x);
        HostWriteFloat(y);
        HostWriteFloat(z);
        HostWriteSize(a);
        HostWriteSize(b);
        EndHostMsg();
    }
}
void SZone::Send28A(Vec3* pos, u32 a, u32 b) {
    ZONE_NEED_CAMERA();
    Touch();
    f32 x = pos->x;
    f32 y = pos->y;
    f32 z = pos->z;
    if (BeginHostMsg(0x28A)) {
        HostWriteFloat(x);
        HostWriteFloat(y);
        HostWriteFloat(z);
        HostWriteSize(a);
        HostWriteSize(b);
        EndHostMsg();
    }
}
void SZone::Send28B(SCreature* c, u32 a, u32 b) {
    ZONE_NEED_CAMERA();
    Touch();
    u16 id = c->mId;
    if (BeginHostMsg(0x28B)) {
        HostWriteU16(id);
        HostWriteSize(a);
        HostWriteSize(b);
        EndHostMsg();
    }
}
void SZone::Send28C(u32 a, u32 b) {
    ZONE_NEED_CAMERA();
    Touch();
    if (BeginHostMsg(0x28C)) {
        HostWriteSize(a);
        HostWriteSize(b);
        EndHostMsg();
    }
}
void SZone::Send28D(f32 f, u32 a, u32 b) {
    ZONE_NEED_CAMERA();
    Touch();
    if (BeginHostMsg(0x28D)) {
        HostWriteFloat(f);
        HostWriteSize(a);
        HostWriteSize(b);
        EndHostMsg();
    }
}
void SZone::Send28E(u32 a, u32 b) {
    ZONE_NEED_CAMERA();
    Touch();
    if (BeginHostMsg(0x28E)) {
        HostWriteSize(a);
        HostWriteSize(b);
        EndHostMsg();
    }
}
void SZone::Send28F(f32 f, u32 a, u32 b) {
    ZONE_NEED_CAMERA();
    Touch();
    if (BeginHostMsg(0x28F)) {
        HostWriteFloat(f);
        HostWriteSize(a);
        HostWriteSize(b);
        EndHostMsg();
    }
}
void SZone::Send290(u32 a, u32 b) {
    ZONE_NEED_CAMERA();
    Touch();
    if (BeginHostMsg(0x290)) {
        HostWriteSize(a);
        HostWriteSize(b);
        EndHostMsg();
    }
}
void SZone::Send292(f32 f) {
    ZONE_NEED_CAMERA();
    Touch();
    if (BeginHostMsg(0x292)) {
        HostWriteFloat(f);
        EndHostMsg();
    }
}
void SZone::Send293(Vec3* pos, f32 f1, f32 f2, f32 f3, u32 a, u32 b) {
    Touch();
    f32 x = pos->x;
    f32 y = pos->y;
    f32 z = pos->z;
    if (BeginHostMsg(0x293)) {
        HostWriteFloat(x);
        HostWriteFloat(y);
        HostWriteFloat(z);
        HostWriteFloat(f1);
        HostWriteFloat(f2);
        HostWriteFloat(f3);
        HostWriteSize(a);
        HostWriteSize(b);
        EndHostMsg();
    }
}
void SZone::Send294(u32 a, u32 b) {
    Touch();
    if (BeginHostMsg(0x294)) {
        HostWriteSize(a);
        HostWriteSize(b);
        EndHostMsg();
    }
}
void SZone::Send291(f32 f, u32 a, u32 b) {
    ZONE_NEED_CAMERA();
    Touch();
    if (BeginHostMsg(0x291)) {
        HostWriteFloat(f);
        HostWriteSize(a);
        HostWriteSize(b);
        EndHostMsg();
    }
}
void SZone::Send295(Vec3* pos) {
    ZONE_NEED_CAMERA();
    Touch();
    f32 x = pos->x;
    f32 y = pos->y;
    f32 z = pos->z;
    if (BeginHostMsg(0x295)) {
        HostWriteFloat(x);
        HostWriteFloat(y);
        HostWriteFloat(z);
        EndHostMsg();
    }
}
void SZone::Send296(f32 f) {
    if (*(int*)((u8*)this + ZONE_CAMERA_ACTIVE) == 0 && lbl_804D6DA4 != 0) {
        HANG();
    }
    Touch();
    if (BeginHostMsg(0x296)) {
        HostWriteFloat(f);
        EndHostMsg();
    }
}
void SZone::Send297(u32 a, u32 b) {
    Touch();
    if (BeginHostMsg(0x297)) {
        HostWriteSize(a);
        HostWriteSize(b);
        EndHostMsg();
    }
}
void SZone::Send298(f32 f) {
    ZONE_NEED_CAMERA();
    Touch();
    if (BeginHostMsg(0x298)) {
        HostWriteFloat(f);
        EndHostMsg();
    }
}
void SZone::Send299(int on) {
    ZONE_NEED_CAMERA();
    s8 v = on != 0;
    Touch();
    if (BeginHostMsg(0x299)) {
        HostWriteS8(v);
        EndHostMsg();
    }
}
u32 SZone::PlayerAverage() {
    u32 sum = 0;
    u32 n = 0;
    for (KindRange it = KindRange(this, 0, ZONE_PLAYER_MAX, 0x8011); it.mCur < it.mEnd; it.Next()) {
        void* account = ((SAccountPlayer*)*it.mCur)->m4EC;
        if (account) {
            sum += fn_2_A3E6C(account);
            n++;
        }
    }
    if (n) {
        return sum / n;
    }
    return lbl_804D9534;
}
// Runs the zone script's debugScript<n> for a player, if it has one.
void SZone::PsDebugScript(const CreatureMsg* msg) {
    char name[0x28];
    sprintf(name, "debugScript%d", msg->mIndex);
    SAccountPlayer* player = FindPlayerIdle(msg->mPlayer);
    if (!player) {
        HANG();
    }
    ScriptValue v = ScriptValue::Make(ScriptRawOf(player->ScriptSelf()));
    ScriptMemberRef ref;
    if ((*(ScriptClass**)((u8*)ScriptSelf() + 8))->FindVariableByName(name, &ref)) {
        StartScript(name, 1, &v);
    }
}
void SZone::PsOpenDebugMenu(const CreatureMsg* msg) {
    SAccountPlayer* player = FindPlayerIdle(msg->mPlayer);
    if (player) {
        ScriptValue v = ScriptValue::Make(ScriptRawOf(player->ScriptSelf()));
        StartScript("onOpenDebugMenu", 1, &v);
    }
}
// Where a jump out of the zone leads: the zone script's answer (map << 16 |
// entry).
void SZone::GetJumpOutPoint(ZonePoint* out) {
    ScriptValue v = CallMethod("getGetOutZoneGen", 0, 0);
    int point = v.ToInt();
    out->mMap = point >> 16;
    out->mEntry = point;
}
u8 SZone::CanJumpOut() {
    ScriptValue v = CallMethod("isCanJumpOut", 0, 0);
    return ScriptValueIsTrue(&v);
}
void SZone::SetFlag2D190(int on) {
    s8 v = on;
    if (m2D190 != v) {
        m2D190 = v;
        Touch();
        s8 x = m2D190;
        if (BeginHostMsg(0x2B6)) {
            HostWriteS8(x);
            EndHostMsg();
        }
    }
}
void SZone::SetFlag2D191(int on) {
    s8 v = on;
    if (m2D191 != v) {
        m2D191 = v;
        Touch();
        s8 x = m2D191;
        if (BeginHostMsg(0x2B7)) {
            HostWriteS8(x);
            EndHostMsg();
        }
    }
}
void SZone::SetColors01(const ZoneColor* a, const ZoneColor* b, int time) {
    mColor0 = *a;
    mColor1 = *b;
    Touch();
    SendColors(0x2B8, mColor0.r, mColor0.g, mColor0.b, mColor1.r, mColor1.g, mColor1.b, time);
}
void SZone::SetColors23(const ZoneColor* a, const ZoneColor* b, int time) {
    mColor2 = *a;
    mColor3 = *b;
    Touch();
    SendColors(0x2B9, mColor2.r, mColor2.g, mColor2.b, mColor3.r, mColor3.g, mColor3.b, time);
}
void SZone::RestoreColors01(int time) {
    SetColors01(&mColor4, &mColor5, time);
}
void SZone::RestoreColors23(int time) {
    SetColors23(&mColor6, &mColor7, time);
}
void SZone::SetFog(s16 time, const ZoneColor* color, u8 x) {
    mColor8 = *color;
    m53C = x;
    Touch();
    SendFog(time, color->r, color->g, color->b, color->a, x);
}
void SZone::ResetSlots() {
    for (int i = 0; i < 0x80; i++) {
        mSlots[i].mId = 0xFFFF;
    }
}
ZoneSlot* SZone::FindSlot(u16 id) {
    for (int i = 0; i < 0x80; i++) {
        ZoneSlot* slot = &mSlots[i];
        if (slot->mId == id) {
            return slot;
        }
        if (slot->mId == 0xFFFF) {
            return slot;
        }
    }
    return 0;
}
void SZone::SlotOn(u16 id, int turn, int b, u32 time) {
    ZoneSlot* slot = FindSlot(id);
    if (slot) {
        slot->mId = id;
        slot->mOn = 1;
        slot->mTime = FLT_MAX;
        fn_2_1641C(&mLoader, id, 0, 0);
        Touch();
        if (BeginHostMsg(0x27A)) {
            HostWriteU16(id);
            HostWriteS8(turn);
            HostWriteS8(b);
            HostWriteSize(time);
            EndHostMsg();
        }
        if ((u8)turn) {
            for (ObjectRange it = ObjectRange((Camera*)this); it.mCur < it.mEnd; it.Next()) {
                (*it.mCur)->TurnToRegion(id);
            }
        }
    }
}
void SZone::SlotsOn(u16 a, u16 b, u16 c, u16 d, u16 e) {
    u16 ids[5];
    ids[0] = a;
    ids[1] = b;
    ids[2] = c;
    ids[3] = d;
    ids[4] = e;
    for (int i = 0; i < 5; i++) {
        u16 id = ids[i];
        if (id != 0xFFFF) {
            ZoneSlot* slot = FindSlot(id);
            if (!slot) {
                return;
            }
            slot->mId = id;
            slot->mOn = 1;
            slot->mTime = FLT_MAX;
            fn_2_1641C(&mLoader, id, 0, 0);
        }
    }
    Touch();
    if (BeginHostMsg(0x27B)) {
        HostWriteU16(a);
        HostWriteU16(b);
        HostWriteU16(c);
        HostWriteU16(d);
        HostWriteU16(e);
        EndHostMsg();
    }
}
u8 SZone::SetTimer(u16 id, s16 frames) {
    if (frames < 0) {
        HANG();
    }
    ZoneSlot* slot = FindSlot(id);
    if (!slot || slot->mId == 0xFFFF) {
        HANG();
    }
    if (frames == 0) {
        OnTimer(id);
        return 1;
    }
    if (m534 != 0xFFFF) {
        return 0;
    }
    m534 = id;
    m536 = frames;
    return 1;
}
void SZone::OnTimer(u16 id) {
    ZoneSlot* slot = FindSlot(id);
    if (slot) {
        slot->mId = id;
        slot->mOn = 0;
        slot->mTime = FLT_MAX;
        fn_2_162B8(&mLoader, id);
        Touch();
        if (BeginHostMsg(0x27C)) {
            HostWriteU16(id);
            EndHostMsg();
        }
    }
}
void SZone::ToggleSlot(u16 id) {
    ZoneSlot* slot = FindSlot(id);
    if (slot) {
        if (slot->mOn) {
            OnTimer(id);
        } else {
            SlotOn(id, 0, 0, 0);
        }
    }
}
void SZone::SwapSlots(u16 on, u16 off) {
    ZoneSlot* a = FindSlot(on);
    ZoneSlot* b = FindSlot(off);
    if (a && b) {
        a->mId = on;
        a->mOn = 1;
        a->mTime = FLT_MAX;
        fn_2_1641C(&mLoader, on, 0, 0);
        b->mId = off;
        b->mOn = 0;
        b->mTime = FLT_MAX;
        fn_2_162B8(&mLoader, off);
        Touch();
        if (BeginHostMsg(0x27D)) {
            HostWriteU16(on);
            HostWriteU16(off);
            EndHostMsg();
        }
        for (CreatureIter it = CreatureIter(this, 0, ZONE_PLAYER_MAX); it.mCur < it.mEnd; it.Next()) {
            (*it.mCur)->TurnToRegion(on);
        }
    }
}
void SZone::SetSlotTime(u16 id, f32 time) {
    ZoneSlot* slot = FindSlot(id);
    if (!slot) {
        HANG();
    }
    if (slot->mId == 0xFFFF) {
        HANG();
    }
    slot->mTime = time;
    Touch();
    if (BeginHostMsg(0x27E)) {
        HostWriteU16(id);
        HostWriteFloat(time);
        EndHostMsg();
    }
}

#ifndef MODULE_SERVER
void SZone::Send27F(f32 f) {
    Touch();
    if (BeginHostMsg(0x27F)) {
        HostWriteFloat(f);
        EndHostMsg();
    }
}
#endif
// Sends the slots' state again (a player joined; placeholder).
void SZone::SendSlots() {
    for (int i = 0; i < 0x80; i++) {
        ZoneSlot* slot = &mSlots[i];
        u16 id = slot->mId;
        if (id != 0xFFFF) {
            if (slot->mOn) {
                if (BeginHostMsg(0x27A)) {
                    HostWriteU16(id);
                    HostWriteS8(0);
                    HostWriteS8(0);
                    HostWriteSize(0);
                    EndHostMsg();
                }
            } else {
                if (BeginHostMsg(0x27C)) {
                    HostWriteU16(id);
                    EndHostMsg();
                }
            }
            if (slot->mTime != FLT_MAX) {
                SendSlotTime(slot->mId, slot->mTime);
            }
        }
    }
}
u8 SZone::CheckEnding() {
    if (gWorldId != -1) {
        return 0;
    }
    if (fn_2_C9E5C()) {
        WorldCall1__Fv(2);
        HostSay(lbl_2_rodata_5EE10, 1, 0);
        ZoneEntry t = GetEnding();
        fn_2_101B6C(t.mMap, 1);
        MoveAll(t.mMap, 0, 0, (u16)t.mPoint);
        return 1;
    }
    return 0;
}
ZoneEntry SZone::GetEnding() {
    AmeThreadArray* threads = &mThreads;
    ScriptClass* cls = FindScriptClass(&gScriptClasses, "ScenarioDevil");
    ScriptValue zone = threads->CallMethod(cls, "getEndingZone", 0);
    ScriptValue gen = threads->CallMethod(cls, "getEndingGen", 0);
    ZoneEntry t;
    t.Set(zone.ToInt(), gen.ToInt(), "");
    return t;
}

#ifndef MODULE_SERVER
extern "C" SCreature* fn_2_C953C(int kind, int a);                  // unk_0C8F48.cpp (placeholder)
extern "C" int PlaceName(int map);                                   // unk_00BBC0.cpp: the place name
extern "C" void SetHome__14SAccountPlayerFiUsPCcUc(SCreature* c, int map, int a, int b, int d); // (placeholder)
void StartList4(SZone* zone, int obj, int kind, int d); // ZoneManager1088DC.cpp
void AddToListAt(SCreature* c, const f32* pos, const f32* dir);
void CommitList();

SCreature* SZone::SpawnObject(void* cls, int kind, int dir, f32 x, f32 y) {
    SCreature* c = fn_2_C953C(kind, 0);
    if (!c) {
        return 0;
    }
    ScriptInit(c->ScriptSelf(), cls, c);
    SetHome__14SAccountPlayerFiUsPCcUc(c, mMap, 0, PlaceName(mMap), 1);
    StartList4(0, mMap, 1, 1);
    f32 facing = GetDirAngle(dir);
    f32 pos[2];
    pos[0] = x;
    pos[1] = y;
    AddToListAt(c, pos, &facing);
    CommitList();
    return c;
}

extern "C" void fn_2_109F28(SAccountPlayer* player); // (placeholder)

void SZone::DropPlayer(SAccountPlayer* player) {
    if (FirstAccountPlayer() == player) {
        HANG();
    }
    fn_2_109F28(player);
}
#endif
