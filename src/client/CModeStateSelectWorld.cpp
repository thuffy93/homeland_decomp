// CModeStateSelectWorld (client): choosing a world. The filter menu asks
// the master server for the worlds that match; the list shows each world's
// name, area, players, time, band and lock, with the cursor row outlined
// and its comment below. A locked world asks for its password.
// GetStatus: 1 chosen, 2 back. Placeholder names.
// NONMATCHING: DrawWorld (six instructions at the start): the original has pos.y
// in r0 and the cursor and the list's address in r3, ours the other way round.
// Tried: every order of state, w, x, y and a cursor, frame or test local, the
// types of x and y, and getters for the cursor, the row, x and y (about 1,100
// combinations). The outline's fade as one conditional on a named phase fixed the
// text and icon offsets' registers.
// Also no change: getters for the row or the cursor test, the list by pointer; the
// outline in an inline and a MenuPoint copy are worse.
// 2026-12-25: exact with expression propagation off for the function, a cursor local read
// between x and y, and the outline's vertices written to the FIFO directly (mvit/homeland
// at 7f53389 does this); not kept, as a new optimizer pragma. Without the pragma, no
// better: those two changes, or 450 getters and types for the cursor, x and y.
#include "types.h"
#include "game/ModeState.h"
#include "game/main/Menu.h"
#include "game/common.h"

extern "C" {
int sprintf(char* s, const char* format, ...);
char* strcpy(char* dst, const char* src);

void SetScreenProjection();
void Setup2DColoredNoDepth();
void ClearScreenLayer(int a);
MenuStack* MenuStackForPlayer(int player);
void CloseAllMenus(MenuStack* stack); // closes the menus
void ShowConfirmMessageBox(const char* text, int buttons, void* ctx, void (*cb)()); // a message box
void FormatFullWidthNumber(int value, char* out); // a number's text
void OpenKtieEditor(int kind, int port, void (*onChange)(), void (*onDone)(int result), int a, char* text, int c,
                 int d);   // start text entry
void CloseKtieEditorForPort(int port); // end text entry
const char* GetKtieText();  // the text entered so far
void ClientNetUpdate();
const char* FormatWorldFullName(int world); // the world's area name (WorldGroups.cpp)
extern s16 lbl_804D58A8;    // text entry window position
extern s16 lbl_804D58AA;
extern u8 lbl_804D7639;
extern u8 lbl_800F4B28[];   // icons
extern u8 lbl_800F4B38[];
extern u8 lbl_800F4B88[];
extern u8 lbl_3_bss_55E28[]; // the master-server socket, a CSocketMS
extern const char* const lbl_3_rodata_26ED4; // the texts
extern const char* const lbl_3_rodata_26ED8;
extern const char* const lbl_3_rodata_26EDC;
extern const char* const lbl_3_rodata_26EE0;
extern const char* const lbl_3_rodata_26EE4;
extern const char* const lbl_3_rodata_26EE8;
extern const char* const lbl_3_rodata_26EEC;
extern const char* const lbl_3_rodata_26EF0;
extern const char* const lbl_3_rodata_26F4C;
void GXBegin(int type, int fmt, u16 count);
}

// The GX write-gather pipe (dolphin/gx/GXVert.h pulls in the C library).
union PPCWGPipe {
    u8 u8;
    s16 s16;
    u32 u32;
};
volatile PPCWGPipe GXWGFifo : 0xCC008000;

static inline void GXPosition2s16(s16 x, s16 y) {
    GXWGFifo.s16 = x;
    GXWGFifo.s16 = y;
}
static inline void GXColor1u32(u32 c) {
    GXWGFifo.u32 = c;
}

extern int gClientFrame;
const u8* BandTableOfMax(u16 a, u16 b);

// The filter's conditions (MenuWorldFilterStrategy.cpp).
struct WorldFilter {
    /* 0x00 */ int mA;
    /* 0x04 */ int mB;
    /* 0x08 */ int mC;
    /* 0x0C */ int mD;
    /* 0x10 */ int mE;
    /* 0x14 */ int mRegion;
    /* 0x18 */ s16 mWorld;
    /* 0x1A */ char mName[13];
};
extern WorldFilter lbl_8017CC88; // the last filter (main.dol)

class MenuWorldFilter : public Menu {
public:
    MenuWorldFilter(void* user, MenuStack* stack, void (*apply)(void* user, const WorldFilter* filter),
                    void (*reset)(void* user), const WorldFilter* filter);
    /* 0x10 */ u8 m10[0x48];
};

