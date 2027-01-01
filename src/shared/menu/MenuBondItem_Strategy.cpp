// The bond item menu (alone and client): the items a target creature can
// be bonded with, as the host sends them (sorted by name). Choosing one
// opens the bond sub-menu, whose choice talks to the target, uses the item
// on it, or asks to bond it (a yes/no ring, then message 0x122).
//
// This unit sees the player-state classes through its own view (not
// StateCCP.h): TState<CControllablePlayer> and ActionStateCCP each have a
// key function declared out of line, so the inlined StateCCPWaitTalk
// constructor references their vtables without emitting weak copies and
// type info here, as in the original .data.
#include "game/TState.h"

class CControllablePlayer;

template <>
class TState<CControllablePlayer> {
public:
    virtual void Update(CControllablePlayer* owner);
    virtual void Enter(CControllablePlayer* owner);
    virtual void Exit(CControllablePlayer* owner);
};

#include "game/RelMenu.h"
#include "game/CCreature.h"

// The local player (StateCCP.h has the full class); only its ID is read.
class CControllablePlayer : public CCreature {}; // really a CPlayer

class ActionStateCCP : public TState<CControllablePlayer> {
public:
    virtual int GetId(); // CControllablePlayer.cpp
};

void* operator new(u32 size, CControllablePlayer* owner);
void ChangeState(CControllablePlayer* owner, ActionStateCCP* state);

class FrameText;

// The talk state (StateCCPWaitTalk.cpp; StateCCP.h has the full class).
class StateCCPWaitTalk : public ActionStateCCP {
public:
    StateCCPWaitTalk(u16 target) {
        sA = target;
        sFrame = 0;
        sC = 0;
        mNoEntry = 0;
    }
    virtual void Update(CControllablePlayer* owner);
    virtual void Enter(CControllablePlayer* owner);
    virtual void Exit(CControllablePlayer* owner);
    virtual int GetId();

    static u16 sA;
    static u16 sB;
    static FrameText* sFrame;
    static int sC;

    /* 0x4 */ s8 mNoEntry;
};
#include "game/NetMsg.h"
#include "game/main/Pad.h"
#include "game/main/mpsStream.h"

extern "C" {
int sprintf(char* s, const char* format, ...);
unsigned long strlen(const char* s);
int strcmp(const char* a, const char* b);
void* memset(void* p, int c, unsigned long n);
void* memcpy(void* dst, const void* src, unsigned long n);
int PrintfFontText(s16 x, s16 y, int color, const char* format, ...);
void GXSetChanMatColor(int chan, TextColor color);
void Setup2DTexturedTinted();
void BeginTexQuadsColored(int a, int b, TextColor color);
void EmitTexQuadS16(u8* texture, s16 x0, s16 y0, s16 x1, s16 y1, int flags); // a textured box (main.dol)
void EndPrims2D();
void StreamReadRaw(mpsStream* stream, char* out, int size); // reads a string (main.dol)
void PlaceRingCaption(MenuFrame* frame); // (main.dol)
extern TextColor gItemTextColor;      // item colour
extern TextColor gItemTextColorDim;      // greyed-out item colour
extern TextColor gUnfocusedWindowColor;      // mark colour, unfocused
extern TextColor gFocusedWindowColor;      // mark colour, focused
extern u8 kRectFaceSmiling[];           // the "bonded" mark
extern u8 kRectFaceSleeping[];           // the "not bonded" mark
}
// Messages (placeholder names).
extern const char* const gMsgBondNone;
extern const char* const gMsgBondLoading;
extern const char* const gMsgBondHeader;
extern const char* const gMsgBondConfirm;

class MenuRingYesNo;
typedef int (*MenuRingYesNoCallback)(void* user, int choice, MenuRingYesNo* menu);
class MenuRingYesNo : public Menu {
public:
    MenuRingYesNo(const MenuPoint& center, void* user, MenuStack* stack, MenuRingYesNoCallback callback, u8 flag,
                  u8 swap, const MenuPoint& offset, const char* caption);

    /* 0x10 */ MenuRingYesNoCallback mCallback;
};

// CMyPlayer_2 defines it (a CMyPlayer); only the member matters here.
class CBondPlayer {
public:
    void UseBondItem(CControllablePlayer* player, CCreature* target, u16 item); // CMyPlayer_2 (placeholder)
};

