// The online config menu (client): one switch row (who may bind with the
// player, BindPermissionSwitch.cpp) under a title; OK stores and sends it, cancel
// leaves it; both call back. Placeholder names.
#include "types.h"
#include "game/common.h"
#include "game/main/Frame.h"
#include "game/main/Menu.h"

extern "C" {
void InitBindSwitch(void* user);                                               // the bind switch: set up
void DrawBindSwitch(MenuSwitch* menu, void* user, int index, const MenuPoint& pos); // drawn
void MoveBindSwitch(MenuSwitch* menu, void* user, int sel, u32 dir);            // moved
void ApplyBindSwitch();                                                         // applied
void CenterFrameX(void* frame); // brings a frame to the front (main.dol)
int TextWindowHeightForLines(int lines, int size); // a text's height
extern const char* const gMsgStayFriendPermission; // the title
}

// A menu point built in place (as GodGameMenu.h's).
struct Point : public MenuPoint {
    Point(u16 px, u16 py) {
        x = px;
        y = py;
    }
    Point(const Point& other) { *(u32*)this = *(const u32*)&other; }
};

// The frames' closed flag.
static const u8 sClosed = 0x40;

static Point sPos = Point(0x8C, 0xDC);
static FrameText* sTitle;
static void (*sCallback)(int result);
static u8 sEnabled[8] = {0};

extern "C" {
void MoveOnlineConfigRow(MenuSwitch* menu, void* user, int sel, u32 dir);
void DrawOnlineConfigRow(MenuSwitch* menu, void* user, int index, const MenuPoint& pos);
int ConfirmOnlineConfig(MenuSwitch* menu, void* user, int sel);
int CancelOnlineConfig(MenuSwitch* menu, void* user);
void CloseOnlineConfigTitle(MenuSwitch* menu);
}

static const MenuSwitch::Desc sDesc = {{1, 0x14, 0x178, 0x27, 1, 1}, MoveOnlineConfigRow, DrawOnlineConfigRow, ConfirmOnlineConfig, CancelOnlineConfig};

extern "C" void OpenOnlineConfigMenu(MenuStack* stack, void* user, void (*callback)(int result)) {
    sCallback = callback;
    InitBindSwitch(user);
    MenuSwitch* m = new MenuSwitch(sPos, 0, stack, &sDesc, CloseOnlineConfigTitle, sEnabled);
    CenterFrameX(m->mFrame);
    sTitle = new FrameText(0, 0xD2 - TextWindowHeightForLines(3, 0x14), gMsgStayFriendPermission);
    CenterFrameX(sTitle);
}

extern "C" void DrawOnlineConfigRow(MenuSwitch* menu, void* user, int index, const MenuPoint& pos) {
    menu->BeginText();
    switch (index) {
    case 0:
        DrawBindSwitch(menu, user, index, pos);
        break;
    }
}

extern "C" void MoveOnlineConfigRow(MenuSwitch* menu, void* user, int sel, u32 dir) {
    switch (sel) {
    case 0:
        MoveBindSwitch(menu, user, sel, dir);
        break;
    }
}

static inline void CloseTitle() {
    if (sTitle) {
        ((u8*)sTitle)[2] |= sClosed;
        sTitle = 0;
    }
}

extern "C" int ConfirmOnlineConfig(MenuSwitch* menu, void* user, int sel) {
    CloseTitle();
    ApplyBindSwitch();
    sCallback(0);
    return 1;
}

extern "C" int CancelOnlineConfig(MenuSwitch* menu, void* user) {
    CloseTitle();
    sCallback(-1);
    return 1;
}

extern "C" void CloseOnlineConfigTitle(MenuSwitch* menu) {
    CloseTitle();
}