class MenuSwitchScroll : public MenuSwitch {
public:
    MenuSwitchScroll(const MenuPoint& pos, void* user, MenuStack* stack, const Desc* desc, u8 a, u8 showCursor,
                     f32 speed);
};

// A listed world (0xA0 bytes).
struct WorldListItem {
    /* 0x00 */ u8 unk0[8];
    /* 0x08 */ char mName[0x10];
    /* 0x18 */ s16 mWorld;
    /* 0x1C */ int mTime; // seconds; negative: days?
    /* 0x20 */ char mPassword[0x11];
    /* 0x31 */ char mComment[0x65];
    /* 0x96 */ s8 mPlayers;
    /* 0x97 */ s8 mMax;
    /* 0x98 */ int m98;
    /* 0x9C */ u8 m9C;
    /* 0x9E */ u16 mBand;
};

// The master server's world list reply.
struct WorldList {
    /* 0x0000 */ int mResult;
    /* 0x0004 */ s8 mCount;
    /* 0x0008 */ int mTotal;
    /* 0x000C */ WorldListItem mWorlds[50];
    /* 0x1F4C */ u16 mMaxBand;
};

// The sockets' layout as far as needed here (CSocket.h clashes with
// main.dol's Frame): the master-server socket's ISocketMS base is at 0x150.
class SocketBase {
    u8 m0[0x150];
};
class ISocketMS {};
class CSocketMS : public SocketBase, public ISocketMS {};

// Asks the master server for the worlds (CSocketMS_2.cpp).
class WorldListQuery {
public:
    WorldListQuery(SocketBase* socket, ISocketMS* ms);
    void Request(void* ctx, void (*cb)(void* ctx, WorldList* list), const WorldFilter* filter);
    void Update();

    /* 0x00 */ u8 m0[0xC8];
};

class CModeStateSelectWorld : public ModeState {
public:
    CModeStateSelectWorld(Mode* owner);
    virtual void Update();
    virtual void Enter();
    virtual void Exit();
    virtual void Draw();
    virtual int GetStatus();
    void OpenFilter();
    void UpdatePassword();
    WorldListItem* GetSelectedWorld();

    /* 0x0C */ int mState; // 0 filter, 1 password, 4 waiting, 5 chosen, 6 back
    /* 0x10 */ FrameText* mComment;
    /* 0x14 */ FrameText* mPassword;
    /* 0x18 */ FrameText* mPasswordCaption;
    /* 0x1C */ u8 unk1C[4];
    /* 0x20 */ WorldListQuery mQuery;
};

static void DrawWorld(MenuSwitch* menu, void* user, int index, const MenuPoint& pos);
static int ChooseWorld(MenuSwitch* menu, void* user, int sel);
static int CancelList(MenuSwitch* menu, void* user);

static WorldList sList;
static MenuSwitch::Desc sDesc = {{50, 20, 0x26C, 0x15E, 6, 1}, 0, DrawWorld, ChooseWorld, CancelList};
static char sEmpty[4] = "";
// The cursor row's outline.
static s16 sOutline[13][2] = {
    {8, -12}, {0x23B, -12}, {0x23E, -11}, {0x23F, -8}, {0x23F, 0x22}, {0x23E, 0x25}, {0x23B, 0x26},
    {8, 0x26}, {5, 0x25}, {4, 0x22}, {4, -8}, {5, -11}, {8, -12},
};
static const u8 sClosed = 0x40;
static CModeStateSelectWorld* sCurrent;
static s8 sSelected;
struct Point {
    Point(u16 px, u16 py) : x(px), y(py) {}
    Point(const Point& other) { *(u32*)this = *(const u32*)&other; }
    u16 x;
    u16 y;
};
static Point sListPos = Point(10, 0x19);
static Point sCommentPos = Point(10, 0x186);

extern "C" {
void OnWorldFilterApplied(void* user, const WorldFilter* filter);
void OnWorldFilterLeft(void* user);
void OnWorldListArrived(void* ctx, const WorldList* list);
void OnWorldCountClosed();
void OnNoWorldsClosed();
void OnWorldPasswordEntered(int result);
void OnWorldChosen(CModeStateSelectWorld* state, int sel);
void ReturnToWorldFilter(CModeStateSelectWorld* state);
void OpenWorldList(CModeStateSelectWorld* state);
void OnWorldRefusedClosed();
}

