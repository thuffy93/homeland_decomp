// The god view's ring menu items (server): chase, talk, god technique,
// charge sheet, up and down, and the god technique spiral's items. Names
// are placeholders. The labels and the spiral item's methods are inline
// (defined in the classes): MWCC emits them, and the vtables, at the end
// of the unit in reverse order, which is the original's .text/.data order.
// NONMATCHING: GodCmiRingGodTechnique::Run swaps r6/r7 (the hoisted
// sMiracle load and the item pointer: the front end numbers the hoisted
// load first).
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

// The god's announcer (lbl_4_bss_55854; see unk_09E528.cpp).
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
void fn_80029A78(int sound, u8 volume, u8 pan, int delay, int fade, s8 force); // plays a sound (main.dol)
void fn_80031240(int a);
void fn_80031268(void);
void fn_80030E50(int a, int b, int c);
void fn_4_A07DC(int a, int b);         // starts the chase (placeholder)
void fn_4_99890(TState<GodSystem>* state, const char* text); // a message on the screen (placeholder)
int fn_4_97C3C(GodPick* pick);         // the picked zone (placeholder)
GodZone* fn_4_57FA4(int zone);
int fn_4_E6C7C(GodZone* zone);
int fn_8001BCF4(int a, int port, void (*change)(void), void (*done)(int result), int b, int c, int d, int e);
const char* fn_8001C28C(void);
void fn_8001BF98(int port);
void fn_8001B72C(char* dst, const char* src, int size);
u8 fn_4_6D3A8(int a);
void fn_4_6D424(void);
void fn_4_9CE34(const char* text, char* out);
char* strcpy(char* dst, const char* src);
char* strcat(char* dst, const char* src);
u32 strlen(const char* s);
int sprintf(char* out, const char* fmt, ...);
extern int lbl_4_bss_53FAC;            // nonzero: the god view is locked (placeholder)
extern int lbl_4_bss_5A158[];
extern s8 lbl_804D6DFF;
extern char lbl_8017CCD0[];            // the host player's name
extern const u8 lbl_4_rodata_29E70[];  // the god's pad
extern const int lbl_4_rodata_266A0[]; // each map's world
extern GodAnnouncer* lbl_4_bss_55854;
extern const char* const lbl_4_rodata_2630C[]; // the item labels (placeholder)
extern const char* const lbl_4_rodata_26310[];
extern const char* const lbl_4_rodata_26300[];
extern const char* const lbl_4_rodata_26304[];
extern const char* const lbl_4_rodata_26308[];
extern const char* const lbl_4_rodata_26318[];
extern const char* const lbl_4_rodata_26324[];
extern const char* const lbl_804D96C0[];
extern const char* const lbl_804D96A4[];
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
extern int sMiracle; // unk_09E528's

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

extern "C" void* fn_80013694(u32 size);

// The spiral menu (main.dol).
class MenuSpiral {
public:
    static void* operator new(unsigned long size) { return fn_80013694(size); }
    MenuSpiral(const void* center, void* user, MenuStack* stack, void* desc, int sel, int offset);
    u8 unk0[0x10];
};

static inline const char* Label2630C() { return lbl_4_rodata_2630C[0]; }
static inline const char* Label26310() { return lbl_4_rodata_26310[0]; }
static inline const char* Label26300() { return lbl_4_rodata_26300[0]; }
static inline const char* Label26304() { return lbl_4_rodata_26304[0]; }
static inline const char* Label26308() { return lbl_4_rodata_26308[0]; }
static inline const char* Label26318() { return lbl_4_rodata_26318[0]; }
static inline const char* Label26324() { return lbl_4_rodata_26324[0]; }
static inline const char* LabelD96C0() { return lbl_804D96C0[0]; }
static inline const char* LabelD96A4() { return lbl_804D96A4[0]; }
static inline GodAnnouncer* Announcer() { return lbl_4_bss_55854; }

static inline GodState* Screen(void* user) { return (GodState*)user; }

// Down: into the picked zone's detail view.
class GodCmiRingDown : public MenuItemRing {
public:
    GodCmiRingDown();
    virtual const char* GetLabel(void* user) { return Label26304(); }
    virtual int IsEnabled(void* user);
    virtual int Run(void* user, Menu* menu);
};

// Up: back to the screen before.
class GodCmiRingUp : public MenuItemRing {
public:
    GodCmiRingUp();
    virtual const char* GetLabel(void* user) { return Label26308(); }
    virtual int IsEnabled(void* user);
    virtual int Run(void* user, Menu* menu);
};

// The charge sheet.
class GodCmiRingChargeSheet : public MenuItemRing {
public:
    GodCmiRingChargeSheet();
    virtual const char* GetLabel(void* user) { return LabelD96C0(); }
    virtual int Run(void* user, Menu* menu);
};

// The god techniques (a spiral of GtmiSpiral items).
class GodCmiRingGodTechnique : public MenuItemRing {
public:
    GodCmiRingGodTechnique();
    virtual const char* GetLabel(void* user) { return Label26300(); }
    virtual int IsEnabled(void* user);
    virtual int Run(void* user, Menu* menu);
};

