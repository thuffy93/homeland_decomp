// The god's game menu items (server): editing the world comment on the
// software keyboard, the settings (a switch menu of the host options:
// subtitles, background music, the volume and a fourth flag), kicking a
// player, the log, and the yes/no questions for starting, ending and
// saving the game. The ring itself is MenuGodGame.cpp. Names are
// placeholders.
// NONMATCHING (.text 87%): the original reaches gGodCommentEdit as an
// offset from MenuGodGame's .bss start, and its own sSettings from its own
// .bss start (section-relative), where ours goes through the symbols; the
// yes/no items' MenuRingYesNo arguments are scheduled differently. .data:
// our item vtables come out in the reverse order. The comment buffer
// (gGodComment) is MenuGodGame's: this unit's .bss starts with its own
// common statics, then sSettings (initialized in __sinit).
#include "types.h"
#include "game/common.h"
#include "game/SCreature.h"
#include "game/GodState.h"
#include "game/main/Frame.h"
#include "game/main/Menu.h"
#include "game/main/Pad.h"
#include "game/main/Sheet.h"
#include "game/GodGameMenu.h"

extern "C" {
char* strcpy(char* dst, const char* src);
char* strcat(char* dst, const char* src);
int fn_8001BCF4(int a, int port, void (*change)(void), void (*done)(int result), int b, char* text, int d,
                int e);                     // the software keyboard (main.dol)
const char* fn_8001C28C(void);              // its text
void fn_8001BF98(int port);                 // closes it
void fn_80012418(void* frame);
void fn_80028DB4(int volume);               // sets the music volume
void fn_80029D50(int sound);                // stops a sound
void fn_80029A78(int sound, int volume, int pan, int a, int b, int c);
void fn_8001B56C(int value, char* out);     // a number's text
void fn_4_99890(GodState* s, const char* text); // shows a message (MenuRing)
void fn_4_A4438(int x, int y, void* user, void (*chosen)(void*, SCreature*)); // the player list (MenuScroll.cpp)
extern s16 lbl_804D58A8; // the keyboard's place
extern s16 lbl_804D58AA;
extern u8 lbl_804D7639;
extern s32 lbl_804D7B70; // the music volume (0..127)
extern s8 lbl_804D6DFB;  // the host options
extern s8 lbl_804D6DFC;
extern s8 lbl_804D6DFD;
extern s8 lbl_804D6DFF;
}
extern char gGodComment[]; // the comment typed (MenuGodGame)
#define sComment gGodComment
extern WorldComment lbl_8017C690;    // the world record
// The master-server socket (SSocketMS.h, which pulls in RelFrame.h; only
// these here).
class SSocketMS {
public:
    u8 unk0[0x14];
    virtual ~SSocketMS();
    virtual void Update();
    virtual bool Unk10();
    virtual bool IsConnected();
    void Request201B(void* ctx, const char* text);
};
extern SSocketMS lbl_4_bss_54548;
extern const u8 lbl_4_rodata_29E70[]; // the god's pad port
extern const char* const lbl_4_rodata_26314[]; // labels and questions (unk_094DC4)
extern const char* const lbl_4_rodata_262FC[];
extern const char* const lbl_4_rodata_262F8[];
extern const char* const lbl_4_rodata_262F0[];
extern const char* const lbl_4_rodata_262F4[];
extern const char* const lbl_4_rodata_262EC[];
extern const char* const lbl_4_rodata_26330[];
extern const char* const lbl_4_rodata_263C0[];
extern const char* const lbl_4_rodata_263C4[];
extern const char* const lbl_4_rodata_263C8[];
extern const char* const lbl_4_rodata_263CC[];
extern "C" {
extern const char* const lbl_804D96AC[]; // main.dol's texts
extern const char* const lbl_804D96B0[];
extern const char* const lbl_804D96B4[];
extern const char* const lbl_804D96B8[];
extern const char* const lbl_804D96C4[];
extern const char* const lbl_804D96C8[];
extern const char* const lbl_804D96CC[];
extern const char* const lbl_804D95B8[];
extern const char* const lbl_804D95BC[];
extern const char* const lbl_804D95C0[];
extern const char* const lbl_804D95C4[];
extern const char* const lbl_804D95C8[];
extern const char* const lbl_804D95CC[];
extern const char* const lbl_804D95D0[];
extern const char* const lbl_804D95D4[];
extern const char* const lbl_804D95D8[];
}

// The god's log (GodChargeSheet.cpp).
class GodChargeSheet : public ChargeSheet {
public:
    virtual const char* GetLine(int i);
    virtual char* GetEntry(int i);
    virtual int GetCapacity();
    virtual void SetTag(int i, int tag);
    virtual u16 GetTag(int i);
};
extern GodChargeSheet gGodChargeSheet;
void OpenChargeSheetLeft(int count, MenuStack* stack, ChargeSheet* sheet);

