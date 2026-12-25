// The god's game menu (server): a ring of the game items (the settings, the
// world comment, the log, and starting, ending or saving the game by the
// mode), the items themselves and the yes/no questions they ask. The
// settings menu is MIRingGameComment.cpp. Names are placeholders.
// objdiff scores .data low, though the unit links byte-identical: ours
// keeps weak MenuRing/MenuItemRing vtables that the link drops.
#include "types.h"
static const u8 sFrameHidden[1] = {0x40};
#include "game/common.h"
#include "game/SCreature.h"
#include "game/GodState.h"
#include "game/main/Frame.h"
#include "game/main/Menu.h"
#include "game/main/Pad.h"
#include "game/main/Sheet.h"
#include "game/GodGameMenu.h"

#define HANG() while (true) {}

extern "C" {
int sprintf(char* buf, const char* format, ...);
void PlaceRingCaption(void* frame);
void* __ct__16FrameWorldStatusFv(void* mem); // FrameWorldStatus::FrameWorldStatus(), the game menu's panel (a 0x18-byte frame)
u8 KickAccountPlayer(SCreature* c);        // kicks a player (placeholder)
void StartWorldEndCountdown(int a);
void GodShowMessage(GodState* s, const char* text); // shows a message (MenuRing)
}
extern const char* const gMsgAskKick[]; // "Kick %s?"
extern const char* const gMsgCantKickNow[]; // the kick failed
extern int gWorldEndPhase;
extern "C" {
char* strcpy(char* dst, const char* src);
int OpenKtieEditor(int a, int port, void (*change)(void), void (*done)(int result), int b, char* text, int d,
                int e);                     // the software keyboard (main.dol)
const char* GetKtieText(void);              // its text
void CloseKtieEditorForPort(int port);                 // closes it
void Open__11MenuGodKickFssPvPFPvPv_v(int x, int y, void* user, void (*chosen)(void*, SCreature*)); // MenuGodKick::Open, the player list (MenuScroll.cpp)
extern s16 gKtieWindowX; // the keyboard's place
extern s16 gKtieWindowY;
extern u8 gKtieWindowPlaced;
extern const char* const gMsgMenuSave[]; // main.dol's texts
extern const char* const gMsgMenuQuit[];
extern const char* const gMsgMenuFinish[];
extern const char* const gMsgMenuStart[];
extern const char* const gMsgMenuSettings[];
extern const char* const gMsgMenuKick[];
extern const char* const gMsgAskSave[];
}
extern WorldComment gHostedWorld;    // the world record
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
extern SSocketMS gSSocketMS;
extern const PlayerPad gGodPad; // the god's pad (MenuRing.cpp)
extern const char* const gMsgComment[]; // labels and questions (GodTexts)
extern const char* const gMsgCaseBook[];
extern const char* const gMsgHomelandIntroduction[];
extern const char* const gMsgAskCloseHomeland[];
extern const char* const gMsgAskCloseArkAndStart[];
extern const char* const gMsgAskSaveAndEnd[];
extern const char* const gMsgNoCaseBookYet[];

// The god's log (GodChargeSheet.cpp).
class GodChargeSheet : public ChargeSheet {
public:
    virtual const char* GetLine(int i);
    virtual char* GetEntry(int i);
    virtual int GetCapacity();
    virtual void SetTag(int i, u16 tag);
    virtual u16 GetTag(int i);
};
extern GodChargeSheet gGodChargeSheet;
void OpenChargeSheetLeft(int count, MenuStack* stack, ChargeSheet* sheet);
void OpenGameSettings(MenuStack* stack); // MIRingGameComment.cpp

FrameText* gCommentInput;
FrameText* gCommentTitle;
WorldComment gCommentRecord;

static inline GodState* Screen() { return (GodState*)gActingList.mHandler.mState; }
// The menu's stack, read through a call: the yes/no questions then load it
// before building their points.
static inline MenuStack* StackOf(Menu* menu) { return menu->mStack; }
static inline void OnCommentChange();
static inline void OnCommentDone(int result);

// The game items. Their methods are inline: the original emits them (and
// the two keyboard callbacks) after this file's __sinit, in the reverse
// order of the items' construction there.
class MIRingGameComment : public MenuItemRing {
public:
    MIRingGameComment() {
        gCommentTitle = 0;
        gCommentInput = 0;
    }
    virtual const char* GetLabel(void* user) const {
        return gMsgComment[0];
    }
    virtual bool IsEnabled(void* user) {
        SSocketMS* s = &gSSocketMS;
        if (s != 0 && s->IsConnected() && s->Unk10()) {
            return 1;
        }
        return 0;
    }
    virtual int Run(void* user, Menu* menu) const {
        gCommentRecord = gHostedWorld;
        char* text = gCommentRecord.mComment;
        u8 port = gGodPad.mPort;
        OpenKtieEditor(0x32, port, OnCommentChange, OnCommentDone, 0, text, -1, 3);
        gKtieWindowX = 0x44;
        gKtieWindowY = 0xC8;
        gKtieWindowPlaced = 1;
        gCommentTitle = new FrameText(0x44, 0x64, gMsgHomelandIntroduction[0]);
        gCommentInput = new FrameText(0x44, 0x8C, 0x19, 2);
        gCommentInput->SetWrappedText(text, 0x33);
        return 1;
    }
};
class MIRingGameKick : public MenuItemRing {
public:
    MIRingGameKick() : mOn(0) {}
    virtual void Update(void* user, Menu* menu) {
        if ((u8)IsEnabled(user)) {
            PlayerPad pad = *(PlayerPad*)((u8*)gActingList.mHandler.mMenuStack + 0x7C);
            if ((u8)(IsPadUsable(&pad) ? (gPads[pad.mPort].mButtons >> 6) & 1 : 0)) {
                PlaySystemSound(4);
                mOn = !mOn;
            }
        }
    }

