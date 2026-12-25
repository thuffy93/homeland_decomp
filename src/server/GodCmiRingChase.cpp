// The god view's ring menu items (server): chase, talk, god technique,
// charge sheet, up and down, and the god technique spiral's items. Names
// are placeholders. The labels and the spiral item's methods are inline
// (defined in the classes): MWCC emits them, and the vtables, at the end
// of the unit in reverse order, which is the original's .text/.data order.
#include "types.h"
#include "game/common.h"
#include "game/RelMenuItemRing.h"
#include "game/GodState.h"
#include "game/main/Frame.h"

// Unreferenced file statics (as in AppearanceCCreature).
static u32 sRed = 0xA40025FF;
static u32 sYellow = 0xFFD63FFF;
static u32 sGreen = 0x67CC67FF;
static u8 sUnkC = 1;
static f64 sUnk10 = 3.0;
static f64 sUnk18 = 0.5;
#include "game/ServerPtmf.h"

#define HANG() while (true) {}

class SZone {
public:
    int EventAverage();
};

// The god's announcer (gHostStream; see GodMiracles.cpp).
class GodAnnouncer {
public:
    virtual void V08();
    virtual void Byte(int v);  // slot 0x0C
    virtual void Begin(int a); // slot 0x10
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void Flag20(int v); // slot 0x20
    virtual void Flag24(int v); // slot 0x24
};

// What the screen has picked (GodState+0x18; placeholder).
struct GodPickKind {
    u8 unk0[4];
    /* 0x4 */ s16 mKind; // 2: a dungeon
};
struct GodPick {
    u8 unk0[8];
    /* 0x8 */ GodPickKind* mKind;
    /* 0xC */ s16 mMap;
};

extern "C" {
void QueueSound(int sound, u8 volume, u8 pan, int delay, int fade, s8 force); // plays a sound (main.dol)
void StartSpecialFade(int a);
void EndSpecialFade(void);
void StartLayerFadeBlack(int a, int b, int c);
void GodShowMessage(TState<GodSystem>* state, const char* text); // a message on the screen (placeholder)
GodZone* FindZoneOfMap(int zone);
#define fn_4_E6C7C ZonePlayerCount__FP4Zone
int fn_4_E6C7C(GodZone* zone);
int OpenKtieEditor(int a, int port, void (*change)(void), void (*done)(int result), int b, int c, int d, int e);
const char* GetKtieText(void);
void CloseKtieEditorForPort(int port);
void CopyStringBounded(char* dst, const char* src, int size);
u8 BeginHostMessage(int a);
void EndHostMessage(void);
void FormatHostSpeech(const char* text, char* out);
char* strcpy(char* dst, const char* src);
char* strcat(char* dst, const char* src);
u32 strlen(const char* s);
int sprintf(char* out, const char* fmt, ...);
extern int gWorldEndPhase;            // the world's end, a step 0-13
extern int gGodDungeonMap[];
extern s8 gRememberTechniqueCursor;
extern char gSavedPlayerName[];            // the player's name in the system save
extern const u8 gGodPad[];  // the god's pad
extern const int gMapAreaTile[]; // each map's world
extern GodAnnouncer* gHostStream;
extern const char* const gMsgChase[]; // the item labels (placeholder)
extern const char* const gMsgAnnounce[];
extern const char* const gMsgMiracles[];
extern const char* const gMsgDescend[];
extern const char* const gMsgAscend[];
extern const char* const gMsgCantDescendNobody[];
extern const char* const gMsgDescendFailed[];
extern const char* const gMsgMenuHistory[];
extern const char* const gMsgNoHistory[];
}

s16 MiracleCount();
s16 MiracleCost(int i);
const char* MiracleDesc(int i);
const char* MiracleName(int i);
int CanCast(int i);
class MenuStack;
int StartMiracle(u32 i, MenuStack* stack);
int HostSay(const char* text, bool a, int b);
void HostAddressAll();
extern int sMiracle; // GodMiracles's

