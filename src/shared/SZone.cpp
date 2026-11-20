// A zone on the host (alone and server): its creatures, script image and
// action queue. Placeholder names.
// NONMATCHING: a draft; most functions are not written yet. The layout is in
// game/SCreature.h (class SZone).
#include "game/SCreature.h"
#include "game/main/CellArray.h"
#include "game/StateS.h"
#include "game/HostMsg.h"

// A script value (as in RandomScript145948.cpp).
struct ScriptValue {
    ScriptValue() {}
    static ScriptValue Make(int raw);
    int mRaw;
};
struct ScriptInstance;
class AmeThreadArray {
public:
    ScriptValue CallMember(ScriptInstance* self, const char* name, int argc, ScriptValue* args);
};
void* ScriptCreate(void* table, const char* name, char* text, int argc, ScriptValue* argv);
int GetModeFrameCount();
void ZoneLoad(SZone* zone);            // alone 0x10722C (placeholder)
void ZoneUpdate1017BC(SZone* zone);    // alone 0x1017BC (placeholder)
void ScriptRelease(void* self);        // alone 0x11E870 (placeholder)
void FindPlace(Vec2* out, struct Camera* area, const Vec2* pos, struct PlaceObject* obj, u8 strict);
void ZoneObjB04(void* obj);            // alone 0x106B04 (placeholder)
extern s8 gZonesActive;                // alone .bss 0x49A3A (placeholder)

extern CellArray sZones; // the zones (TObjArray<SZone>)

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

void SZone::ResetFrames() {
    mFrames = 0;
    mFrameStart = GetModeFrameCount();
}

void SZone::Load() {
    if (mState == kStateNew) {
        ZoneLoad(this);
        mState = kStateLoading;
    }
}

void SZone::OnDiscLoaded() {
    mState = kStateLoaded;
    CallMethod("_onDiscLoaded", 0, 0);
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

void* SZone::StartScript(const char* name, int argc, ScriptValue* args) {
    return ScriptCreate(Threads(), (const char*)ScriptSelf(), (char*)name, argc, args);
}

void* SZone::FindScriptOf(int kind, void* cls, int a, int b, int c2) {
    SCreature* c = FindLinked(kind, cls, a, b, c2);
    if (c) {
        return c->ScriptSelf();
    }
    return 0;
}

u8 SZone::HasEvent() {
    for (int i = 0; i < 0x10; i++) {
        if (EventId(i) != 0xFFFF) {
            return 1;
        }
    }
    return 0;
}

Vec2 SZone::Place(struct PlaceObject* obj, const Vec2* pos) {
    Vec2 out;
    FindPlace(&out, (struct Camera*)this, pos, obj, 0);
    return out;
}

void* SZone::CreateScript0(void* cls, int a, int b, int c) {
    return FindScriptOf(0, cls, a, b, c);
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
    gActingList.AddZone(this);
#endif
}

void SZone::Deactivate() {
    if (mState == kStateRunning) {
        HANG();
    }
#ifdef MODULE_SERVER
    gActingList.RemoveZone(this);
#endif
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

void SZone::Obj4E0B04() {
#ifdef MODULE_SERVER
    ZoneObjB04((u8*)this + 0x520);
#else
    ZoneObjB04((u8*)this + 0x4E0);
#endif
}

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
#define fn_2_B318 fn_4_9FCC
#endif
extern "C" void fn_2_101C24(SZone* zone);            // SZoneManager.cpp (placeholder)
extern "C" void fn_2_B2D0(SZone* zone, u16 a, int b, int c); // (placeholder)
extern "C" void fn_2_B318(SZone* zone);              // (placeholder)

// The creature table walked by kind (ObjectIters00B71C.cpp).
struct KindRange {
    KindRange(void* table, int from, int count, int kind);
    void Next();

    SCreature** mBegin;
    SCreature** mEnd;
    SCreature** mCur;
    int mKind;
};

#ifdef MODULE_SERVER
#define ZONE_PLAYER_MAX 0x23
#else
#define ZONE_PLAYER_MAX 0x12
#endif

inline KindRange ZonePlayers(SZone* zone) {
    return KindRange(zone, 0, ZONE_PLAYER_MAX, 0x8011);
}

// Whether the zone may stop running: no player in it and not locked.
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
    for (KindRange it = ZonePlayers(this); it.mCur < it.mEnd;) {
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

#ifdef MODULE_SERVER
#define ZONE_OBJ_ARRAY 0x22748
#else
#define ZONE_OBJ_ARRAY 0x22708
#endif

void SZone::PlacePlayers(SCreature** creatures, int count) {
    if (creatures[0]->mType == 0x8011) {
        ScriptObject* arr = (ScriptObject*)ScriptObjArrayAlloc((u8*)this + ZONE_OBJ_ARRAY);
        FillCreatureArray(arr, (u8**)creatures, count);
        ScriptValue v = ScriptValue::Make(ScriptRawOf(arr));
        CallMethod("onPlacePlayers", 1, &v);
        ScriptCall11E770(arr);
    }
}

#ifdef MODULE_SERVER
#define ZONE_CAPTURE_BUSY 0x524
#else
#define ZONE_CAPTURE_BUSY 0x4E4
#endif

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
    fn_2_B318(this);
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
