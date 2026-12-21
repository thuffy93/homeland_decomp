// The online config menu (client): one switch row (who may bind with the
// player, unk_0730C4.cpp) under a title; OK stores and sends it, cancel
// leaves it; both call back. Placeholder names.
#include "types.h"
#include "game/common.h"
#include "game/main/Frame.h"
#include "game/main/Menu.h"

extern "C" {
void fn_3_730C4(void* user);                                               // the bind switch: set up
void fn_3_730E4(MenuSwitch* menu, void* user, int index, const MenuPoint& pos); // drawn
void fn_3_731F4(MenuSwitch* menu, void* user, int sel, u32 dir);            // moved
void fn_3_73290();                                                         // applied
void CenterFrameX(void* frame); // brings a frame to the front (main.dol)
int fn_8000AE98(int lines, int size); // a text's height
extern const char* const lbl_3_rodata_26F1C; // the title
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
void fn_3_72E90(MenuSwitch* menu, void* user, int sel, u32 dir);
void fn_3_72E30(MenuSwitch* menu, void* user, int index, const MenuPoint& pos);
int fn_3_72EBC(MenuSwitch* menu, void* user, int sel);
int fn_3_72F28(MenuSwitch* menu, void* user);
void fn_3_72F90(MenuSwitch* menu);
}

static const MenuSwitch::Desc sDesc = {{1, 0x14, 0x178, 0x27, 1, 1}, fn_3_72E90, fn_3_72E30, fn_3_72EBC, fn_3_72F28};

extern "C" void fn_3_72D60(MenuStack* stack, void* user, void (*callback)(int result)) {
    sCallback = callback;
    fn_3_730C4(user);
    MenuSwitch* m = new MenuSwitch(sPos, 0, stack, &sDesc, fn_3_72F90, sEnabled);
    CenterFrameX(m->mFrame);
    sTitle = new FrameText(0, 0xD2 - fn_8000AE98(3, 0x14), lbl_3_rodata_26F1C);
    CenterFrameX(sTitle);
}

extern "C" void fn_3_72E30(MenuSwitch* menu, void* user, int index, const MenuPoint& pos) {
    menu->BeginText();
    switch (index) {
    case 0:
        fn_3_730E4(menu, user, index, pos);
        break;
    }
}

extern "C" void fn_3_72E90(MenuSwitch* menu, void* user, int sel, u32 dir) {
    switch (sel) {
    case 0:
        fn_3_731F4(menu, user, sel, dir);
        break;
    }
}

static inline void CloseTitle() {
    if (sTitle) {
        ((u8*)sTitle)[2] |= sClosed;
        sTitle = 0;
    }
}

extern "C" int fn_3_72EBC(MenuSwitch* menu, void* user, int sel) {
    CloseTitle();
    fn_3_73290();
    sCallback(0);
    return 1;
}

extern "C" int fn_3_72F28(MenuSwitch* menu, void* user) {
    CloseTitle();
    sCallback(-1);
    return 1;
}

extern "C" void fn_3_72F90(MenuSwitch* menu) {
    CloseTitle();
}