// A charge sheet (main.dol; placeholder).
struct ChargeSheet {
    u8 unk0[2];
    s16 mCount;
};
extern ChargeSheet gSysMsgSheet;
void OpenChargeSheet(int count, MenuStack* stack, ChargeSheet* sheet);

// The menu a ring item runs in (placeholder).
class Menu {
public:
    u8 unk0[4];
    MenuStack* mStack;
    /* 0x8 */ void* mFrame;
};

struct MenuPoint {
    s16 x, y;
    MenuPoint(s16 ax, s16 ay) : x(ax), y(ay) {}
};

extern "C" void* __nw__4MenuFUl(u32 size);

// The spiral menu (main.dol).
class MenuSpiral {
public:
    static void* operator new(unsigned long size) { return __nw__4MenuFUl(size); }
    MenuSpiral(const void* center, void* user, MenuStack* stack, void* desc, int sel, int offset);
    u8 unk0[0x10];
};

static inline const char* Label26318() { return gMsgCantDescendNobody[0]; }
static inline const char* Label26324() { return gMsgDescendFailed[0]; }
static inline const char* LabelD96A4() { return gMsgNoHistory[0]; }
static inline GodAnnouncer* Announcer() { return gHostStream; }

static inline GodState* Screen(void* user) { return (GodState*)user; }

#include "game/GodRingItems.h"

// An entry of a spiral menu (main.dol; see CMyPlayer_2.cpp; its default
// methods are MenuFrameSpiral's).
class MenuItemSpiral {
public:
    MenuItemSpiral() : mId(0) {}

    /* 0x0 */ int mId;

    virtual const char* GetLabel(void* user) const = 0;
    virtual Color GetColor(void* user) { return COLOR_WHITE; }
    virtual int IsEnabled(void* user) const { return 1; }
    virtual int Run(void* user, Menu* menu) const = 0;
    virtual const char* GetHelp(void* user) { return 0; }
};

// A god technique in the spiral (mId: the technique).
class GtmiSpiral : public MenuItemSpiral {
public:
    GtmiSpiral();
    virtual const char* GetLabel(void* user) const;
    virtual Color GetColor(void* user);
    virtual int IsEnabled(void* user) const;
    virtual int Run(void* user, Menu* menu) const;
    virtual const char* GetHelp(void* user);
};

inline const char* GtmiSpiral::GetLabel(void* user) const {
    return MiracleName(mId);
}

inline Color GtmiSpiral::GetColor(void* user) {
    return Color(0xFF, 0xE6, 0xE6, 0xFF);
}

inline int GtmiSpiral::IsEnabled(void* user) const {
    return CanCast(mId);
}

inline int GtmiSpiral::Run(void* user, Menu* menu) const {
    return StartMiracle(mId, (MenuStack*)menu);
}

// The technique's description, with its cost.
inline const char* GtmiSpiral::GetHelp(void* user) {
    static char sHelp[100];
    int id = mId;
    if (id == 9) {
        sprintf(sHelp, "%s\x81\x69%d-%d\x81\x6A", MiracleDesc(id), 0xC, 0x4268);
    } else if (id == 6) {
        if (((GodState*)gActingList.mHandler.mState)->GetId() == 3) {
            GodStateDetailView* s = (GodStateDetailView*)gActingList.mHandler.mState;
            if (s->Zone() != 0) {
                sprintf(sHelp, "%s\x81\x69%d\x81\x6A", MiracleDesc(id), ((SZone*)s->Zone())->EventAverage());
            } else {
                sprintf(sHelp, "%s\x81\x69\x81\x48\x81\x6A", MiracleDesc(id));
            }
        } else {
            sprintf(sHelp, "%s\x81\x69\x81\x48\x81\x6A", MiracleDesc(id));
        }
    } else {
        int cost = MiracleCost(id);
        sprintf(sHelp, "%s\x81\x69%d\x81\x6A", MiracleDesc(id), cost);
    }
    if (strlen(sHelp) >= 100) {
        HANG();
    }
    return sHelp;
}

// The spiral's items.
struct SpiralDesc {
    /* 0x0 */ u32 mCount;
    /* 0x4 */ GtmiSpiral** mItems;
    /* 0x8 */ int (*mOnChosen)(void* user, Menu* menu);
};