// The account ID frame (FrameAccountID.cpp).
class FrameAccountID : public Frame {
public:
    FrameAccountID();
    virtual ~FrameAccountID();
    virtual void Update();
    virtual void Draw();
};

// A message menu (main.dol MenuText; RelMenu.h has it, which can't be
// included here).
class MenuText : public Menu {
public:
    typedef int (*Callback)(void* user, int result);
    MenuText(const MenuPoint& pos, void* user, MenuStack* stack, Callback callback, s16 delay);
    static MenuPoint Place(MenuPoint pos, const char* text, int fontSize);
    static int TextHeight(const char* text, int fontSize);
    static int TextWidth(const char* text, int fontSize);

    /* 0x10 */ char mText[0xB8];
    u8 unkC8[0xE0 - 0xC8];
};

static void SwitchSetting(MenuSwitch* menu, void* user, int sel, u32 dir);
static void DrawSetting(MenuSwitch* menu, void* user, int index, const MenuPoint& pos);
static int ConfirmSettings(MenuSwitch* menu, void* user, int sel);
static int CancelSettings(MenuSwitch* menu, void* user);
static void OnSettingsClosed(MenuSwitch* menu);

static const MenuSwitch::Desc sSettingsDesc = {
    {4, 0x14, 0x114, 0x6C, 4, 1},
    SwitchSetting,
    DrawSetting,
    ConfirmSettings,
    CancelSettings,
};
static const u8 sFrameHidden[1] = {0x40};

static inline GodState* Screen() { return (GodState*)gActingList.mState; }

static void OnCommentChange();
static void OnCommentDone(int result);

const char* MIRingGameComment::GetLabel(void* user) {
    return lbl_4_rodata_26314[0];
}

int MIRingGameComment::IsEnabled(void* user) {
    SSocketMS* s = &lbl_4_bss_54548;
    if (s != 0 && s->IsConnected() && s->Unk10()) {
        return 1;
    }
    return 0;
}

int MIRingGameComment::Run(void* user, Menu* menu) {
    gGodCommentEdit.mComment = lbl_8017C690;
    char* text = gGodCommentEdit.mComment.mComment;
    fn_8001BCF4(0x32, lbl_4_rodata_29E70[0], OnCommentChange, OnCommentDone, 0, text, -1, 3);
    lbl_804D58A8 = 0x44;
    lbl_804D58AA = 0xC8;
    lbl_804D7639 = 1;
    gGodCommentEdit.mTitle = new FrameText(0x44, 0x64, lbl_4_rodata_262F8[0]);
    gGodCommentEdit.mInput = new FrameText(0x44, 0x8C, 0x19, 2);
    gGodCommentEdit.mInput->SetWrappedText(text, 0x33);
    return 1;
}

#pragma push
#pragma opt_dead_assignments off
static void OnCommentDone(int result) {
    if (result == 2) {
        strcpy(sComment, fn_8001C28C());
        char* text = gGodCommentEdit.mComment.mComment;
        strcpy(text, sComment);
        lbl_8017C690 = gGodCommentEdit.mComment;
        lbl_4_bss_54548.Request201B(0, sComment);
    }
    if (gGodCommentEdit.mInput != 0) {
        gGodCommentEdit.mInput->mFlags |= sFrameHidden[0];
    }
    if (gGodCommentEdit.mTitle != 0) {
        gGodCommentEdit.mTitle->mFlags |= sFrameHidden[0];
    }
    fn_8001BF98(lbl_4_rodata_29E70[0]);
}
#pragma pop

static void OnCommentChange() {
    gGodCommentEdit.mInput->SetWrappedText(fn_8001C28C(), 0x33);
}

const char* MIRingGameConfig::GetLabel(void* user) {
    if (mOn) {
        return lbl_804D96C8[0];
    }
    return lbl_804D96C4[0];
}

void OpenGameSettings(MenuStack* stack);

int MIRingGameConfig::Run(void* user, Menu* menu) {
    if (mOn) {
        fn_4_A4438(0x3C, 0x8C, user, AskKick);
        return 0;
    }
    OpenGameSettings(menu->mStack);
    return 0;
}

void MIRingGameKick::Update(void* user, Menu* menu) {
    if ((u8)IsEnabled(user)) {
        PlayerPad pad = *(PlayerPad*)((u8*)gActingList.m1BC + 0x7C);
        if ((u8)(fn_80022DE0(&pad) ? (lbl_8030A138[pad.mPort].mButtons >> 6) & 1 : 0)) {
            fn_80029D18(4);
            mOn = !mOn;
        }
    }
}

const char* MIRingGameLog::GetLabel(void* user) {
    return lbl_4_rodata_262FC[0];
}

