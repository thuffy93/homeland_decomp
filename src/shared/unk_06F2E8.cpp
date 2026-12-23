// The talk window (client and alone; CMyPlayer+0x788): the host's text
// split into choice lines ("!" at a line's start greys it out) shown as a
// MenuGray, the choice (or a cancel) sent back to the host (0x11F); with a
// caption, a time-out and a text frame of its own. Placeholder names.
// NONMATCHING: fn_3_6F2E8 (97.4%): register order. Lead from mvit/homeland, not measured here: exact
// once Menu's operator new is a call out of line instead of an inline wrapper, with p declared before
// width, "p += strlen(p) + 1" and "cursor -= skipped" in place of sel.
#include "types.h"
#ifdef MODULE_ALONE
#include "alone/unk_06F2E8.h"
#endif
#include "game/RelMenu.h"
#include "game/RelFrame.h"
#include "game/NetMsg.h"
#include "game/common.h"

extern "C" {
void* memcpy(void* dst, const void* src, u32 n);
u32 strlen(const char* s);
int TextWindowWidth(const char* text); // the text's width (main.dol)
u8 fn_80009B68(Menu* menu);        // whether the menu is still open
}

class MenuGray;
template <class T, class M>
struct TMenuFixDesc;

// A list of lines some of which are greyed out (main.dol).
class MenuGray : public Menu {
public:
    typedef int (*Handler)(void* user, MenuGray* menu, int sel);
    struct Item {
        const char* mLabel;
        Handler mHandler;
    };
    struct Desc {
        MenuGrid mGrid;
        Item* mItems;
        int (*mCancel)(void* user, MenuGray* menu);
    };

    MenuGray(const MenuPoint& pos, void* user, MenuStack* stack, const TMenuFixDesc<void, MenuGray>* desc,
             const s8* enabled);

    /* 0x10 */ u8 mStrategy[0x2C - 0x10]; // main/Menu.h
};

// The frames' closed flag.
static const u8 sClosed = 0x40;

struct TalkWindow {
    /* 0x000 */ char mText[0x3C0];
    /* 0x3C0 */ u8 mLines[0x1E];  // the text line of each choice
    /* 0x3DE */ s8 mEnabled[0x1E];
    /* 0x3FC */ MenuGray::Item mItems[0x1E];
    /* 0x4EC */ MenuGray::Desc mDesc;
    /* 0x500 */ MenuGray* mMenu;
    /* 0x504 */ FrameText* mFrame;
};

// The talk window of a player (CMyPlayer+0x788).
static inline TalkWindow* WindowOf(void* player) {
    return *(TalkWindow**)((u8*)player + 0x788);
}

extern "C" {
int fn_3_6F500(void* user, MenuGray* menu, int sel);
int fn_3_6F564(void* user, MenuGray* menu);
void fn_3_6F6AC(TalkWindow* w);
}

extern "C" void fn_3_6F2E8(TalkWindow* w, const MenuPoint* pos, void* user, MenuStack* stack, int lines, int length,
                           const char* text, int cursor) {
    memcpy(w, text, length);
    int width = 0x28;
    int n = 0;
    int skipped = 0;
    char* p = w->mText;
    for (int i = 0; i < lines; i++) {
        if (*p == 0) {
            p++;
            if (cursor > i) {
                skipped++;
            }
            continue;
        }
        if (*p == '!') {
            if (*++p != 0) {
                w->mEnabled[n] = 0;
            } else {
                w->mEnabled[n] = 1;
                p--;
            }
        } else {
            w->mEnabled[n] = 1;
        }
        w->mLines[n] = i;
        w->mItems[n].mLabel = p;
        int textWidth = TextWindowWidth(p);
        if (textWidth > width) {
            width = textWidth;
        }
        p += strlen(p);
        w->mItems[n].mHandler = fn_3_6F500;
        p++;
        n++;
    }
    if (length != p - w->mText) {
        while (true) {
        }
    }
    int sel = cursor - skipped;
    if (sel >= n) {
        sel = n - 1;
    }
    w->mDesc.mGrid.Set(n, n, 1, 1, 0x14);
    w->mDesc.mGrid.mWidth = width + 0x1A;
    w->mDesc.mItems = w->mItems;
    w->mDesc.mCancel = fn_3_6F564;
    w->mMenu = new MenuGray(*pos, user, stack, (const TMenuFixDesc<void, MenuGray>*)&w->mDesc, w->mEnabled);
    w->mMenu->mFrame->SetCursor(sel);
}

extern "C" void fn_3_6F4B8(TalkWindow* w) {
    if (fn_80009B68(w->mMenu)) {
        w->mMenu->Close();
    }
    w->mMenu = 0;
}

extern "C" int fn_3_6F500(void* user, MenuGray* menu, int sel) {
    u8 line;
    u16 id;
    id = *(u16*)user;
    line = WindowOf(user)->mLines[sel];
    if (NetMsgBegin(0x11F)) {
        NetMsgWriteU16(id);
        NetMsgWriteS32(line);
        NetMsgEnd();
    }
    return 1;
}

extern "C" int fn_3_6F564(void* user, MenuGray* menu) {
    int result = menu->GetResult();
    u16 id = *(u16*)user;
    if (NetMsgBegin(0x11F)) {
        NetMsgWriteU16(id);
        NetMsgWriteS32(result);
        NetMsgEnd();
    }
    return 1;
}

extern "C" void fn_3_6F5D8(TalkWindow* w, int x, int y, const char* text) {
    if (!w->mMenu) {
        while (true) {
        }
    }
    w->mMenu->mFrame->SetCaption(x, y, text);
}

extern "C" void fn_3_6F614(TalkWindow* w, s16 frames, s8 fixed) {
    if (!w->mMenu) {
        while (true) {
        }
    }
    w->mMenu->SetTimeout(frames, fixed);
}

extern "C" void fn_3_6F644(TalkWindow* w, s16 x, s16 y, const char* text) {
    fn_3_6F6AC(w);
    w->mFrame = new FrameText(x, y, text);
}

extern "C" void fn_3_6F6AC(TalkWindow* w) {
    if (w->mFrame) {
        ((u8*)w->mFrame)[2] |= sClosed;
        w->mFrame = 0;
    }
}
