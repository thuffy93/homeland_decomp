// A zone on the host (alone and server): its creatures, script image and
// action queue. Placeholder names.
// NONMATCHING: a draft; most functions are not written yet. The layout is in
// game/SCreature.h (class SZone).
#include "game/SCreature.h"
#include "game/main/CellArray.h"
#include "game/StateS.h"

// A script value (as in RandomScript145948.cpp).
struct ScriptValue {
    ScriptValue() {}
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
    if (mState == 1) {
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
    if (mState == 0) {
        ZoneLoad(this);
        mState = 1;
    }
}

void SZone::OnDiscLoaded() {
    mState = 2;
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
    if (gZonesActive && mState != 3) {
        if (mState != 2) {
            HANG();
        }
        mState = 3;
        Activate();
    }
}

void SZone::Activate() {
    if (mState != 3) {
        HANG();
    }
#ifdef MODULE_SERVER
    gActingList.AddZone(this);
#endif
}

void SZone::Deactivate() {
    if (mState == 3) {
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