class MenuBondItem;

// The most items listed (as many as players in the world).
#ifdef MODULE_ALONE
#define kMaxBondEntries 18
#else
#define kMaxBondEntries 35
#endif

// An item the host listed.
struct BondEntry {
    /* 0x00 */ char mName[0xE];
    /* 0x0E */ u16 mId;
    /* 0x10 */ s8 mBonded;
};


class MenuBondItem : public Menu {
public:
    class Strategy : public MenuStrategy {
    public:
        typedef int (*ConfirmHandler)(CControllablePlayer* player, MenuBondItem* menu);
    
        Strategy(MenuBondItem* menu, CControllablePlayer* player, CCreature* target,
                             ConfirmHandler onConfirm);
        virtual int Input(int sel, PlayerPad* pad);
        virtual void DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const;
        void Receive(mpsStream* stream);
        void Sort();
        BondEntry* Selected() { return &mEntries[mResult]; }
    
        /* 0x008 */ MenuBondItem* mMenu;
        /* 0x00C */ CCreature* mTarget;
        /* 0x010 */ ConfirmHandler mOnConfirm;
        /* 0x014 */ CControllablePlayer* mPlayer;
        /* 0x018 */ s8 mLoaded;
        /* 0x01A */ BondEntry mEntries[kMaxBondEntries];
        /* 0x290 */ int mCount; // alone: 0x160
    };

    typedef void (*CloseHandler)(CControllablePlayer* player, MenuBondItem* menu);

    MenuBondItem(const MenuPoint& pos, CControllablePlayer* player, MenuStack* stack, CCreature* target,
                 Strategy::ConfirmHandler onConfirm, CloseHandler onClose);
    virtual ~MenuBondItem();
    virtual int GetResult() { return mStrategy.mResult; }

    /* 0x010 */ Strategy mStrategy;
    /* 0x2A4 */ CloseHandler mOnClose; // alone: 0x174
};

MenuBondItem::MenuBondItem(const MenuPoint& pos, CControllablePlayer* player, MenuStack* stack, CCreature* target,
                           Strategy::ConfirmHandler onConfirm, CloseHandler onClose)
    : Menu(stack), mStrategy(this, player, target, onConfirm) {
    MenuGrid grid = {13, 0x14, 0x114, 0x124, 12, 1};
    mFrame = new MenuFrameScroll(pos, &grid, this, &mStrategy);
    Show();
    mOnClose = onClose;
    u16 targetId = target->mId;
    u16 playerId = player->mId;
    if (NetMsgBegin(0x121)) {
        NetMsgWriteU16(playerId);
        NetMsgWriteU16(targetId);
        NetMsgEnd();
    }
}

MenuBondItem::~MenuBondItem() {
    if (mOnClose) {
        mOnClose(mStrategy.mPlayer, this);
    }
}

MenuBondItem::Strategy::Strategy(MenuBondItem* menu, CControllablePlayer* player, CCreature* target,
                                           ConfirmHandler onConfirm) {
    mTarget = target;
    mMenu = menu;
    mPlayer = player;
    mOnConfirm = onConfirm;
    mCount = 0;
    mLoaded = 0;
    for (u32 i = 0; i < kMaxBondEntries; i++) {
        memset(&mEntries[i], 0, sizeof(BondEntry));
    }
}

int MenuBondItem::Strategy::Input(int sel, PlayerPad* pad) {
    ((MenuFrameRowCol*)mMenu->mFrame)->SetCount(mCount + 1);
    if (PadConfirmHeld(pad)) {
        if (mCount != 0) {
            mResult = sel - 1;
            PlaySystemSound(0x10);
            if (mOnConfirm) {
                return mOnConfirm(mPlayer, mMenu);
            }
            return 1;
        }
    } else if (PadCancelHeld(pad)) {
        PlaySystemSound(3);
        mResult = -1;
        return 1;
    }
    return 0;
}

static inline void SetColor(const TextColor& color) {
    GXSetChanMatColor(4, color);
}