#pragma push
#pragma opt_common_subs off
int MIRingGameLog::Run(void* user, Menu* menu) {
    ChargeSheet* sheet = &gGodChargeSheet;
    if (sheet->mHead == 0) {
        fn_4_99890(Screen(), lbl_4_rodata_26330[0]);
        return 3;
    }
    OpenChargeSheetLeft(sheet->mHead, (MenuStack*)gActingList.m1BC, sheet);
    return 0;
}
#pragma pop

const char* MIRingGameWorldClearLobbyExit::GetLabel(void* user) {
    return lbl_804D96B4[0];
}

int MIRingGameWorldClearLobbyExit::Run(void* user, Menu* menu) {
    MenuRingYesNo* m = new MenuRingYesNo(Pt(0x140, 0xF0), user, menu->mStack, OnRestart, 1, 0, Pt(0, 0),
                                         *(const char* const*)lbl_4_rodata_262F0);
    fn_80012418(m->mFrame);
    return 0;
}

const char* MIRingGameStart::GetLabel(void* user) {
    return lbl_804D96B8[0];
}

int MIRingGameStart::Run(void* user, Menu* menu) {
    MenuRingYesNo* m = new MenuRingYesNo(Pt(0x140, 0xF0), user, menu->mStack, OnStart, 1, 0, Pt(0, 0),
                                         *(const char* const*)lbl_4_rodata_262F4);
    fn_80012418(m->mFrame);
    return 0;
}

const char* MIRingGameExit::GetLabel(void* user) {
    return lbl_804D96B0[0];
}

int MIRingGameExit::Run(void* user, Menu* menu) {
    MenuRingYesNo* m = new MenuRingYesNo(Pt(0x140, 0xF0), user, menu->mStack, OnExit, 1, 0, Pt(0, 0),
                                         *(const char* const*)lbl_4_rodata_262EC);
    fn_80012418(m->mFrame);
    return 0;
}

const char* MIRingGameSave::GetLabel(void* user) {
    return lbl_804D96AC[0];
}

int MIRingGameSave::IsEnabled(void* user) {
    return 1;
}

int MIRingGameSave::Run(void* user, Menu* menu) {
    MenuRingYesNo* m = new MenuRingYesNo(Pt(0x140, 0xF0), user, menu->mStack, OnSave, 1, 1, Pt(0, 0),
                                         *(const char* const*)lbl_804D96CC);
    fn_80012418(m->mFrame);
    return 0;
}

// The settings being edited.
struct GameSettingsEdit {
    GameSettingsEdit() {
        Pt pos(0xB9, 0xAA);
        Pt notice(0x140, 0xA0);
        *(u32*)&mPos = *(u32*)&pos;
        *(u32*)&mNoticePos = *(u32*)&notice;
    }
    /* 0x00 */ MenuPoint mPos;
    /* 0x04 */ MenuPoint mNoticePos;
    /* 0x08 */ FrameAccountID* mAccount;
    /* 0x0C */ int mOldVolume;
    /* 0x10 */ int mVolume; // 0..100
    /* 0x14 */ s8 mOldMusic;
    /* 0x15 */ s8 mMusic;
    /* 0x16 */ s8 mFlag3;
    /* 0x17 */ s8 mSubtitles;
};
static GameSettingsEdit sSettings;


void OpenGameSettings(MenuStack* stack) {
    static u8 sSettingsEnabled[4] = {1, 1, 1, 1};
    int volume = (lbl_804D7B70 * 100 + 99) / 127;
    sSettings.mSubtitles = lbl_804D6DFF != 0;
    sSettings.mOldMusic = lbl_804D6DFB != 0;
    sSettings.mMusic = lbl_804D6DFB != 0;
    sSettings.mOldVolume = volume;
    sSettings.mVolume = volume;
    sSettings.mFlag3 = lbl_804D6DFD != 0;
    new MenuSwitch(sSettings.mPos, 0, stack, &sSettingsDesc, OnSettingsClosed, sSettingsEnabled);
    sSettings.mAccount = new FrameAccountID();
}

