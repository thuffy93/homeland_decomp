// System script helpers of the host (alone HostSystem143D9C, server HostSystem143D9C):
// the account players as a script array, the mode slot and its menus, the
// memory card slots, option flags, the reboot, player lookup and three
// name tables. The server keeps the alone-only ones as stubs. Callees
// without stable names keep their address names. Names are placeholders.
#include "types.h"
#include "game/common.h"
#include "game/ScriptBuiltinCallees.h"

#define HANG() while (true) {}

#ifdef MODULE_SERVER
#define PLAYER_MAX 0x23
#define ALONE_ONLY(x)
#define ALONE_OR_HANG(x) HANG();
#else
#define PLAYER_MAX 0x12
#define ALONE_ONLY(x) x
#define ALONE_OR_HANG(x) x
#endif
// ALONE_ONLY: the server's copy is empty; ALONE_OR_HANG: it hangs.

// A script value: an integer tagged as (n << 2) | 1.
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

struct PoolView {
    u8 mFlags[4];
    u8* mCells;
    u8 mUsed[4];
    int mCellSize;
};

// All net objects.
struct CellIter {
    CellIter(void* array, int start, int count);
    void Next();
    void* Get() { return mArray->mCells + mIndex * mArray->mCellSize; }

    PoolView* mArray;
    int mStart;
    int mEnd;
    int mIndex;
};

class SCreature;
SCreature* FirstAccountPlayer();
SCreature* FindPlayer(u16 id);
void HostA0390(int a);
void HostA03A4(int a);
void Reboot();

extern "C" {
char* strcpy(char* dst, const char* src);
u8 IsFigureOwned(int slot);
void UnlockFigure(void);
void SetFigureOwned(int a);
int HasBroadbandAdapter(void);
void SetDirectIpMode(void);
void AddClearPoints(void);
#ifdef MODULE_SERVER
void LearnGodTechnique(int a);
int CountAccountPlayers(void);
#else
void* ToGameMode(void* mode); // the mode's menu
void GameModeEnd(void* menu, int id, int a);
void GameModeOpenFigure(void* menu);
void GameModeOpenAccessory(void* menu);
int CountAccountPlayers(void);
#endif
}
#ifndef MODULE_SERVER
void HostA04BC(); // Host0A00F8.cpp
void HostA053C(); // Host0A00F8.cpp
#endif

extern u8 gNetObjects[];
extern void* gCurrentMode;
extern s32 gNotFirstPlay; // 0: the first-play adventure, 1: every other scene
extern s32 gPickedFigure; // the mascot figure picked on the shelf, 0xFF none
extern s8 gOnlineGameInProgress;
extern s8 gOfflineGameInProgress;
extern u8 gDirectIp;
extern u8 gStoryProgress;
extern u8 lbl_804D6DF9;
extern s8 gJoinedWorld;
extern u8 gHostedWorld[];
extern u8 gNetSettings[];

// Name tables in the module's .rodata (other units).
struct NameEntry12 {
    const char* mName;
    u8 unk4[8];
};
struct NameEntry16 {
    const char* mName;
    u8 unk4[0xC];
};
#ifdef MODULE_SERVER
extern NameEntry12 gFigureInfo[];
extern NameEntry16 gAccessoryInfo[];
extern const char* const gGodMiracleNames[];
extern s32 gWorldEndPhase;
#define NAMES12 gFigureInfo
#define NAMES16 gAccessoryInfo
#define GOD_NAMES gGodMiracleNames
#else
extern NameEntry12 gFigureInfo[];
extern NameEntry16 gAccessoryInfo[];
extern const char* const gGodTechniqueShopNames[];
#define NAMES12 gFigureInfo
#define NAMES16 gAccessoryInfo
#define GOD_NAMES gGodTechniqueShopNames
#endif

static char sName12[0x10];
static char sName16[0x1C];
static char sGodName[0x18];

void* PlayerScript2() {
    ALONE_OR_HANG(return (u8*)FirstAccountPlayer() + 0x60;)
}

static inline void SetSlot(ScriptObject* obj, int i, int raw) {
    SetScriptSlot(obj, i, ScriptValue::Make(raw));
}
static inline void SetElement(ScriptObject* obj, int i, int raw) {
    SetScriptElement(obj, i, ScriptValue::Make(raw));
}

// Fills a script array with every account player's script instance.
void AccountPlayers(ScriptValue* out) {
    ScriptObject* obj = CheckScriptZero(out);
    int n = 0;
    CellIter it = CellIter(gNetObjects, 0, PLAYER_MAX);
    for (; it.mIndex < it.mEnd; it.Next()) {
        u8* c = (u8*)it.Get();
        if (*(u16*)(c + 4) == 0x8011) {
            SetScriptElement(obj, n, ScriptValue::Make(ScriptRawOf(c + 0x60)));
            n++;
        }
    }
    SetSlot(obj, 0, (n << 2) | 1);
}

int ModeSlot() {
    ALONE_OR_HANG(return gPickedFigure;)
}

void SetModeSlot(int slot) {
#ifdef MODULE_SERVER
    HANG();
#else
    if (slot >= 0xF && slot != 0xFF) {
        HANG();
    }
    gPickedFigure = slot;
#endif
}

static inline void CheckSlot(u8 slot) {
    if (slot >= 0xF) {
        HANG();
    }
}
// Card slots 1-14, and 0x1F3 for the last one.
int CardSlotUsed(int id) {
    int slot;
    if (id == 0x1F3) {
        slot = 0xE;
    } else {
        if (id < 1 || id > 0xE) {
            HANG();
        }
        slot = id - 1;
    }
    CheckSlot(slot);
    int back = 0x1F3;
    if (slot != 0xE) {
        back = slot + 1;
    }
    if (id != back) {
        HANG();
    }
    return IsFigureOwned(slot) ? 1 : 0;
}