    /* 0x8 */ s8 mOn;
};
class MIRingGameConfig : public MIRingGameKick {
public:
    MIRingGameConfig() {}
    virtual const char* GetLabel(void* user) const {
        if (mOn) {
            return gMsgMenuKick[0];
        }
        return gMsgMenuSettings[0];
    }
    virtual int Run(void* user, Menu* menu) const {
        if (mOn) {
            Open__11MenuGodKickFssPvPFPvPv_v(0x3C, 0x8C, user, AskKick);
            return 0;
        }
        OpenGameSettings(menu->mStack);
        return 0;
    }
};
class MIRingGameLog : public MenuItemRing {
public:
    MIRingGameLog() {}
    virtual const char* GetLabel(void* user) const {
        return gMsgCaseBook[0];
    }
    virtual int Run(void* user, Menu* menu) const {
        GodChargeSheet* sheet = &gGodChargeSheet;
        if (sheet->mHead == 0) {
            GodShowMessage(Screen(), gMsgNoCaseBookYet[0]);
            return 3;
        }
        OpenChargeSheetLeft(sheet->mHead, (MenuStack*)gActingList.mHandler.mMenuStack, sheet);
        return 0;
    }
};
class MIRingGameWorldClearLobbyExit : public MenuItemRing {
public:
    MIRingGameWorldClearLobbyExit() {}
    virtual const char* GetLabel(void* user) const {
        return gMsgMenuFinish[0];
    }
    virtual int Run(void* user, Menu* menu) const {
        MenuRingYesNo* m = new MenuRingYesNo(Pt(0x140, 0xF0), user, StackOf(menu), OnRestart, 1, 0, Pt(0, 0),
                                             *(const char* const*)gMsgAskCloseHomeland);
        PlaceRingCaption(m->mFrame);
        return 0;
    }
};
class MIRingGameStart : public MenuItemRing {
public:
    MIRingGameStart() {}
    virtual const char* GetLabel(void* user) const {
        return gMsgMenuStart[0];
    }
    virtual int Run(void* user, Menu* menu) const {
        MenuRingYesNo* m = new MenuRingYesNo(Pt(0x140, 0xF0), user, StackOf(menu), OnStart, 1, 0, Pt(0, 0),
                                             *(const char* const*)gMsgAskCloseArkAndStart);
        PlaceRingCaption(m->mFrame);
        return 0;
    }
};
class MIRingGameExit : public MenuItemRing {
public:
    MIRingGameExit() {}
    virtual const char* GetLabel(void* user) const {
        return gMsgMenuQuit[0];
    }
    virtual int Run(void* user, Menu* menu) const {
        MenuRingYesNo* m = new MenuRingYesNo(Pt(0x140, 0xF0), user, StackOf(menu), OnExit, 1, 0, Pt(0, 0),
                                             *(const char* const*)gMsgAskSaveAndEnd);
        PlaceRingCaption(m->mFrame);
        return 0;
    }
};
class MIRingGameSave : public MenuItemRing {
public:
    MIRingGameSave() {}
    virtual const char* GetLabel(void* user) const {
        return gMsgMenuSave[0];
    }
    virtual bool IsEnabled(void* user) {
        return 1;
    }
    virtual int Run(void* user, Menu* menu) const {
        MenuRingYesNo* m = new MenuRingYesNo(Pt(0x140, 0xF0), user, StackOf(menu), OnSave, 1, 1, Pt(0, 0),
                                             *(const char* const*)gMsgAskSave);
        PlaceRingCaption(m->mFrame);
        return 0;
    }
};


static MenuLayout sLayout = {{0}, 0, 136.0f};

MIRingGameSave gGameSave;
MIRingGameExit gGameExit;
MIRingGameStart gGameStart;
MIRingGameWorldClearLobbyExit gGameLobbyExit;
MIRingGameLog gGameLog;
MIRingGameConfig gGameConfig;
MIRingGameComment gGameComment;
MenuGodGame* gGodGameMenu;
static char sKickQuestion[0x100];