// Talk to everyone.
class GodCmiRingTalk : public MenuItemRing {
public:
    GodCmiRingTalk();
    virtual const char* GetLabel(void* user) { return Label26310(); }
    virtual int Run(void* user, Menu* menu);
};

// Chase (follow a creature).
class GodCmiRingChase : public MenuItemRing {
public:
    GodCmiRingChase();
    virtual const char* GetLabel(void* user) { return Label2630C(); }
    virtual int IsEnabled(void* user);
    virtual int Run(void* user, Menu* menu);
};

// An entry of a spiral menu (main.dol; see CMyPlayer_2.cpp; its default
// methods are MenuFrameSpiral's).
class MenuItemSpiral {
public:
    MenuItemSpiral() : m0(0) {}

    /* 0x0 */ int m0;

    virtual const char* GetLabel(void* user) const = 0;
    virtual Color GetColor(void* user) { return COLOR_WHITE; }
    virtual int IsEnabled(void* user) const { return 1; }
    virtual int Run(void* user, Menu* menu) const = 0;
    virtual const char* GetHelp(void* user) { return 0; }
};

// A god technique in the spiral (m0: the technique).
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
    return MiracleName(m0);
}

inline Color GtmiSpiral::GetColor(void* user) {
    return Color(0xFF, 0xE6, 0xE6, 0xFF);
}

inline int GtmiSpiral::IsEnabled(void* user) const {
    return CanCast(m0);
}

inline int GtmiSpiral::Run(void* user, Menu* menu) const {
    return StartMiracle(m0, (MenuStack*)menu);
}