static void DrawSetting(MenuSwitch* menu, void* user, int index, const MenuPoint& pos) {
    GameSettingsEdit* s = &sSettings;
    menu->BeginText();
    switch (index) {
    case 0:
        fn_8002DF28(pos.x, pos.y, 0, lbl_4_rodata_263C0[0]);
        fn_8002DF28(pos.x + 0x82, pos.y, 0, s->mSubtitles ? lbl_804D95D0[0] : lbl_804D95D4[0]);
        break;
    case 1:
        fn_8002DF28(pos.x, pos.y, 0, lbl_4_rodata_263C4[0]);
        fn_8002DF28(pos.x + 0x82, pos.y, 0, s->mMusic ? lbl_804D95C4[0] : lbl_804D95C8[0]);
        break;
    case 2: {
        fn_8002DF28(pos.x, pos.y, 0, lbl_4_rodata_263C8[0]);
        char text[0x90];
        strcpy(text, s->mVolume >= 5 ? lbl_804D95BC[0] : lbl_804D95B8[0]);
        if (s->mVolume < 10) {
            strcat(text, lbl_804D95B8[0]);
            fn_8001B56C(s->mVolume, text + 4);
        } else {
            strcat(text, lbl_804D95D8[0]);
            fn_8001B56C(s->mVolume, text + 4);
        }
        strcat(text, s->mVolume <= 0x5F ? lbl_804D95C0[0] : lbl_804D95B8[0]);
        fn_8002DF28(pos.x + 0x82, pos.y, 0, text);
        break;
    }
    case 3:
        fn_8002DF28(pos.x, pos.y, 0, lbl_4_rodata_263CC[0]);
        fn_8002DF28(pos.x + 0x82, pos.y, 0, s->mFlag3 ? lbl_804D95C4[0] : lbl_804D95C8[0]);
        break;
    }
}

static void SwitchSetting(MenuSwitch* menu, void* user, int sel, u32 dir) {
    GameSettingsEdit* s = &sSettings;
    switch (sel) {
    case 0:
        switch (dir) {
        case 1:
        case 2:
            if (!s->mSubtitles) {
                s->mSubtitles = 1;
                fn_80029D18(4);
            }
            break;
        case 3:
        case 4:
            if (s->mSubtitles) {
                s->mSubtitles = 0;
                fn_80029D18(4);
            }
            break;
        }
        break;
    case 1:
        switch (dir) {
        case 1:
        case 2:
            if (!s->mMusic) {
                s->mMusic = 1;
                fn_80029D50(0x21C);
                fn_80029A78(0x21C, 100, 0x40, 0, 0, 0);
            }
            break;
        case 3:
        case 4:
            if ((u8)s->mMusic == 1) {
                s->mMusic = 0;
                fn_80029D50(0x21C);
            }
            break;
        }
        break;
    case 2:
        switch (dir) {
        case 1:
        case 2:
            if (s->mVolume <= 0x5F) {
                s->mVolume += 5;
                fn_80028DB4(s->mVolume);
                fn_80029D18(4);
            }
            break;
        case 3:
        case 4:
            if (s->mVolume >= 5) {
                s->mVolume -= 5;
                fn_80028DB4(s->mVolume);
                fn_80029D18(4);
            }
            break;
        }
        break;
    case 3:
        switch (dir) {
        case 1:
        case 2:
            if (!s->mFlag3) {
                s->mFlag3 = 1;
                fn_80029D18(4);
            }
            break;
        case 3:
        case 4:
            if ((u8)s->mFlag3 == 1) {
                s->mFlag3 = 0;
                fn_80029D18(4);
            }
            break;
        }
        break;
    }
}

static int ConfirmSettings(MenuSwitch* menu, void* user, int sel) {
    GameSettingsEdit* s = &sSettings;
    s->mAccount->mFlags |= sFrameHidden[0];
    lbl_804D6DFF = s->mSubtitles != 0;
    lbl_804D6DFB = s->mMusic != 0;
    lbl_804D6DFC = s->mVolume;
    lbl_804D6DFD = s->mFlag3 != 0;
    MenuPoint pos = MenuText::Place(s->mNoticePos, lbl_804D95CC[0], 0x14);
    MenuText* t = new MenuText(pos, 0, menu->mStack, 0, 0);
    strcpy(t->mText, lbl_804D95CC[0]);
    int h = MenuText::TextHeight(t->mText, *(u16*)((u8*)t->mFrame + 0x32));
    int w = MenuText::TextWidth(t->mText, *(u16*)((u8*)t->mFrame + 0x32));
    t->mFrame->SetSize(w, h);
    return 1;
}

#pragma push
#pragma opt_propagation off
static int CancelSettings(MenuSwitch* menu, void* user) {
    GameSettingsEdit* s = &sSettings;
    s->mAccount->mFlags |= sFrameHidden[0];
    fn_80028DB4(s->mOldVolume);
    if (s->mOldMusic != s->mMusic) {
        if (s->mOldMusic) {
            fn_80029D50(0x21C);
            fn_80029A78(0x21C, 100, 0x40, 0, 0, 0);
        } else {
            fn_80029D50(0x21C);
        }
    }
    return 1;
}
#pragma pop

#pragma push
#pragma optimization_level 1
static void OnSettingsClosed(MenuSwitch* menu) {
    FrameAccountID* f = sSettings.mAccount;
    if (!(f->mFlags & 0x40)) {
        f->mFlags |= sFrameHidden[0];
    }
}
#pragma pop

static u8 sSettingsPlace; // unused
