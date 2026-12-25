// The world filter menu (client): the conditions for listing worlds (the
// region, a range, the name, and four more fixed choices), each row with a
// help caption. Choosing a row opens its choices (a world list, a fixed
// list, or text entry for the name); "OK" applies the filter and "back"
// asks whether to reset it.
#include "game/RelMenu.h"
#include "game/main/Pad.h"
#include "game/common.h"

extern "C" {
int sprintf(char* s, const char* format, ...);
unsigned long strlen(const char* s);
char* strcpy(char* dst, const char* src);
int PrintfFontText(s16 x, s16 y, int color, const char* format, ...);
void GXSetChanMatColor(int chan, TextColor color);
int LoginVersionByte(); // the default region (main.dol)
void OpenKtieEditor(int kind, int port, void (*onChange)(), void (*onDone)(int result), int a, char* text, int c,
                 int d);       // start text entry (main.dol)
void CloseKtieEditorForPort(int port);    // end text entry (main.dol)
const char* GetKtieText();     // the text entered so far (main.dol)
extern s16 gKtieWindowX;       // text entry window position (main.dol)
extern s16 gKtieWindowY;
extern u8 gKtieWindowPlaced;
extern TextColor gItemTextColor; // item colour
extern TextColor gItemTextColorDim; // greyed-out item colour
int FindWorldGroup(int world);         // the world's group (placeholder)
unsigned long WorldGroupWorldCount(int group); // the worlds in a group (WorldGroups.cpp)
const char* GetWorldName(int world); // the world's name (placeholder)
const char* GetWorldGroupName(int group); // the group's name (placeholder)
void OpenWorldPicker(const MenuPoint& pos, void* user, MenuStack* stack, void (*onPick)(void* user, int world),
               int a); // opens the world list (placeholder)
}

// Unreferenced file statics (as in MotionStateCCPhRevealForce).
static u32 sRed = 0xA40025FF;
static u32 sYellow = 0xFFD63FFF;
static u32 sGreen = 0x67CC67FF;
static u8 sUnkC = 1;
static f64 sUnk10 = 3.0;
static f64 sUnk18 = 0.5;