MenuGodGame* OpenGodGameMenu(int mode) {
    if (gGodGameMenu != 0) {
        return gGodGameMenu;
    }
    if (mode == 0) {
        HANG();
    }
    for (int i = 0; i < 8; i++) {
        sLayout.mItems[i] = 0;
    }
    sLayout.mItems[4] = &gGameLog;
    switch (mode) {
    case 2:
        sLayout.mItems[2] = &gGameStart;
        break;
    case 1:
        sLayout.mItems[2] = &gGameExit;
        sLayout.mItems[6] = &gGameSave;
        break;
    case 3:
        sLayout.mItems[2] = &gGameLobbyExit;
        break;
    }
    sLayout.mItems[0] = &gGameConfig;
    sLayout.mItems[1] = &gGameComment;
    gGameConfig.mOn = 0;
    PlaySystemSound(0x14);
    MenuGodGame* m = new MenuGodGame(Pt(0x140, 0xF0), (MenuStack*)gActingList.mHandler.mMenuStack, &sLayout, 4, 1, Pt(0, 0), "");
    gGodGameMenu = m;
    m->mKick = 0;
    return m;
}

MenuGodGame::MenuGodGame(const MenuPoint& center, MenuStack* stack, MenuLayout* layout, int dir, u8 flag,
                         const MenuPoint& offset, const char* caption)
    : MenuRing(center, 0, stack, layout, dir, flag, offset, caption) {
    if (gGodGameMenu != 0) {
        HANG();
    }
    void* mem = Frame::operator new(0x18);
    if (mem != 0) {
        mem = __ct__16FrameWorldStatusFv(mem);
    }
    mPanel = (Frame*)mem;
}

MenuGodGame::~MenuGodGame() {
    gGodGameMenu = 0;
    mKick = 0;
    mPanel->mFlags |= sFrameHidden[0];
}

void MenuGodGame::Update() {
    Menu::Update();
}

int OnSave(void* user, int choice, MenuRingYesNo* menu) {
    switch (choice) {
    case 1:
        gActingList.mHandler.SaveNow();
        gGodGameMenu->Close();
        return 1;
    case 2:
        return 1;
    default:
        return 1;
    }
}

int OnExit(void* user, int choice, MenuRingYesNo* menu) {
    switch (choice) {
    case 1:
        gActingList.mHandler.StartShutdown();
        gGodGameMenu->Close();
        return 1;
    case 2:
        return 1;
    default:
        return 1;
    }
}

int OnRestart(void* user, int choice, MenuRingYesNo* menu) {
    switch (choice) {
    case 1:
        gActingList.mHandler.StartRestart();
        gGodGameMenu->Close();
        return 1;
    case 2:
        return 1;
    default:
        return 1;
    }
}

int OnStart(void* user, int choice, MenuRingYesNo* menu) {
    switch (choice) {
    case 1:
        if (gWorldEndPhase == 3) {
            StartWorldEndCountdown(0);
        }
        gGodGameMenu->Close();
        return 1;
    case 2:
        return 1;
    default:
        return 1;
    }
}

int OnKick(void* user, int choice, MenuRingYesNo* menu);

void AskKick(void* user, SCreature* c) {
    sprintf(sKickQuestion, gMsgAskKick[0], c->GetName());
    gGodGameMenu->mKick = c;
    MenuRingYesNo* m =
        new MenuRingYesNo(Pt(0x140, 0xF0), user, StackOf(gGodGameMenu), OnKick, 1, 0, Pt(0, 0), sKickQuestion);
    PlaceRingCaption(m->mFrame);
}

int OnKick(void* user, int choice, MenuRingYesNo* menu) {
    switch (choice) {
    case 1: {
        SCreature* c = gGodGameMenu->mKick;
        if (c != 0) {
            if (c->mZone != 0 && !c->mAbsentFlags && ((SAccountPlayer*)c)->mClient != 0) {
                if (c->mType == 0x8011) {
                    if (!KickAccountPlayer(c)) {
                        GodShowMessage((GodState*)gActingList.mHandler.mState, gMsgCantKickNow[0]);
                    }
                } else {
                    GodShowMessage((GodState*)gActingList.mHandler.mState, gMsgCantKickNow[0]);
                }
            } else {
                GodShowMessage((GodState*)gActingList.mHandler.mState, gMsgCantKickNow[0]);
            }
        } else {
            GodShowMessage((GodState*)gActingList.mHandler.mState, gMsgCantKickNow[0]);
        }
        gGodGameMenu->Close();
        return 1;
    }
    case 2:
        return 1;
    default:
        return 1;
    }
}

static inline void OnCommentDone(int result) {
    // Declared here: the original addresses it by symbol, not from the
    // .bss base like the other comment globals.
    extern char gGodComment[];
    if (result == 2) {
        strcpy(gGodComment, GetKtieText());
        char* text = gCommentRecord.mComment;
        strcpy(text, gGodComment);
        gHostedWorld = gCommentRecord;
        gSSocketMS.Request201B(0, gGodComment);
    }
    if (gCommentInput != 0) {
        gCommentInput->mFlags |= sFrameHidden[0];
    }
    if (gCommentTitle != 0) {
        gCommentTitle->mFlags |= sFrameHidden[0];
    }
    CloseKtieEditorForPort(gGodPad.mPort);
}

static inline void OnCommentChange() {
    gCommentInput->SetWrappedText(GetKtieText(), 0x33);
}

char gGodComment[0x104]; // the comment being typed