GodCmiRingDown::GodCmiRingDown() {
}

bool GodCmiRingDown::IsEnabled(void* user) {
    if (Screen(user)->GetId() == 3) {
        return 0;
    }
    return *(void**)((u8*)user + 0x18);
}

static void OnDownFaded(int a, int b, void* data);
#define sDungeonMap gGodDungeonMap
static inline int& DungeonMap() { return sDungeonMap[0]; }

int GodCmiRingDown::Run(void* user, Menu* menu) const {
    GodState* screen = (GodState*)user;
    GodPick* pick = *(GodPick**)((u8*)user + 0x18);
    if (pick == 0) {
        return 0;
    }
    if (pick->mKind->mKind == 2 && screen->GetId() == 1) {
        screen->FadeOut(OnDownFaded);
        QueueSound(0x218, 100, 0x40, 0, 0, 0);
        return 1;
    }
    int index = ((GodAreaTile*)pick)->GetZone();
    GodZone* zone = FindZoneOfMap(index);
    bool other = false;
    int world = gMapAreaTile[index];
    for (int i = 0; i < 0x146; i++) {
        if (world == gMapAreaTile[i]) {
            GodZone* z = FindZoneOfMap(i);
            if (z != 0 && zone != z && fn_4_E6C7C(z) != 0) {
                other = true;
                break;
            }
        }
    }
    if (zone == 0 && other) {
        GodShowMessage(gActingList.mHandler.mState, Label26324());
        return 3;
    }
    if (zone == 0) {
        GodShowMessage(gActingList.mHandler.mState, Label26318());
        return 3;
    }
    if (fn_4_E6C7C(zone) == 0 && other) {
        GodShowMessage(gActingList.mHandler.mState, Label26324());
        return 3;
    }
    if (zone->mState != 3) {
        GodShowMessage(gActingList.mHandler.mState, Label26318());
        return 3;
    }
    if (fn_4_E6C7C(zone) == 0) {
        GodShowMessage(gActingList.mHandler.mState, Label26318());
        return 3;
    }
    ScreenPos cursor;
    cursor.x = 0;
    cursor.y = 0;
    screen->GetCursor(&cursor);
    StartSpecialFade(5);
    GodStateDetailView* s = new (&gActingList.mHandler) GodStateDetailView;
    s->SetZone(((GodAreaTile*)pick)->GetZone());
    s->SetCursor(&cursor);
    GodStateHandler* h = &gActingList.mHandler;
    h->Change(s);
    QueueSound(0x218, 100, 0x40, 0, 0, 0);
    return 3;
}

static void OnDownFaded(int a, int b, void* data) {
    GodStateHandler* sys = &gActingList.mHandler;
    GodPick* pick = *(GodPick**)((u8*)sys->mState + 0x18);
    if (pick == 0) {
        EndSpecialFade();
        StartLayerFadeBlack(0, 1, 5);
        return;
    }
    GodStateDungeonView* s = new (sys) GodStateDungeonView;
    DungeonMap() = pick->mMap;
    GodStateHandler* h = &gActingList.mHandler;
    h->Change(s);
}

GodCmiRingUp::GodCmiRingUp() {
}

bool GodCmiRingUp::IsEnabled(void* user) {
    return Screen(user)->GetId() != 1;
}

int GodCmiRingUp::Run(void* user, Menu* menu) const {
    Screen(user)->Cancel();
    QueueSound(0x217, 100, 0x40, 0, 0, 0);
    return 1;
}

GodCmiRingChargeSheet::GodCmiRingChargeSheet() : MenuItemRing(0x40) {
}

int GodCmiRingChargeSheet::Run(void* user, Menu* menu) const {
    int n = gSysMsgSheet.mCount;
    if (n == 0) {
        GodShowMessage(gActingList.mHandler.mState, LabelD96A4());
        return 1;
    }
    MenuStack* stack = (MenuStack*)gActingList.mHandler.mMenuStack;
    if (menu) {
        stack = menu->mStack;
    }
    OpenChargeSheet(n, stack, &gSysMsgSheet);
    return 0;
}