// The rows' labels and help texts.
static const char* sRowLabels[10] = {
    "\x82\xBF\x82\xA2\x82\xAB\x81" "F", "\x82\xCD\x82\xF1\x82\xA2\x81" "F", "\x82\xC8\x82\xDC\x82\xA6\x81" "F", "\x82\xB3\x82\xF1\x82\xA9\x82\xB5\x82\xE1\x81" "F", "\x82\xAF\x82\xA2\x82\xA9\x81" "F",
    "\x82\xA0\x82\xA2\x82\xB1\x82\xC6\x82\xCE\x81" "F", "\x82\xE4\x82\xA4\x82\xB9\x82\xF1\x82\xC7\x81" "F", " ", "\x82\xB1\x82\xEA\x82\xC5\x82n\x82j", "\x82\xE0\x82\xC7\x82\xE9",
};
static const char* sHelp[10] = {
    "\x83z\x81[\x83\x80\x83\x89\x83\x93\x83h\x82\xF0\x82\xB3\x82\xAA\x82\xB7 \x82\xC4\x82\xAA\x82\xA9\x82\xE8\x82\xC9\x82\xC8\x82\xE9 \x83Q\x81[\x83\x80\x83L\x83\x85\x81[\x83u\x82\xCC\x82\xCE\x82\xB5\x82\xE5\x81" "B\x0A\x82\xB1\x82\xCC\x82\xBF\x82\xA2\x82\xAB\x82\xF0 \x82\xBF\x82\xE3\x82\xA4\x82\xB5\x82\xF1\x82\xC9 \x82\xB3\x82\xAA\x82\xB5\x82\xDC\x82\xB7\x81" "B", "\x82\xBF\x82\xA2\x82\xAB\x82\xA9\x82\xE7 \x82\xC7\x82\xCC\x82\xAD\x82\xE7\x82\xA2\x82\xC6\x82\xA8\x82\xAD\x82\xDC\x82\xC5 \x82\xB3\x82\xAA\x82\xB7\x82\xA9\x82\xF0 \x82\xAB\x82\xDF\x82\xDC\x82\xB7\x81" "B", "\x82\xA9\x82\xDD\x82\xB3\x82\xDC\x83v\x83\x8C\x83" "C\x83\x84\x81[\x82\xCC \x82\xC8\x82\xDC\x82\xA6\x82\xC9\x82\xD3\x82\xAD\x82\xDC\x82\xEA\x82\xE9 \x82\xE0\x82\xB6\x82\xC5 \x82\xB3\x82\xAA\x82\xB5\x82\xDC\x82\xB7\x81" "B", "\x82\xDA\x82\xA4\x82\xAF\x82\xF1\x82\xC9\x82\xB3\x82\xF1\x82\xA9\x82\xB5\x82\xC4\x82\xA2\x82\xE9 \x83v\x83\x8C\x83" "C\x83\x84\x81[\x82\xCC\x82\xA9\x82\xB8\x82\xC5 \x82\xB3\x82\xAA\x82\xB5\x82\xDC\x82\xB7\x81" "B", "\x83z\x81[\x83\x80\x83\x89\x83\x93\x83h\x82\xC5\x82\xCC \x82\xDA\x82\xA4\x82\xAF\x82\xF1\x82\xAA \x82\xCD\x82\xB6\x82\xDC\x82\xC1\x82\xC4\x82\xA9\x82\xE7\x0A\x82\xC7\x82\xCC\x82\xAD\x82\xE7\x82\xA2\x82\xB6\x82\xA9\x82\xF1\x82\xAA \x82\xBD\x82\xC1\x82\xC4\x82\xA2\x82\xE9\x82\xA9\x82\xC5 \x82\xB3\x82\xAA\x82\xB5\x82\xDC\x82\xB7\x81" "B",
    "\x82\xA0\x82\xA2\x82\xB1\x82\xC6\x82\xCE\x82\xF0 \x82\xB5\x82\xC1\x82\xC4\x82\xA2\x82\xE9\x82\xD0\x82\xC6\x82\xBE\x82\xAF\x82\xAA\x0A\x82\xB3\x82\xF1\x82\xA9\x82\xC5\x82\xAB\x82\xE9\x82\xE6\x82\xA4\x82\xC9\x82\xB5\x82\xC4\x82\xA2\x82\xE9\x82\xA9 \x82\xC7\x82\xA4\x82\xA9\x82\xC5 \x82\xB3\x82\xAA\x82\xB5\x82\xDC\x82\xB7\x81" "B", "\x82\xC4\x82\xAA\x82\xA9\x82\xE8\x82\xF0\x82\xE0\x82\xC6\x82\xC9\x82\xB3\x82\xAA\x82\xB5\x82\xC4 \x82\xDD\x82\xC2\x82\xA9\x82\xC1\x82\xBD\x82\xC6\x82\xAB\x82\xC9\x0A\x82\xB3\x82\xE7\x82\xC9 \x82T\x82O\x82\xAF\x82\xF1\x82\xC9\x82\xB5\x82\xDA\x82\xE8\x82\xB1\x82\xDD\x82\xDC\x82\xB7\x81" "B", " ", "\x82\xB9\x82\xC1\x82\xC4\x82\xA2\x82\xB5\x82\xBD \x82\xC4\x82\xAA\x82\xA9\x82\xE8\x82\xF0\x82\xE0\x82\xC6\x82\xC9 \x83z\x81[\x83\x80\x83\x89\x83\x93\x83h\x82\xF0\x82\xB3\x82\xAA\x82\xB5\x82\xDC\x82\xB7\x81" "B", "\x83z\x81[\x83\x80\x83\x89\x83\x93\x83h\x82\xF0\x82\xB3\x82\xAA\x82\xB3\x82\xB8\x82\xC9 \x82\xD6\x82\xE2\x82\xC9\x82\xE0\x82\xC7\x82\xE8\x82\xDC\x82\xB7\x81" "B",
};
static const char* sContains = "\x82\xF0\x82\xD3\x82\xAD\x82\xDE";
static const char* sDontCare = "\x82\xAB\x82\xC9\x82\xB5\x82\xC8\x82\xA2";

