// Single-player script helpers of the host (alone HostGame1437C8; server
// HostGame1437C8 has the same functions as stubs): the account player's and
// its companions' script instances, calling a method on every creature in
// a script array, the menu/save hooks, whether the player may save here,
// and two flags. Callees without stable names keep their address names.
// Names are placeholders.
#include "types.h"
#include "game/common.h"
#include "game/ScriptBuiltinCallees.h"

#define HANG() while (true) {}

struct Camera;
class SAccountPlayer;
class CCreature;
struct ScriptManager;
struct ScriptObject;

// A script value: an integer tagged as (n << 2) | 1.
struct ScriptValue {
    ScriptValue() {}

    int mRaw;
    int ToInt() const;
};

// An action state (SCreature+0x258); its id is virtual slot 0x14.
class SActionState {
public:
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual int GetId();
};

// The host creature, as far as used here: its vtable sits at +0x54 (after
// the Creature base's fields); slot 0x6C asks whether it is busy.
#define SLOT(n) virtual void S##n();
class SCreature {
public:
    void LeaveZone();
    ScriptValue CallMethod(const char* name, int argc, int args);

    u8 mBase[0x54];
    virtual ~SCreature();
    SLOT(C) SLOT(10) SLOT(14) SLOT(18) SLOT(1C) SLOT(20) SLOT(24) SLOT(28) SLOT(2C) SLOT(30)
    SLOT(34) SLOT(38) SLOT(3C) SLOT(40) SLOT(44) SLOT(48) SLOT(4C) SLOT(50) SLOT(54) SLOT(58)
    SLOT(5C) SLOT(60) SLOT(64) SLOT(68)
    virtual u8 IsBusy(); // slot 0x6C
};
#undef SLOT

static inline u16 TypeOf(SCreature* c) {
    return *(u16*)((u8*)c + 4);
}
static inline Camera* ZoneOf(SCreature* c) {
    return *(Camera**)((u8*)c + 0x110);
}
static inline void* ScriptOf(SCreature* c) {
    return (u8*)c + 0x60;
}

// Walks the creatures in an area (TargetFilter.h has the
// client's).
struct CreatureIter {
    CreatureIter(Camera* area);
    void Next();

    SCreature** mBegin;
    SCreature** mEnd;
    SCreature** mCur;
};

SCreature* FirstAccountPlayer();
SCreature* SummonSubPlayer(int kind, SAccountPlayer* player);
SCreature* FellowOf(SCreature* c);
f32 CreatureDistance(CCreature* a, CCreature* b);
void SetModeUpdateType(u8 type);
void StartSave(void (*done)(int));
void* ScriptCall11A8EC(ScriptManager* mgr);
ScriptObject* ScriptObjArrayAlloc(void* p);
void ScriptCall11E770(ScriptObject* obj);
ScriptValue GetScriptSlot(ScriptObject* obj, int index);
ScriptValue GetScriptElement(ScriptObject* obj, int index);
void* ScriptValueText(ScriptValue* v);
SCreature* WorldLookup(void* id);
const char* ScriptValueString(const ScriptValue* v, void* context);

struct ScriptManagerView {
    u8 unk0[8];
    void* mContext;
};
extern ScriptManager* gScriptManager;

extern "C" {
int IsPadConnected(int a);
#ifndef MODULE_SERVER
SCreature* GetLocalFellow(void);
SCreature* Partner__14SAccountPlayerFv(SCreature* player); // the player's companion
void CurrentGameMode(void);
void GameModeEndToTitle(void);
void Send27F__5SZoneFf(Camera* zone, f32 value); // SZone::Send27F
#define fn_2_10651C Send27F__5SZoneFf
#endif
}

extern s32 gNotFirstPlay; // 0: the first-play adventure, 1: every other scene
extern u16 gSavedPlayerKind;
#ifdef MODULE_SERVER
extern s8 gLastWarpWasLoad;
extern s8 gNoDash;
#define FLAG_A gLastWarpWasLoad
#define FLAG_B gNoDash
#else
extern s8 gLastWarpWasLoad;
extern s8 gNoDash;
#define FLAG_A gLastWarpWasLoad
#define FLAG_B gNoDash
#endif

void* PlayerScript() {
#ifdef MODULE_SERVER
    return 0;
#else
    return ScriptOf(FirstAccountPlayer());
#endif
}