static inline void CloseFrame(Frame* f) {
    f->mFlags |= sClosed;
}

CModeStateSelectWorld::CModeStateSelectWorld(Mode* owner)
    : ModeState(1, owner), mQuery((CSocketMS*)lbl_3_bss_55E28, (CSocketMS*)lbl_3_bss_55E28) {
    sCurrent = this;
    mComment = 0;
    mPassword = 0;
    mPasswordCaption = 0;
}

void CModeStateSelectWorld::Enter() {
    mState = 0;
    ClearScreenLayer(0);
}

void CModeStateSelectWorld::Exit() {}

void CModeStateSelectWorld::Update() {
    ClientNetUpdate();
    mQuery.Update();
    switch (mState) {
    case 0:
        OpenFilter();
        break;
    case 1:
        UpdatePassword();
        break;
    case 4:
        break;
    }
}

void CModeStateSelectWorld::Draw() {}

int CModeStateSelectWorld::GetStatus() {
    switch (mState) {
    case 5:
        return 1;
    case 6:
        return 2;
    }
    return 0;
}

void CModeStateSelectWorld::OpenFilter() {
    new MenuWorldFilter(this, MenuStackForPlayer(0), OnWorldFilterApplied, OnWorldFilterLeft, &lbl_8017CC88);
    mState = 4;
}

// The filter is applied: ask for its worlds.
void OnWorldFilterApplied(void* user, const WorldFilter* filter) {
    WorldFilter f = *filter;
    lbl_8017CC88 = *filter;
    sCurrent->mQuery.Request(user, (void (*)(void*, WorldList*))OnWorldListArrived, &f);
    sCurrent->mState = 4;
}

// The filter is left: back.
void OnWorldFilterLeft(void* user) {
    sCurrent->mState = 6;
}

// The world list arrived.
void OnWorldListArrived(void* ctx, const WorldList* list) {
    if (list->mResult == 0) {
        if (list->mCount <= 0) {
            ShowConfirmMessageBox(lbl_3_rodata_26ED4, 3, sCurrent, OnNoWorldsClosed);
            sCurrent->mState = 2;
            return;
        }
        char text[100];
        char num[100];
        if (list->mTotal > 50) {
            FormatFullWidthNumber(list->mTotal, num);
            sprintf(text, lbl_3_rodata_26EDC, num);
        } else {
            FormatFullWidthNumber(list->mCount, num);
            sprintf(text, lbl_3_rodata_26ED8, num);
        }
        ShowConfirmMessageBox(text, 3, sCurrent, OnWorldCountClosed);
        sList = *list;
        sCurrent->mState = 4;
    } else {
        sCurrent->mState = 0;
    }
}

void OnWorldCountClosed() {
    OpenWorldList(sCurrent);
}

void OnNoWorldsClosed() {
    sCurrent->mState = 0;
}

void CModeStateSelectWorld::UpdatePassword() {
    const char* text = GetKtieText();
    if (mPassword && text) {
        mPassword->SetCode((int)text);
    }
}

// The password was entered (3: cancelled).
void OnWorldPasswordEntered(int result) {
    if (result == 3) {
        sCurrent->mState = 4;
        CloseKtieEditorForPort(0);
    } else {
        const char* entered = GetKtieText();
        strcpy(sList.mWorlds[sSelected].mPassword, entered);
        CloseAllMenus(MenuStackForPlayer(0));
        OnWorldChosen(sCurrent, sSelected);
        CloseKtieEditorForPort(0);
    }
    if (sCurrent->mPassword) {
        CloseFrame(sCurrent->mPassword);
        sCurrent->mPassword = 0;
    }
    if (sCurrent->mPasswordCaption) {
        CloseFrame(sCurrent->mPasswordCaption);
        sCurrent->mPasswordCaption = 0;
    }
}

// A world is chosen.
void OnWorldChosen(CModeStateSelectWorld* state, int sel) {
    if (state->mComment) {
        CloseFrame(state->mComment);
        state->mComment = 0;
    }
    sSelected = sel;
    state->mState = 5;
}

WorldListItem* CModeStateSelectWorld::GetSelectedWorld() {
    return &sList.mWorlds[sSelected];
}

void ReturnToWorldFilter(CModeStateSelectWorld* state) {
    state->mState = 0;
}