// The item colours as Colors (copied member by member).
#define kItemColor (*(const Color*)&gItemTextColor)
#define kGreyColor (*(const Color*)&gItemTextColorDim)

// The filter's conditions.
struct WorldFilter {
    void Clear();

    /* 0x00 */ int mRange; // a choice per fixed list (placeholder names)
    /* 0x04 */ int mPlayers;
    /* 0x08 */ int mElapsed;
    /* 0x0C */ int mPassword;
    /* 0x10 */ int mPriority;
    /* 0x14 */ int mRegion;
    /* 0x18 */ s16 mWorld; // 5000: any
    /* 0x1A */ char mName[13];
};

// The REL's view of a shortcut menu's description: the grid and which
// cells can be chosen.
struct MenuShortcutDesc {
    MenuGrid mGrid;
    const s8* mCells;
};

class MenuFrameDiscrete : public MenuFrameRowCol {
public:
    MenuFrameDiscrete(const MenuPoint& pos, const MenuShortcutDesc* desc, Menu* menu, MenuStrategy* strategy) {
        Init(pos, desc, menu, strategy);
    }
    virtual ~MenuFrameDiscrete();
    void Init(const MenuPoint& pos, const MenuShortcutDesc* desc, Menu* menu, MenuStrategy* strategy);

    /* 0x5C */ u8 unk5C[0x70 - 0x5C];
};

template <class T, class M>
struct TMenuFixDesc;

// A fixed list menu (main.dol).
class MenuFix : public Menu {
public:
    typedef int (*Handler)(void* user, MenuFix* menu, int sel);
    struct Item {
        const char* mLabel;
        Handler mHandler;
    };
    struct Desc {
        MenuGrid mGrid;
        const Item* mItems;
        int (*mCancel)(void* user, MenuFix* menu);
    };

    MenuFix(const MenuPoint& pos, void* user, MenuStack* stack, const TMenuFixDesc<void, MenuFix>* desc);

    /* 0x10 */ u8 mStrategy[0x28 - 0x10];
};

class MenuWorldFilter;

class MenuWorldFilterStrategy : public MenuStrategy {
public:
    typedef void (*ApplyHandler)(void* user, const WorldFilter* filter);
    typedef void (*ResetHandler)(void* user);

    MenuWorldFilterStrategy(MenuWorldFilter* menu, void* user, ApplyHandler apply, ResetHandler reset,
                            const WorldFilter* filter);
    ~MenuWorldFilterStrategy();
    virtual int Input(int sel, PlayerPad* pad);
    virtual void DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const;
    virtual int Choose(int sel);

    void ShowHelp(int sel);

    /* 0x08 */ MenuWorldFilter* mMenu;
    /* 0x0C */ void* mUser;
    /* 0x10 */ ApplyHandler mApply;
    /* 0x14 */ ResetHandler mReset;
    /* 0x18 */ WorldFilter mFilter;
    /* 0x40 */ FrameAttachmentCaption* mCaption;
    /* 0x44 */ s8 mEditing; // the name is being typed
};

class MenuWorldFilter : public Menu {
public:
    MenuWorldFilter(void* user, MenuStack* stack, MenuWorldFilterStrategy::ApplyHandler apply,
                    MenuWorldFilterStrategy::ResetHandler reset, const WorldFilter* filter);
    virtual ~MenuWorldFilter() {}

    /* 0x10 */ MenuWorldFilterStrategy mStrategy;
};

static const TextColor kUnk0 = {0xEB, 0xEB, 0xEB, 0xE6};
static const TextColor kUnk1 = {0x10, 0x10, 0x10, 0x10};
static const s8 kCells[10] = {1, 1, 1, 1, 1, 1, 1, 0, 1, 1};
static const MenuShortcutDesc kShortcut = {{10, 0x14, 0x1DC, 0xF6, 10, 1}, kCells};