void Stub143F7C() {
    ALONE_OR_HANG(;)
}

void Stub143F80() {
    ALONE_OR_HANG(;)
}

void GiveFigure(int a) {
    ALONE_ONLY(UnlockFigure(); SetFigureOwned(a);)
}

void UnlockScriptFigure() {
    ALONE_ONLY(UnlockFigure();)
}

void GrantReward18(); // Host115628.cpp (alone)
void GrantReward0();

void Call115AD4() {
    ALONE_ONLY(GrantReward18();)
}

void Call115AF8() {
    ALONE_ONLY(GrantReward0();)
}

u8 FlagDA9() {
    return gOfflineGameInProgress != 0;
}

u8 FlagC660() {
    return gJoinedWorld != 0;
}

u8 FlagC711() {
    return (s8)gHostedWorld[0x81] != 0;
}

static inline u8 IsRoomSlot(int slot) {
    u8 ok = 0;
    if (slot >= 0 && slot <= 0xD) {
        ok = 1;
    }
    return ok;
}
static inline void CheckRoomSlot() {
    int slot = gPickedFigure;
    CheckSlot(slot);
    if (!IsRoomSlot(slot)) {
        HANG();
    }
}

#ifndef MODULE_SERVER
#define OPEN_MENU(id) GameModeEnd(ToGameMode(gCurrentMode), id, 0)
#endif

void OpenMenuC() {
    ALONE_OR_HANG(CheckRoomSlot(); OPEN_MENU(0xC);)
}

void OpenMenuD() {
    ALONE_OR_HANG(OPEN_MENU(0xD);)
}

void CallA04BC() {
    ALONE_OR_HANG(HostA04BC();)
}

void OpenMenu9() {
    ALONE_OR_HANG(OPEN_MENU(9);)
}

void OpenMenuA() {
    ALONE_OR_HANG(OPEN_MENU(0xA);)
}

u8 FlagDA8() {
    return gOnlineGameInProgress != 0;
}

void OpenMenuE() {
    ALONE_OR_HANG(CheckRoomSlot(); OPEN_MENU(0xE);)
}

void OpenMenuF() {
    ALONE_OR_HANG(OPEN_MENU(0xF);)
}

void CallA053C() {
    ALONE_OR_HANG(HostA053C();)
}

void OpenMenu11() {
    ALONE_OR_HANG(OPEN_MENU(0x11);)
}

void OpenMenu12() {
    ALONE_OR_HANG(OPEN_MENU(0x12);)
}

void OpenMenu13() {
    ALONE_OR_HANG(OPEN_MENU(0x13);)
}

void OpenMenuB() {
#ifndef MODULE_SERVER
    if (gNotFirstPlay == 0) {
        HANG();
    }
    OPEN_MENU(0xB);
#endif
}

void Menu91068() {
    ALONE_OR_HANG(GameModeOpenFigure(ToGameMode(gCurrentMode));)
}

void Menu910B4() {
    ALONE_OR_HANG(GameModeOpenAccessory(ToGameMode(gCurrentMode));)
}

u8 CanUseMenu() {
#ifdef MODULE_SERVER
    return gWorldEndPhase == 0;
#else
    return 1;
#endif
}

void SetOption(int on) {
    if (on != 0) {
        HostA0390(1);
    } else {
        HostA03A4(1);
    }
}

void SetOption2() {
    HostA0390(2);
}

void SetValueDF8(int value) {
    if (value < 0 || value > 0xFF) {
        HANG();
    }
    gStoryProgress = value;
}

u8 ValueDF8() {
    return gStoryProgress;
}

u8 ValueDF9() {
    return lbl_804D6DF9;
}

void SetValueDF9(int value) {
    if (value >= 3) {
        HANG();
    }
    lbl_804D6DF9 = value;
}

u8 ValueDF8Full() {
    return gStoryProgress >= 100;
}

void Stub1444D0() {}

void CallA03B8(int a) {
    if (gNotFirstPlay != 1) {
        HANG();
    }
    SBC_A03B8(a);
}

u8 Query6E70() {
    return HasBroadbandAdapter();
}

u8 ByteC848() {
    return gNetSettings[0x424];
}

int Is14453C() {
#ifdef MODULE_SERVER
    return 1;
#else
    return 0;
#endif
}

u8 ByteDCC() {
    return gDirectIp;
}

void Call5FE0() {
    SetDirectIpMode();
}

void Call6A80() {
    ALONE_OR_HANG(AddClearPoints();)
}

void DoReboot() {
    ALONE_OR_HANG(Reboot();)
}

void CallC9954() {
    SBC_C9954();
}

void Call6E40(int a) {
#ifdef MODULE_SERVER
    if (a < 0x18) {
        LearnGodTechnique(a);
    }
#endif
}

void* FindPlayerScript(int id) {
    SCreature* c = FindPlayer(id);
    if (c == 0) {
        return 0;
    }
    return (u8*)c + 0x60;
}

char* Name12(int i) {
    if ((u8)i >= 0xF) {
        HANG();
    }
    strcpy(sName12, NAMES12[i].mName);
    return sName12;
}

char* Name16(u32 i) {
    if (i >= 0x3C) {
        HANG();
    }
    strcpy(sName16, NAMES16[i].mName);
    return sName16;
}

char* GodName(int i) {
    strcpy(sGodName, GOD_NAMES[i]);
    return sGodName;
}