void* PartnerScript() {
#ifdef MODULE_SERVER
    return 0;
#else
    return ScriptOf(GetLocalFellow());
#endif
}

void* SummonScript() {
#ifdef MODULE_SERVER
    return 0;
#else
    SAccountPlayer* p = (SAccountPlayer*)FirstAccountPlayer();
    SCreature* c = SummonSubPlayer(0x26, p);
    if (c != 0) {
        return ScriptOf(c);
    }
    return 0;
#endif
}

void* CompanionScript() {
#ifdef MODULE_SERVER
    return 0;
#else
    SCreature* c = Partner__14SAccountPlayerFv(FirstAccountPlayer());
    if (c != 0) {
        SActionState* state = *(SActionState**)((u8*)c + 0x258);
        int id = state ? state->GetId() : 0;
        if (id != 2) {
            return ScriptOf(c);
        }
    }
    return 0;
#endif
}

void CompanionLeave() {
#ifndef MODULE_SERVER
    SCreature* c = Partner__14SAccountPlayerFv(FirstAccountPlayer());
    if (c != 0) {
        c->LeaveZone();
    }
#endif
}

// args[0]: which creatures, args[1]: the method name, then its arguments.
// The list's count (a script int in slot 0).
static inline int ScriptCount(ScriptObject* list) {
    return GetScriptSlot(list, 0).ToInt();
}

#pragma push
#pragma opt_loop_invariants off // the original computes &args[2] inside the loop
void CallOnCreatures(int argc, ScriptValue* args) {
#ifndef MODULE_SERVER
    if (argc < 2) {
        HANG();
    }
    void* context;
    ScriptObject* list = ScriptObjArrayAlloc(ScriptCall11A8EC(gScriptManager));
    context = ((ScriptManagerView*)gScriptManager)->mContext;
    SCreature* player = FirstAccountPlayer();
    SBC_BB650((int)player, (int)list, args[0].ToInt() != 0, 100000.0f);
    int n = ScriptCount(list);
    for (int i = 0; i < n; i++) {
        SCreature* c = WorldLookup(ScriptValueText(&(ScriptValue&)GetScriptElement(list, i)));
        c->CallMethod(ScriptValueString(&args[1], context), argc - 2, (int)&args[2]);
    }
    ScriptCall11E770(list);
#endif
}
#pragma pop

void OpenMenu(int menu) {
    SBC_A0B58(menu, 0);
}

void OpenMenu1() {
    SBC_A0B58(1, 0);
}

void OpenMenu0() {
    SBC_A0B58(0, 0);
}

u8 Query22E50() {
    return IsPadConnected(1);
}

u8 FlagA() {
    return FLAG_A != 0;
}

void Refresh91100() {
#ifndef MODULE_SERVER
    CurrentGameMode();
    GameModeEndToTitle();
#endif
}

#ifndef MODULE_SERVER
static void SaveDone(int err) {
    SetModeUpdateType(0);
}
#endif

// 1: the player may save; -1: a companion is busy; -2: a creature that
// blocks saving is near.
int CanSave() {
#ifdef MODULE_SERVER
    return 0;
#else
    if (gNotFirstPlay != 0) {
        HANG();
    }
    SCreature* c;
    SCreature* player = FirstAccountPlayer();
    CreatureIter it = CreatureIter(ZoneOf(FirstAccountPlayer()));
    for (; it.mCur < it.mEnd; it.Next()) {
        c = *it.mCur;
        SCreature* fellow = FellowOf(c);
        if (fellow != 0 && *(u32*)((u8*)fellow + 0x500) != 0 && fellow->IsBusy()) {
            return -1;
        }
        if ((TypeOf(c) & 0x20) && CreatureDistance((CCreature*)player, (CCreature*)c) < 40.0f) {
            return -2;
        }
    }
    return 1;
#endif
}

void Save() {
#ifndef MODULE_SERVER
    if (gNotFirstPlay != 0) {
        HANG();
    }
    SetModeUpdateType(1);
    StartSave(SaveDone);
#endif
}

int InMode15() {
#ifdef MODULE_SERVER
    return 0;
#else
    return gSavedPlayerKind == 0xF ? 1 : 0;
#endif
}

void SetZoneValue(f32 value) {
#ifndef MODULE_SERVER
    fn_2_10651C(ZoneOf(FirstAccountPlayer()), value);
#endif
}

void SetFlagB(int on) {
    FLAG_B = on != 0;
}