static int SetA(void* user, MenuFix* menu, int sel);
static int SetB(void* user, MenuFix* menu, int sel);
static int SetC(void* user, MenuFix* menu, int sel);
static int SetD(void* user, MenuFix* menu, int sel);
static int SetE(void* user, MenuFix* menu, int sel);

static const MenuFix::Item kItemsA[3] = {
    {"\x82\xAB\x82\xC9\x82\xB5\x82\xC8\x82\xA2", SetA}, {"\x82\xA8\x82\xC8\x82\xB6\x82\xBF\x82\xA2\x82\xAB", SetA}, {"\x82\xBF\x82\xA2\x82\xAB\x82\xA9\x82\xE7 \x82\xBF\x82\xA9\x82\xA2\x82\xB6\x82\xE3\x82\xF1", SetA}};
static const MenuFix::Desc kDescA = {{3, 0x14, 0x150, 0x55, 3, 1}, kItemsA, 0};
static const MenuFix::Item kItemsB[6] = {
    {"\x82\xAB\x82\xC9\x82\xB5\x82\xC8\x82\xA2", SetB}, {"\x81@\x82T\x90l\x82\xDD\x82\xDC\x82\xF1", SetB}, {"\x82P\x82O\x90l\x82\xDD\x82\xDC\x82\xF1", SetB},
    {"\x82P\x82O\x90l\x82\xA2\x82\xB6\x82\xE5\x82\xA4", SetB}, {"\x82Q\x82O\x90l\x82\xA2\x82\xB6\x82\xE5\x82\xA4", SetB}, {"\x82R\x82O\x90l\x82\xA2\x82\xB6\x82\xE5\x82\xA4", SetB}};
static const MenuFix::Desc kDescB = {{6, 0x14, 0xD8, 0x9A, 6, 1}, kItemsB, 0};
static const MenuFix::Item kItemsC[5] = {
    {"\x82\xAB\x82\xC9\x82\xB5\x82\xC8\x82\xA2", SetC}, {"\x82\xCD\x82\xB6\x82\xDC\x82\xE9\x82\xDC\x82\xA6", SetC}, {"\x81@\x82P\x82\xB6\x82\xA9\x82\xF1\x82\xDD\x82\xDC\x82\xF1", SetC},
    {"\x81@\x82T\x82\xB6\x82\xA9\x82\xF1\x82\xDD\x82\xDC\x82\xF1", SetC}, {"\x82P\x82O\x82\xB6\x82\xA9\x82\xF1\x82\xDD\x82\xDC\x82\xF1", SetC}};
static const MenuFix::Desc kDescC = {{5, 0x14, 0xD8, 0x83, 5, 1}, kItemsC, 0};
static const MenuFix::Item kItemsD[3] = {
    {"\x82\xAB\x82\xC9\x82\xB5\x82\xC8\x82\xA2", SetD}, {"\x82\xA0\x82\xE8", SetD}, {"\x82\xC8\x82\xB5", SetD}};
static const MenuFix::Desc kDescD = {{3, 0x14, 0xD8, 0x55, 3, 1}, kItemsD, 0};
static const MenuFix::Item kItemsE[5] = {
    {"\x82\xAB\x82\xC9\x82\xB5\x82\xC8\x82\xA2", SetE}, {"\x82\xB3\x82\xF1\x82\xA9\x82\xB5\x82\xE1\x82\xCC\x82\xA8\x82\xA8\x82\xB3", SetE}, {"\x82\xB3\x82\xF1\x82\xA9\x82\xB5\x82\xE1\x82\xCC\x82\xB7\x82\xAD\x82\xC8\x82\xB3", SetE},
    {"\x82\xA2\x82\xB9\x82\xA9\x82\xA2\x82\xCC\x82\xA0\x82\xBD\x82\xE7\x82\xB5\x82\xB3", SetE}, {"\x82\xDD\x82\xBF\x82\xD1\x82\xAB\x82\xB7\x82\xA4\x82\xCC\x82\xA8\x82\xA8\x82\xB3", SetE}};
static const MenuFix::Desc kDescE = {{5, 0x14, 0xD8, 0x83, 5, 1}, kItemsE, 0};

static MenuPoint sPos(0x1E, 0x1E);
static MenuWorldFilterStrategy* sEditing; // whose name is being typed