// Opens the world list.
void OpenWorldList(CModeStateSelectWorld* state) {
    sDesc.mGrid.mCount = sList.mCount;
    new MenuSwitchScroll((const MenuPoint&)sListPos, state, MenuStackForPlayer(0), &sDesc, 0, 0, 40.0f);
    state->mComment = new FrameText(sCommentPos.x, sCommentPos.y, 0x26C, 0x3C, sEmpty);
    state->mComment->SetAutoSize(false);
}

static int ChooseWorld(MenuSwitch* menu, void* user, int sel) {
    CModeStateSelectWorld* state = (CModeStateSelectWorld*)user;
    if ((u32)sList.mWorlds[sel].mMax >= 0x23) {
        ShowConfirmMessageBox(lbl_3_rodata_26F4C, 3, sCurrent, OnWorldRefusedClosed);
        state->mState = 4;
        return 0;
    }
    sSelected = sel;
    if (sList.mWorlds[sel].mPassword[0]) {
        OpenKtieEditor(8, 0, 0, OnWorldPasswordEntered, 0, 0, -1, 3);
        lbl_804D58A8 = 0x108;
        lbl_804D58AA = 0xF2;
        lbl_804D7639 = 1;
        state->mPassword = new FrameText(0xF0, 0xC8, 8, sEmpty);
        state->mPasswordCaption = new FrameText(0xBA, 0x9E, lbl_3_rodata_26EE0);
        state->mState = 1;
        return 0;
    }
    OnWorldChosen(state, sel);
    return 1;
}

static int CancelList(MenuSwitch* menu, void* user) {
    CModeStateSelectWorld* state = (CModeStateSelectWorld*)user;
    if (state->mComment) {
        CloseFrame(state->mComment);
    }
    ReturnToWorldFilter(state);
    return 1;
}

void OnWorldRefusedClosed() {
    sCurrent->mState = 4;
}

static inline u32 Rgba(u8 r, u8 g, u8 b, u8 a) {
    return (r << 24) | (g << 16) | (b << 8) | a;
}

#pragma push
#pragma opt_propagation off
static void DrawWorld(MenuSwitch* menu, void* user, int index, const MenuPoint& pos) {
    CModeStateSelectWorld* state = (CModeStateSelectWorld*)user;
    WorldListItem* w = &sList.mWorlds[index];
    s16 x = pos.x;
    int cursor = menu->mFrame->mCursor;
    s16 y = pos.y;
    if (index == cursor) {
        u32 phase = gClientFrame & 0x1F;
        u32 t = gClientFrame & 0x10 ? 0x1F - phase : phase;
        SetScreenProjection();
        Setup2DColoredNoDepth();
        GXBegin(0xB0, 0, 13);
        u32 color = Rgba(0xFF - t * 8, 0x80 - t * 4, 0x20 - t * 2, 0xFF);
        for (int i = 0; i < 13; i++) {
            GXWGFifo.s16 = x + sOutline[i][0];
            GXWGFifo.s16 = y + sOutline[i][1];
            GXColor1u32(color);
        }
        state->mComment->SetWrappedText(w->mComment, 0x33);
    }
    menu->BeginText();
    PrintfFontText(x + 10, y - 10, 0, w->mName);
    PrintfFontText(x + 0x8C, y - 10, 0, FormatWorldFullName(w->mWorld));
    int bottom = y + 0xE;
    PrintfFontText(x + 0x28, bottom, 0, lbl_3_rodata_26EE4, w->mPlayers, w->mMax);
    int time = w->mTime;
    if (time < 0) {
        PrintfFontText(x + 0x8C, bottom, 0, lbl_3_rodata_26EEC, -time);
    } else {
        PrintfFontText(x + 0x8C, bottom, 0, lbl_3_rodata_26EF0, time / 60, time % 60);
    }
    PrintfFontText(x + 0x118, bottom, 0, lbl_3_rodata_26EE8, w->m98);
    static int sOffset = -0x18;
    u8* band = (u8*)BandTableOfMax(sList.mMaxBand, w->mBand);
    menu->mFrame->DrawIcon(band, x + 0x1DA, y + 4, x + 0x1FA, y + 0x24, 0);
    menu->mFrame->DrawIcon(!w->mPassword[0] ? lbl_800F4B38 : lbl_800F4B28, x + 0x1FA, y - 0xC, x + 0x222, y + 0x24, 0);
    if (w->m9C) {
        menu->mFrame->DrawIcon(lbl_800F4B88, x + 0x222, y + 0xC, x + 0x23A, y + 0x24, 0);
    }
}
#pragma pop
