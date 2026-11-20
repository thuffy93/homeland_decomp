// A zone on the host (alone and server): its creatures, script image and
// action queue. Placeholder names.
// NONMATCHING: a draft; most functions are not written yet. The layout is in
// game/SCreature.h (class SZone).
#include "game/SCreature.h"
#include "game/main/CellArray.h"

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

void* SZone::FindScriptOf(u16 id) {
    SCreature* c = FindLinked(id);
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