// The fixed lists, as main.dol's description type.
#define FIX_DESC(desc) ((const TMenuFixDesc<void, MenuFix>*)&desc)

MenuWorldFilter::MenuWorldFilter(void* user, MenuStack* stack, MenuWorldFilterStrategy::ApplyHandler apply,
                                 MenuWorldFilterStrategy::ResetHandler reset, const WorldFilter* filter)
    : Menu(stack), mStrategy(this, user, apply, reset, filter) {
    mFrame = new MenuFrameDiscrete(sPos, &kShortcut, this, &mStrategy);
    Show();
}

void WorldFilter::Clear() {
    mRange = 0;
    mPlayers = 0;
    mElapsed = 0;
    mPassword = 0;
    mPriority = 0;
    mRegion = (s8)LoginVersionByte();
    mWorld = 0;
    mName[0] = 0;
}

MenuWorldFilterStrategy::MenuWorldFilterStrategy(MenuWorldFilter* menu, void* user, ApplyHandler apply,
                                                 ResetHandler reset, const WorldFilter* filter) {
    static s16 sCaptionX = sPos.x;
    mMenu = menu;
    mUser = user;
    mApply = apply;
    mReset = reset;
    mCaption = new FrameAttachmentCaption(sCaptionX, 0x172, "", menu);
    mEditing = 0;
    if (filter) {
        mFilter = *filter;
    } else {
        mFilter.Clear();
    }
}

MenuWorldFilterStrategy::~MenuWorldFilterStrategy() {
    static const u8 kRemove = 0x40;
    mCaption->mFlags |= kRemove;
}

int MenuWorldFilterStrategy::Input(int sel, PlayerPad* pad) {
    ShowHelp(sel);
    if (PadConfirmHeld(pad)) {
        mResult = sel;
        PlaySystemSound(0x10);
        return Choose(sel);
    } else if (PadCancelHeld(pad)) {
    }
    return 0;
}

void MenuWorldFilterStrategy::ShowHelp(int sel) {
    mCaption->SetCode((int)sHelp[sel]);
}

void MenuWorldFilterStrategy::DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const {
    char buf[0x68];
    Color color;
    color = kItemColor;
    if (!(frame->mFrameFlags & 1) || (mEditing && index != 2)) {
        color = kGreyColor;
    }
    GXSetChanMatColor(4, *(const TextColor*)&color);
    PrintfFontText(pos.x, pos.y, 0, sRowLabels[index]);
    const char* text = 0;
    MenuPoint p = pos;
    p.x += (frame->mFontSize - 2) * 6;
    switch (index) {
    case 0: {
        int group = FindWorldGroup(mFilter.mWorld);
        if (WorldGroupWorldCount(group) > 1 && strlen(GetWorldName(mFilter.mWorld)) <= 0x18) {
            sprintf(buf, "%s\x81@%s", GetWorldGroupName(group), GetWorldName(mFilter.mWorld));
            text = buf;
        } else {
            text = GetWorldName(mFilter.mWorld);
        }
        if (mFilter.mWorld == 5000) {
            color = kGreyColor;
        }
        break;
    }
    case 1:
        text = kItemsA[mFilter.mRange].mLabel;
        if (mFilter.mRange == 0) {
            color = kGreyColor;
        }
        break;
    case 2:
        if (mEditing || strlen(mFilter.mName) != 0) {
            MenuPoint q = p;
            q.x += (frame->mFontSize - 2) * 6;
            GXSetChanMatColor(4, *(const TextColor*)&color);
            PrintfFontText(q.x, q.y, 0, sContains);
        }
        if (mEditing) {
            text = GetKtieText();
        } else if (strlen(mFilter.mName) != 0) {
            text = mFilter.mName;
        } else {
            text = sDontCare;
            color = kGreyColor;
        }
        break;
    case 3:
        text = kItemsB[mFilter.mPlayers].mLabel;
        if (mFilter.mPlayers == 0) {
            color = kGreyColor;
        }
        break;
    case 4:
        text = kItemsC[mFilter.mElapsed].mLabel;
        if (mFilter.mElapsed == 0) {
            color = kGreyColor;
        }
        break;
    case 5:
        text = kItemsD[mFilter.mPassword].mLabel;
        if (mFilter.mPassword == 0) {
            color = kGreyColor;
        }
        break;
    case 6:
        text = kItemsE[mFilter.mPriority].mLabel;
        if (mFilter.mPriority == 0) {
            color = kGreyColor;
        }
        break;
    }
    if (text) {
        GXSetChanMatColor(4, *(const TextColor*)&color);
        PrintfFontText(p.x, p.y, 0, text);
    }
}