// The technique's description, with its cost.
inline const char* GtmiSpiral::GetHelp(void* user) {
    static char sHelp[100];
    int id = m0;
    if (id == 9) {
        sprintf(sHelp, "%s\x81\x69%d-%d\x81\x6A", MiracleDesc(id), 0xC, 0x4268);
    } else if (id == 6) {
        if (((GodState*)gActingList.mState)->GetId() == 3) {
            GodStateDetailView* s = (GodStateDetailView*)gActingList.mState;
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

int GodCmiRingDown::IsEnabled(void* user) {
    if (Screen(user)->GetId() == 3) {
        return 0;
    }
    return (bool)(*(void**)((u8*)user + 0x18) != 0);
}

static void OnDownFaded(int a, int b, void* data);
#define sDungeonMap lbl_4_bss_5A158
static inline int& DungeonMap() { return sDungeonMap[0]; }

int GodCmiRingDown::Run(void* user, Menu* menu) {
    GodState* screen = (GodState*)user;
    GodPick* pick = *(GodPick**)((u8*)user + 0x18);
    if (pick == 0) {
        return 0;
    }
    if (pick->mKind->mKind == 2 && screen->GetId() == 1) {
        screen->FadeOut(OnDownFaded);
        fn_80029A78(0x218, 100, 0x40, 0, 0, 0);
        return 1;
    }
    int index = fn_4_97C3C(pick);
    GodZone* zone = fn_4_57FA4(index);
    bool other = false;
    int world = lbl_4_rodata_266A0[index];
    for (int i = 0; i < 0x146; i++) {
        if (world == lbl_4_rodata_266A0[i]) {
            GodZone* z = fn_4_57FA4(i);
            if (z != 0 && zone != z && fn_4_E6C7C(z) != 0) {
                other = true;
                break;
            }
        }
    }
    if (zone == 0 && other) {
        fn_4_99890(gActingList.mState, Label26324());
        return 3;
    }
    if (zone == 0) {
        fn_4_99890(gActingList.mState, Label26318());
        return 3;
    }
    if (fn_4_E6C7C(zone) == 0 && other) {
        fn_4_99890(gActingList.mState, Label26324());
        return 3;
    }
    if (zone->mState != 3) {
        fn_4_99890(gActingList.mState, Label26318());
        return 3;
    }
    if (fn_4_E6C7C(zone) == 0) {
        fn_4_99890(gActingList.mState, Label26318());
        return 3;
    }
    ScreenPos cursor;
    cursor.x = 0;
    cursor.y = 0;
    screen->GetCursor(&cursor);
    fn_80031240(5);
    GodStateDetailView* s = new (&gActingList) GodStateDetailView;
    s->SetZone(fn_4_97C3C(pick));
    s->SetCursor(&cursor);
    GodStateHandler* h = &gActingList;
    h->Change(s);
    fn_80029A78(0x218, 100, 0x40, 0, 0, 0);
    return 3;
}

static void OnDownFaded(int a, int b, void* data) {
    GodStateHandler* sys = &gActingList;
    GodPick* pick = *(GodPick**)((u8*)sys->mState + 0x18);
    if (pick == 0) {
        fn_80031268();
        fn_80030E50(0, 1, 5);
        return;
    }
    GodStateDungeonView* s = new (sys) GodStateDungeonView;
    DungeonMap() = pick->mMap;
    GodStateHandler* h = &gActingList;
    h->Change(s);
}

GodCmiRingUp::GodCmiRingUp() {
}

int GodCmiRingUp::IsEnabled(void* user) {
    return Screen(user)->GetId() != 1 ? 1 : 0;
}

int GodCmiRingUp::Run(void* user, Menu* menu) {
    Screen(user)->Cancel();
    fn_80029A78(0x217, 100, 0x40, 0, 0, 0);
    return 1;
}

GodCmiRingChargeSheet::GodCmiRingChargeSheet() : MenuItemRing(0x40) {
}

int GodCmiRingChargeSheet::Run(void* user, Menu* menu) {
    int n = gSysMsgSheet.mCount;
    if (n == 0) {
        fn_4_99890(gActingList.mState, LabelD96A4());
        return 1;
    }
    MenuStack* stack = (MenuStack*)gActingList.m1BC;
    if (menu) {
        stack = menu->mStack;
    }
    OpenChargeSheet(n, stack, &gSysMsgSheet);
    return 0;
}

GodCmiRingGodTechnique::GodCmiRingGodTechnique() : MenuItemRing(0xF00000) {
}

int GodCmiRingGodTechnique::IsEnabled(void* user) {
    if (lbl_4_bss_53FAC == 0 && MiracleCount() > 0) {
        return 1;
    }
    return 0;
}

static int OnSpiralChosen(void* user, Menu* menu);

// Opens the god technique spiral at the one used last.
int GodCmiRingGodTechnique::Run(void* user, Menu* menu) {
    static GtmiSpiral sItems[0x17];
    static GtmiSpiral* sPtrs[0x17];
    static SpiralDesc sDesc = {0, sPtrs, OnSpiralChosen};
    sDesc.mCount = MiracleCount();
    if (sDesc.mCount > 0x17) {
        HANG();
    }
    int sel = 0;
    for (int i = 0; i < sDesc.mCount; i++) {
        sItems[i].m0 = i + 1;
        sPtrs[i] = &sItems[i];
        if (i + 1 == sMiracle) {
            sel = i;
        }
    }
    if (!lbl_804D6DFF) {
        sel = 0;
    }
    new MenuSpiral(&MenuPoint(0x140, 0x130), user, (MenuStack*)gActingList.m1BC, &sDesc, sel, (int)&MenuPoint(0x96, 0x186));
    return 0;
}

GtmiSpiral::GtmiSpiral() {
}

static int OnSpiralChosen(void* user, Menu* menu) {
    void* f = menu->mFrame;
    sMiracle = ((GtmiSpiral**)*(void**)((u8*)f + 0x48))[*(int*)((u8*)f + 0x58)]->m0;
    return 1;
}

static FrameText* sTalkText;

GodCmiRingTalk::GodCmiRingTalk() : MenuItemRing(0xF) {
    sTalkText = 0;
}

static void OnTalkChange();
static inline u8 Port() { return lbl_4_rodata_29E70[0]; }
static void OnTalkDone(int result);

int GodCmiRingTalk::Run(void* user, Menu* menu) {
    fn_8001BCF4(0x2A, Port(), OnTalkChange, OnTalkDone, 0, 0, -1, 3);
    sTalkText = new FrameText(0x44, 0x64, 0x15, 2);
    return 1;
}

static inline FrameText* TalkText() { return sTalkText; }

static void OnTalkChange() {
    FrameText** t = &sTalkText;
    (*t)->SetWrappedText(fn_8001C28C(), 0x2B);
}

static const u8 sFrameHidden[1] = {0x40};

static void OnTalkDone(int result) {
    if (result == 2) {
        char text[0x74];
        fn_4_9CE34(fn_8001C28C(), text);
        HostSay(text, 0, 0);
        HostAddressAll();
        if (fn_4_6D3A8(0x2DD)) {
            Announcer()->Begin(0x13);
            Announcer()->Byte(0x64);
            Announcer()->Byte(0);
            Announcer()->Flag24(0);
            Announcer()->Flag20(0);
            fn_4_6D424();
        }
    }
    if (sTalkText != 0) {
        sTalkText->mFlags |= sFrameHidden[0];
    }
    fn_8001BF98(Port());
}

// "<host>: <text>" (unk_09E528 uses it too).
extern "C" void fn_4_9CE34(const char* text, char* out) {
    char line[0x80];
    strcpy(line, lbl_8017CCD0);
    strcat(line, "\x81\x46\x81\x75");
    strcat(line, text);
    fn_8001B72C(out, line, 0x73);
}

GodCmiRingChase::GodCmiRingChase() : MenuItemRing(0x20) {
}

int GodCmiRingChase::Run(void* user, Menu* menu) {
    fn_4_A07DC(0, 0);
    return 0;
}

int GodCmiRingChase::IsEnabled(void* user) {
    return lbl_4_bss_53FAC == 0;
}

