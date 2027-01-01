// Host-side script helpers (alone ScriptApi131E50, server ScriptApi131E50).
// Generated from the assembly: simple call chains only; the callees are
// reached through game/ScriptBuiltinCallees.h by their alone address.
// Function names are placeholders (their alone address).
#include "types.h"
#define SBD_DECLARE
#include "game/ScriptBuiltinCallees.h"
#include "game/AmeInstance.h"

struct ScriptManagerView {
    AmeThreadArray* mThreads;
    u8 unk4[4];
    void* mStrings;
};
struct PlayTime {
    void Reset();
    s64 GetTicks();
    s64 GetSeconds();
    s64 GetMinutes();

    u8 unk0[0x10];
    u8 mRunning;
};

s8* ScriptValueText(ScriptValue* v);
void ScriptValueFormat(ScriptValue* v, char* out, void* strings);
extern "C" {
double log10(double x);
double pow(double x, double y);
extern void* gSystemMessageFrame; // the message window
extern int gNotFirstPlay;
}
#ifdef MODULE_SERVER
extern "C" void HostClearZoneText(int owner);
#endif

static char sText[0x40];

// The running script's owner (gScriptManager->mThreads->+0x9228), read
// through the manager's address as in the original.
static inline u32 ScriptMgr() {
    return SBD_A8FBC;
}
static inline u32 RunningOwner(u32 mgr) {
    return *(u32*)(*(u32*)mgr + 0x9228);
}

static inline int LookupWorldKey(void* name) {
    u32 obj = (u32)SBC_11EA74((int)name);
    if (obj == 0 || (obj & 3)) {
        while (true) {
        }
    }
    return SBC_BD92C((int)obj);
}

static inline PlayTime* Clock() {
    return (PlayTime*)SBC_A01A8();
}

int Script131E50() {
    return SBC_11ACFC(SBD_A8FBC);
}

int Script131E7C(f32 fp0) {
    return SBC_11AD0C(SBD_A8FBC, fp0);
}

void Script131EA8() {
    *(int*)(ScriptMgr() + 0x244) = 2;
}

int Script131EC0(int p0, int p1) {
    return SBC_A07F0(p0, p1 != 0, 0);
}

void Script131EEC(void* name, const char* text) {
    SBC_A0888((void*)LookupWorldKey(name), text, 0, 0);
}

int Script131F40(int p0, int p1) {
    return SBC_A0920(p0, p1 != 0, 0, 1);
}

void Script131F70(const char* text) {
#ifdef MODULE_SERVER
    u32 mgr = ScriptMgr();
    u32 owner;
    if (mgr != 0 && (owner = RunningOwner(mgr)) != 0) {
        SBC_A0924(owner, (int)text, 0);
    } else
#endif
    SBC_8000C728((int)gSystemMessageFrame, (int)text, 1);
}

void Script131FA4(void* name) {
    LookupWorldKey(name);
    SBC_A09BC();
}

void Script131FE0() {
#ifdef MODULE_SERVER
    u32 mgr = ScriptMgr();
    u32 owner;
    if (mgr != 0 && (owner = RunningOwner(mgr)) != 0) {
        HostClearZoneText(owner);
    } else
#endif
    SBC_8000C980((int)gSystemMessageFrame);
}

int Script13200C() {
    return SBC_A09F0();
}

int Script13202C(int p0) {
    return SBC_A0A24(p0, 0);
}

void Script132050(void* name, const char* text) {
    SBC_A0ABC(LookupWorldKey(name), (int)text, 0);
}

int Script1320A0(int p0) {
    return SBC_A0B54(p0, 0);
}

int Script1320C4() {
    return gNotFirstPlay ? 0 : 1;
}

// Calls a member by a formatted name: args[0] the object, args[1] the name.
ScriptValue Script1320D8(int argc, ScriptValue* args) {
    if (argc < 2) {
        while (true) {
        }
    }
    ScriptManagerView* m;
    s8* self = ScriptValueText(args);
    m = (ScriptManagerView*)gScriptManager;
    char name[0x80];
    ScriptValueFormat(args + 1, name, m->mStrings);
    return m->mThreads->CallMember((ScriptInstance*)self, name, argc - 2, args + 2);
}

void Script132160(int a, const char* text) {
}

f32 Script132164(f32 x) {
    f32 r = 0.0f;
    if (x > 0.0f) {
        r = log10(x);
    }
    return r;
}

f32 Script13219C(f32 x, f32 y) {
    return pow(x, y);
}

int Script1321C0(f32 x) {
    if (x >= 0.0f) {
        return x + 0.001f;
    }
    return x - 0.001f;
}

void Script132214(const char* text) {
}

void Script132218(int a) {
    PlayTime* t = Clock();
    if (t) {
        t->Reset();
    }
}

void Script132244(int a) {
    PlayTime* t = Clock();
    if (t) {
        t->GetTicks();
        t->mRunning = 1;
    }
}

void Script132280(int a) {
    PlayTime* t = Clock();
    if (t) {
        t->mRunning = 0;
    }
}

int Script1322B0(int a) {
    PlayTime* t = Clock();
    if (t) {
        return t->GetSeconds();
    }
    return 0;
}

int Script1322E8(int a) {
    PlayTime* t = Clock();
    if (t) {
        return t->GetMinutes();
    }
    return 0;
}

const char* Script132320(void* obj) {
    if (!obj) {
        return 0;
    }
    SBC_8001B72C(sText, *(const char**)(*(u8**)((u8*)obj + 8) + 4), 0x40);
    return sText;
}