static void SetWorld(void* user, int world);
static void OnNameDone(int result);
static int OnReset(void* user, int result);

int MenuWorldFilterStrategy::Choose(int sel) {
    MenuFrame* frame = mMenu->mFrame;
    MenuPoint pos(frame->mX + (frame->mFontSize - 2) * 7 + 8, frame->mY + sel * ((u16*)frame)[0x46 / 2] + 8);
    switch (sel) {
    case 0:
        OpenWorldPicker(pos, this, mMenu->mStack, SetWorld, 1);
        break;
    case 1:
        new MenuFix(pos, this, mMenu->mStack, FIX_DESC(kDescA));
        break;
    case 2:
        mEditing = 1;
        sEditing = this;
        OpenKtieEditor(6, ((u8*)mMenu->mStack)[0x7C], 0, OnNameDone, 1, mFilter.mName, -1, 3);
        gKtieWindowX = 0x10C;
        gKtieWindowY = 0xF0;
        gKtieWindowPlaced = 1;
        break;
    case 3:
        new MenuFix(pos, this, mMenu->mStack, FIX_DESC(kDescB));
        break;
    case 4:
        new MenuFix(pos, this, mMenu->mStack, FIX_DESC(kDescC));
        break;
    case 5:
        new MenuFix(pos, this, mMenu->mStack, FIX_DESC(kDescD));
        break;
    case 6:
        new MenuFix(pos, this, mMenu->mStack, FIX_DESC(kDescE));
        break;
    case 8:
        mApply(mUser, &mFilter);
        return 1;
    case 9:
        new MenuYesNo(pos, this, mMenu->mStack, OnReset, 1, 0);
        break;
    }
    return 0;
}

static void SetWorld(void* user, int world) {
    ((MenuWorldFilterStrategy*)user)->mFilter.mWorld = world;
}

static int SetA(void* user, MenuFix* menu, int sel) {
    if (sel >= 3) {
        while (true) {
        }
    }
    ((MenuWorldFilterStrategy*)user)->mFilter.mRange = sel;
    return 1;
}

static int SetB(void* user, MenuFix* menu, int sel) {
    if (sel >= 6) {
        while (true) {
        }
    }
    ((MenuWorldFilterStrategy*)user)->mFilter.mPlayers = sel;
    return 1;
}

static int SetC(void* user, MenuFix* menu, int sel) {
    if (sel >= 5) {
        while (true) {
        }
    }
    ((MenuWorldFilterStrategy*)user)->mFilter.mElapsed = sel;
    return 1;
}

static int SetD(void* user, MenuFix* menu, int sel) {
    if (sel >= 3) {
        while (true) {
        }
    }
    ((MenuWorldFilterStrategy*)user)->mFilter.mPassword = sel;
    return 1;
}

static int SetE(void* user, MenuFix* menu, int sel) {
    if (sel >= 5) {
        while (true) {
        }
    }
    ((MenuWorldFilterStrategy*)user)->mFilter.mPriority = sel;
    return 1;
}

static void OnNameDone(int result) {
    strcpy(sEditing->mFilter.mName, GetKtieText());
    CloseKtieEditorForPort(((u8*)sEditing->mMenu->mStack)[0x7C]);
    sEditing->mEditing = 0;
}

static int OnReset(void* user, int result) {
    MenuWorldFilterStrategy* strategy = (MenuWorldFilterStrategy*)user;
    if (result == 1) {
        strategy->mReset(strategy->mUser);
        return 2;
    }
    return 1;
}