void MenuBondItem::Strategy::DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const {
    if (mCount == 0) {
        if (mLoaded) {
            PrintfFontText(pos.x, pos.y, 0, gMsgBondNone);
        } else {
            PrintfFontText(pos.x, pos.y, 0, gMsgBondLoading);
        }
        return;
    }
    if (index == 0) {
        PrintfFontText(pos.x, pos.y, 0, gMsgBondHeader);
        return;
    }
    SetColor((frame->mFrameFlags & 1) ? gItemTextColor : gItemTextColorDim);
    int i = index - 1;
    PrintfFontText(pos.x, pos.y, 0, mEntries[i].mName);
    Setup2DTexturedTinted();
    BeginTexQuadsColored(1, 3, (frame->mFrameFlags & 1) ? gFocusedWindowColor : gUnfocusedWindowColor);
    int right = frame->mRight;
    EmitTexQuadS16(mEntries[i].mBonded ? kRectFaceSmiling : kRectFaceSleeping, right - 0x38, pos.y - 2, right - 0x20, pos.y + 0x16, 0);
    EndPrims2D();
}

void MenuBondItem::Strategy::Receive(mpsStream* stream) {
    u16 id;
    mCount = 0;
    stream->ReadU16(&id);
    while (true) {
        stream->ReadU16(&id);
        if (id == 0xFFFF) {
            break;
        }
        BondEntry* entry = &mEntries[mCount];
        entry->mId = id;
        StreamReadRaw(stream, entry->mName, 0xD);
        stream->ReadS8(&entry->mBonded);
        mCount++;
        if ((u32)mCount > kMaxBondEntries) {
            while (true) {
            }
        }
    }
    Sort();
    mLoaded = 1;
}

void MenuBondItem::Strategy::Sort() {
    for (int i = 0; i < mCount; i++) {
        for (int j = 1; j < mCount; j++) {
            if (strcmp(mEntries[i].mName, mEntries[j].mName) > 0) {
                BondEntry tmp;
                memcpy(&tmp, &mEntries[i], sizeof(BondEntry));
                memcpy(&mEntries[i], &mEntries[j], sizeof(BondEntry));
                memcpy(&mEntries[j], &tmp, sizeof(BondEntry));
            }
        }
    }
}

static int OnBondConfirm(void* user, int choice, MenuRingYesNo* menu);

int OnBondSubChoice(void* bond, int choice) {
    MenuBondItem* menu = (MenuBondItem*)bond;
    switch (choice) {
    case 0: {
        StateCCPWaitTalk* state = new (menu->mStrategy.mPlayer) StateCCPWaitTalk(menu->mStrategy.mTarget->mId);
        ChangeState(menu->mStrategy.mPlayer, state);
        StateCCPWaitTalk::sB = menu->mStrategy.mEntries[menu->mStrategy.mResult].mId;
        break;
    }
    case 1:
        ((CBondPlayer*)menu->mStrategy.mPlayer)
            ->UseBondItem(menu->mStrategy.mPlayer, menu->mStrategy.mTarget,
                          menu->mStrategy.mEntries[menu->mStrategy.mResult].mId);
        break;
    case 2: {
        static MenuPoint sCenter(0x140, 0xA0);
        static MenuPoint sOffset(0, 0);
        char text[0x64];
        sprintf(text, gMsgBondConfirm, menu->mStrategy.Selected()->mName);
        if (strlen(text) >= 0x64) {
            while (true) {
            }
        }
        MenuRingYesNo* ring =
            new MenuRingYesNo(sCenter, menu, menu->mStack, OnBondConfirm, 1, 0, sOffset, text);
        PlaceRingCaption(ring->mFrame);
        return 0;
    }
    }
    return 3;
}

static int OnBondConfirm(void* user, int choice, MenuRingYesNo* ring) {
    MenuBondItem* menu = (MenuBondItem*)user;
    if (choice == 1) {
        // The item is read last; the target id goes through a 16-bit mask.
        u16 item;
        u16 target = menu->mStrategy.mTarget->mId & 0xFFFF;
        u16 player = menu->mStrategy.mPlayer->mId;
        item = menu->mStrategy.mEntries[menu->mStrategy.mResult].mId;
        if (NetMsgBegin(0x122)) {
            NetMsgWriteU16(player);
            NetMsgWriteU16(target);
            NetMsgWriteU16(item);
            NetMsgEnd();
        }
        return 3;
    }
    return 1;
}