// Whether the god may act.
static inline u8 GodFree() {
    return gWorldEndPhase == 0;
}

GodCmiRingGodTechnique::GodCmiRingGodTechnique() : MenuItemRing(0xF00000) {
}

bool GodCmiRingGodTechnique::IsEnabled(void* user) {
    if (GodFree() && MiracleCount() > 0) {
        return 1;
    }
    return 0;
}

static int OnSpiralChosen(void* user, Menu* menu);

// Opens the god technique spiral at the one used last.
int GodCmiRingGodTechnique::Run(void* user, Menu* menu) const {
    static GtmiSpiral sItems[0x17];
    static GtmiSpiral* sPtrs[0x17];
    static SpiralDesc sDesc = {0, sPtrs, OnSpiralChosen};
    sDesc.mCount = MiracleCount();
    if (sDesc.mCount > 0x17) {
        HANG();
    }
    int sel = 0;
    int cur = sMiracle; // a named copy: allocated after the item pointer
    for (int i = 0; i < sDesc.mCount; i++) {
        sItems[i].mId = i + 1;
        sPtrs[i] = &sItems[i];
        if (i + 1 == cur) {
            sel = i;
        }
    }
    if (!gRememberTechniqueCursor) {
        sel = 0;
    }
    new MenuSpiral(&MenuPoint(0x140, 0x130), user, (MenuStack*)gActingList.mHandler.mMenuStack, &sDesc, sel, (int)&MenuPoint(0x96, 0x186));
    return 0;
}

GtmiSpiral::GtmiSpiral() {
}

static int OnSpiralChosen(void* user, Menu* menu) {
    void* f = menu->mFrame;
    sMiracle = ((GtmiSpiral**)*(void**)((u8*)f + 0x48))[*(int*)((u8*)f + 0x58)]->mId;
    return 1;
}

static FrameText* sTalkText;

GodCmiRingTalk::GodCmiRingTalk() : MenuItemRing(0xF) {
    sTalkText = 0;
}

static void OnTalkChange();
static inline u8 Port() { return gGodPad[0]; }
static void OnTalkDone(int result);

int GodCmiRingTalk::Run(void* user, Menu* menu) const {
    OpenKtieEditor(0x2A, Port(), OnTalkChange, OnTalkDone, 0, 0, -1, 3);
    sTalkText = new FrameText(0x44, 0x64, 0x15, 2);
    return 1;
}

static inline FrameText* TalkText() { return sTalkText; }

static void OnTalkChange() {
    FrameText** t = &sTalkText;
    (*t)->SetWrappedText(GetKtieText(), 0x2B);
}

static const u8 sFrameHidden[1] = {0x40};

static void OnTalkDone(int result) {
    if (result == 2) {
        char text[0x74];
        FormatHostSpeech(GetKtieText(), text);
        HostSay(text, 0, 0);
        HostAddressAll();
        if (BeginHostMessage(0x2DD)) {
            Announcer()->Begin(0x13);
            Announcer()->Byte(0x64);
            Announcer()->Byte(0);
            Announcer()->Flag24(0);
            Announcer()->Flag20(0);
            EndHostMessage();
        }
    }
    if (sTalkText != 0) {
        sTalkText->mFlags |= sFrameHidden[0];
    }
    CloseKtieEditorForPort(Port());
}

// "<host>: <text>" (GodMiracles uses it too).
extern "C" void FormatHostSpeech(const char* text, char* out) {
    char line[0x80];
    strcpy(line, gSavedPlayerName);
    strcat(line, "\x81\x46\x81\x75");
    strcat(line, text);
    CopyStringBounded(out, line, 0x73);
}

class SPlayer;
void ShowChase(u8 send, SPlayer* to); // GodMiracles

GodCmiRingChase::GodCmiRingChase() : MenuItemRing(0x20) {
}

int GodCmiRingChase::Run(void* user, Menu* menu) const {
    ShowChase(0, 0);
    return 0;
}

bool GodCmiRingChase::IsEnabled(void* user) {
    return GodFree();
}

