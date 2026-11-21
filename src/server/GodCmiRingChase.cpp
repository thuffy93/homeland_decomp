// The god view's ring menu items (server): chase, talk, god technique,
// charge sheet, up and down, and the god technique spiral's items. Names
// are placeholders.
// NONMATCHING: a draft; the item constructors need a MenuItemRing(int mask)
// constructor in game/RelMenuItemRing.h (requested); the Run functions of down, god technique and talk
// and the spiral's help text are not written yet.
#include "types.h"
#include "game/common.h"
#include "game/RelMenuItemRing.h"
#include "game/GodState.h"

// Unreferenced file statics (as in AppearanceCCreature).
static u32 sRed = 0xA40025FF;
static u32 sYellow = 0xFFD63FFF;
static u32 sGreen = 0x67CC67FF;
static u8 sUnkC = 1;
static f64 sUnk10 = 3.0;
static f64 sUnk18 = 0.5;
#include "game/ServerPtmf.h"

extern "C" {
void fn_80029A78(int sound, u8 volume, u8 pan, int delay, int fade, s8 force); // plays a sound (main.dol)
void fn_4_A07DC(int a, int b);         // starts the chase (placeholder)
void fn_4_99890(TState<GodSystem>* state, const char* text); // a message on the screen (placeholder)
int fn_4_9E840(int technique);         // a god technique's name (placeholder)
int fn_4_9E6A0(int technique);         // whether it can be used (placeholder)
int fn_4_9E944(int technique, Menu* menu); // uses it (placeholder)
extern int lbl_4_bss_53FAC;            // nonzero: the god view is locked (placeholder)
extern const char* const lbl_4_rodata_2630C[]; // the item labels (placeholder)
extern const char* const lbl_4_rodata_26310[];
extern const char* const lbl_4_rodata_26300[];
extern const char* const lbl_4_rodata_26304[];
extern const char* const lbl_4_rodata_26308[];
extern const char* const lbl_804D96C0[];
extern const char* const lbl_804D96A4[];
}

// A charge sheet (main.dol; placeholder).
struct ChargeSheet {
    u8 unk0[2];
    s16 mCount;
};
extern ChargeSheet gSysMsgSheet;
class MenuStack;
void OpenChargeSheet(int user, MenuStack* stack, ChargeSheet* sheet);

// The menu a ring item runs in (placeholder).
class Menu {
public:
    u8 unk0[4];
    MenuStack* mStack;
};

static inline const char* Label2630C() { return lbl_4_rodata_2630C[0]; }
static inline const char* Label26310() { return lbl_4_rodata_26310[0]; }
static inline const char* Label26300() { return lbl_4_rodata_26300[0]; }
static inline const char* Label26304() { return lbl_4_rodata_26304[0]; }
static inline const char* Label26308() { return lbl_4_rodata_26308[0]; }
static inline const char* LabelD96C0() { return lbl_804D96C0[0]; }
static inline const char* LabelD96A4() { return lbl_804D96A4[0]; }

static inline GodState* Screen(void* user) { return (GodState*)user; }

// Down: into the picked zone's detail view.
class GodCmiRingDown : public MenuItemRing {
public:
    GodCmiRingDown();
    virtual const char* GetLabel(void* user);
    virtual int IsEnabled(void* user);
    virtual int Run(void* user, Menu* menu);
};

// Up: back to the screen before.
class GodCmiRingUp : public MenuItemRing {
public:
    GodCmiRingUp();
    virtual const char* GetLabel(void* user);
    virtual int IsEnabled(void* user);
    virtual int Run(void* user, Menu* menu);
};

// The charge sheet.
class GodCmiRingChargeSheet : public MenuItemRing {
public:
    GodCmiRingChargeSheet();
    virtual const char* GetLabel(void* user);
    virtual int Run(void* user, Menu* menu);
};

// The god techniques (a spiral of GtmiSpiral items).
class GodCmiRingGodTechnique : public MenuItemRing {
public:
    GodCmiRingGodTechnique();
    virtual const char* GetLabel(void* user);
    virtual int IsEnabled(void* user);
    virtual int Run(void* user, Menu* menu);
};

// Talk to everyone.
class GodCmiRingTalk : public MenuItemRing {
public:
    GodCmiRingTalk();
    virtual const char* GetLabel(void* user);
    virtual int Run(void* user, Menu* menu);
};

// Chase (follow a creature).
class GodCmiRingChase : public MenuItemRing {
public:
    GodCmiRingChase();
    virtual const char* GetLabel(void* user);
    virtual int IsEnabled(void* user);
    virtual int Run(void* user, Menu* menu);
};

// An entry of a spiral menu (main.dol; see CMyPlayer_2.cpp).
class MenuItemSpiral {
public:
    MenuItemSpiral() : m0(0) {}

    /* 0x0 */ int m0;

    virtual const char* GetLabel(void* user) const = 0;
    virtual Color GetColor(void* user);
    virtual int IsEnabled(void* user) const;
    virtual int Run(void* user, Menu* menu) const = 0;
    virtual const char* GetHelp(void* user);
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

class FrameText;
static FrameText* sTalkText;

GodCmiRingDown::GodCmiRingDown() {
}

int GodCmiRingDown::IsEnabled(void* user) {
    if (Screen(user)->GetId() == 3) {
        return 0;
    }
    return (bool)(*(void**)((u8*)user + 0x18) != 0);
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
    if (gSysMsgSheet.mCount == 0) {
        fn_4_99890(gActingList.mState, LabelD96A4());
        return 1;
    }
    OpenChargeSheet((int)user, menu ? menu->mStack : (MenuStack*)gActingList.m1BC, &gSysMsgSheet);
    return 0;
}

GodCmiRingGodTechnique::GodCmiRingGodTechnique() : MenuItemRing(0xF00000) {
}

extern "C" s16 fn_4_9E528(); // the god techniques there are (placeholder)

int GodCmiRingGodTechnique::IsEnabled(void* user) {
    if (lbl_4_bss_53FAC == 0 && fn_4_9E528() > 0) {
        return 1;
    }
    return 0;
}

GtmiSpiral::GtmiSpiral() {
}

GodCmiRingTalk::GodCmiRingTalk() : MenuItemRing(0xF) {
    sTalkText = 0;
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

const char* GodCmiRingChase::GetLabel(void* user) {
    return Label2630C();
}

const char* GodCmiRingTalk::GetLabel(void* user) {
    return Label26310();
}

const char* GtmiSpiral::GetLabel(void* user) const {
    return (const char*)fn_4_9E840(m0);
}

Color GtmiSpiral::GetColor(void* user) {
    return Color(0xFF, 0xE6, 0xE6, 0xFF);
}

int GtmiSpiral::IsEnabled(void* user) const {
    return fn_4_9E6A0(m0);
}

int GtmiSpiral::Run(void* user, Menu* menu) const {
    return fn_4_9E944(m0, menu);
}

const char* GodCmiRingGodTechnique::GetLabel(void* user) {
    return Label26300();
}

const char* GodCmiRingChargeSheet::GetLabel(void* user) {
    return LabelD96C0();
}

const char* GodCmiRingUp::GetLabel(void* user) {
    return Label26308();
}

const char* GodCmiRingDown::GetLabel(void* user) {
    return Label26304();
}
