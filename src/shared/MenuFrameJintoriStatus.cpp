// The territory battle's standings window (client and alone): the groups
// sorted by rank, seven rows shown, scrolled with the d-pad. Placeholder
// names.
// NONMATCHING: draft. Notes (2026-12-14):
// - DrawJintoriStatusWindow: the original zero-extends x and y again only for the fill
//   call (later Piece calls just sign-extend). int locals with (u16) casts,
//   and an inline fill helper (u16 or int params), don't reproduce it.
// - Open: register-only now: the first loop's (s8)count lands in r6, the original's
//   in r0 (its loop temps take r6). Reading src as JintoriEntry* raised it; tried a
//   named s8 bound (before or after mCount), a while loop, rank-first stores, a
//   struct copy, an entry pointer, i declared once for both loops, k declared first.
//   Cause (MWCC debugger dump): the backend CSEs the first loop's (s8)count with the
//   (s8) conversion of `mCount = count`, so the bound is an early vreg; in the original
//   it is a hoisted loop invariant like the second loop's. `mCount = (u8)count` makes
//   Open exact but is a do-nothing cast, so it is not used; u8 mCount breaks Input,
//   Draw and CanScrollDown. Also tried `i < mCount` (worse).
// - DrawJintoriStatusWindow (2026-12-21): also tried s16 x/y (converted eagerly in
//   the prologue), loading through an s16 view, MenuPoint by value, a copy of *at,
//   inline getters, and the whole body as an inline with u16/s16/int x, y.
#include "game/RelMenu.h"
#include "game/main/Pad.h"
#include "game/common.h"
#ifdef MODULE_ALONE
#include "alone/MenuFrameJintoriStatus.h"
#endif

struct TexRect {
    u32 w[4];
};

extern "C" {
int sprintf(char* out, const char* format, ...);
int PrintfFontText(s16 x, s16 y, int color, const char* format, ...);
void FormatFullWidthNumber(int value, char* out);
void SetScreenProjection();
void Setup2DColoredDepth();
void Setup2DTexturedTinted();
void fn_8002FFD4();
void fn_8002FBA4(int a, Color color);
void BeginQuads2D(int a);
void EmitTexQuadS16(const TexRect* uv, s16 x0, s16 y0, s16 x1, s16 y1, s16 z);
void EndPrims2D();
void DrawFilledRect(s16 x, s16 y, int z, u16 w, u16 h, const Color* color); // a filled box (main.dol)
void GXSetChanMatColor(int chan, TextColor color);
#define fn_3_C3DC AreaName__Fi // AreaName (src/shared/TeamNames.cpp), by its symbol name
const char* fn_3_C3DC(s8 group); // a group's name; AreaName sign-extends it itself, and the caller passes the raw byte
extern s16 lbl_804D7CDC;
extern s16 lbl_804D7CE6;
extern TextColor lbl_804D5C8C;
extern const TexRect lbl_800F4688; // the window pieces
extern const TexRect lbl_800F4698;
extern const TexRect lbl_800F46A8;
extern const TexRect lbl_800F46B8;
extern const TexRect lbl_800F46C8;
extern const TexRect lbl_800F46D8;
extern const TexRect lbl_800F46E8;
extern const TexRect lbl_800F46F8;
extern const TexRect lbl_800F4708;
extern const TexRect lbl_800F4718;
extern const TexRect lbl_800F4728; // the group icons
extern const TexRect lbl_800F4738;
extern const TexRect lbl_800F4748;
extern const TexRect lbl_800F4758;
extern const TexRect lbl_800F4768;
extern const TexRect lbl_800F4778; // no group
extern const TexRect lbl_800F4788; // the arrows
extern const TexRect lbl_800F4798;
}

typedef void (*MenuCallback)(void* user);

// The standings menu (MenuJintoriStatus.cpp).
class MenuJintoriStatus : public Menu {
public:
    /* 0x10 */ MenuCallback mOnClose;
    /* 0x14 */ MenuCallback mOnCancel;
    /* 0x18 */ void* mUser;
};

struct JintoriEntry {
    s8 mGroup; // -2: none
    s8 mRank;
};

class MenuFrameJintoriStatus : public MenuFrame {
public:
    MenuFrameJintoriStatus(const MenuPoint& pos, Menu* menu);
    void Open(int count, int entries);
    virtual void Draw();
    virtual int Input(PlayerPad* pad);

    /* 0x44 */ int mTop;   // the first row shown
    /* 0x48 */ s8 mCount;
    /* 0x49 */ JintoriEntry mEntries[13];
    /* 0x63 */ s8 mOrder[13]; // by rank
    /* 0x70 */ int mScroll;   // pixels, eased back to 0
    /* 0x74 */ int mScrollDir;
    /* 0x78 */ s16 mUpAlpha;
    /* 0x7A */ s16 mDownAlpha;
};

static Color sColorRow(0xEB, 0xFF, 0xDE, 0xFF);
static Color sColorLine(0xCA, 0xCA, 0xCA, 0xFF);

extern "C" {
void DrawJintoriStatusRow(MenuFrameJintoriStatus* f, int row, const MenuPoint* at);
void DrawJintoriStatusWindow(MenuFrameJintoriStatus* f, const MenuPoint* at, int w, int h, u8 fill);
u8 JintoriStatusCanScrollUp(MenuFrameJintoriStatus* f);
u8 JintoriStatusCanScrollDown(MenuFrameJintoriStatus* f);
void UpdateJintoriStatusArrows(MenuFrameJintoriStatus* f);
}

MenuFrameJintoriStatus::MenuFrameJintoriStatus(const MenuPoint& pos, Menu* menu) {
    Init(pos, MenuPoint(0x177, 0x116), menu, 0, 0x14);
    mTop = 0;
    mCount = 0;
    mScroll = 0;
    mScrollDir = 0;
    mDownAlpha = 0;
    mUpAlpha = 0;
    if (JintoriStatusCanScrollUp(this)) {
        mUpAlpha = 0xFF;
    }
    if (JintoriStatusCanScrollDown(this)) {
        mDownAlpha = 0xFF;
    }
}

// The standings: each group's {group, rank}; the order is by rank, best
// (10) first.
void MenuFrameJintoriStatus::Open(int count, int entries) {
    const JintoriEntry* src = (const JintoriEntry*)entries;
    mCount = count;
    for (s8 i = 0; i < (s8)count; i++) {
        mEntries[i].mGroup = src[i].mGroup;
        mEntries[i].mRank = src[i].mRank;
    }
    s8 k = 0;
    for (s8 rank = 10; rank >= 1; rank--) {
        for (s8 i = 0; i < (s8)count; i++) {
            if (rank == mEntries[i].mRank) {
                mOrder[k++] = i;
            }
        }
    }
}

int MenuFrameJintoriStatus::Input(PlayerPad* pad) {
    if (mOpenTimer) {
        mOpenTimer--;
        return 0;
    }
    if (mScrollDir == 1) {
        mScroll -= 8;
        if (mScroll <= 0) {
            mScroll = 0;
            mScrollDir = 0;
        }
    }
    if (mScrollDir == -1) {
        mScroll += 8;
        if (mScroll >= 0x18) {
            mScroll = 0;
            mScrollDir = 0;
        }
    }
    UpdateJintoriStatusArrows(this);
    MenuJintoriStatus* menu = (MenuJintoriStatus*)mMenu;
    if (PadConfirmHeld(pad)) {
        fn_80029D18(0x10);
        menu->mOnClose(menu->mUser);
        return 1;
    }
    if (PadCancelHeld(pad)) {
        fn_80029D18(3);
        menu->mOnCancel(menu->mUser);
        return 1;
    }
    if ((u8)(fn_80022DE0(pad) ? (lbl_8030A138[pad->mPort].mRepeat >> 27) & 1 : 0)) {
        if (mTop > 0) {
            mTop--;
            mScrollDir = 1;
            mScroll = 0x10;
        }
    } else if ((u8)(fn_80022DE0(pad) ? (lbl_8030A138[pad->mPort].mRepeat >> 26) & 1 : 0)) {
        if (mTop + 7 < mCount) {
            mTop++;
            mScrollDir = -1;
            mScroll = 8;
        }
    }
    return 0;
}

void MenuFrameJintoriStatus::Draw() {
    MenuPoint p;
    if (mOpenTimer) {
        int h = (3 - mOpenTimer) * 0xBE / 3;
        MenuPoint at(mX, mY + (0xBE - h) / 2);
        DrawJintoriStatusWindow(this, &at, 0x147, h, 1);
        return;
    }
    p.x = mX;
    p.y = mY + 0x23;
    p.y = p.y - mScroll;
    int first = mTop;
    if (mScrollDir == -1) {
        first = mTop - 1;
    }
    int last = mTop + 6;
    if (mScrollDir == 1) {
        last++;
    }
    for (; first <= last; first++) {
        if (first < mCount) {
            DrawJintoriStatusRow(this, first, &p);
        } else {
            DrawJintoriStatusRow(this, -1, &p);
        }
        p.y += 0x18;
    }
    SetScreenProjection();
    Setup2DColoredDepth();
    DrawFilledRect(mX + 0x14, mY + 0x14, 0, 0x14F, 0xF, &sColorRow);
    DrawFilledRect(mX + 0x14, mY + 0x22, 0, 0x14F, 1, &sColorLine);
    DrawFilledRect(mX + 0x14, mY + 0xCB, 0, 0x14F, 0xF, &sColorRow);
    DrawFilledRect(mX + 0x14, mY + 0xCA, 0, 0x14F, 1, &sColorLine);
    MenuPoint q(mX, mY);
    DrawJintoriStatusWindow(this, &q, 0x147, 0xBE, 0);
    int ax = mX + 0xAF;
    Setup2DTexturedTinted();
    if (mUpAlpha > 0) {
        fn_8002FBA4(3, Color(0xFF, 0xFF, 0xFF, mUpAlpha));
        BeginQuads2D(1);
        EmitTexQuadS16(&lbl_800F4788, ax, mY + 0xA, ax + 0x18, mY + 0x22, 0);
        EndPrims2D();
    }
    if (mDownAlpha > 0) {
        fn_8002FBA4(3, Color(0xFF, 0xFF, 0xFF, mDownAlpha));
        BeginQuads2D(1);
        EmitTexQuadS16(&lbl_800F4798, ax, mY + 0xCB, ax + 0x18, mY + 0xE3, 0);
        EndPrims2D();
    }
}

static inline void SetColor(const TextColor& color) {
    GXSetChanMatColor(4, color);
}

// A row: the group's colour band, its name, its points and its icon (or
// an empty row).
extern "C" void DrawJintoriStatusRow(MenuFrameJintoriStatus* f, int row, const MenuPoint* at) {
    // The original copies each colour into the array as a word.
    struct ColorWord : Color {
        ColorWord(const Color& c) { *(u32*)this = *(const u32*)&c; }
    };
    ColorWord groups[5] = {Color(0xE8, 0xAC, 0x93, 0xFF), Color(0xE8, 0xE8, 0x66, 0xFF), Color(0x9F, 0xE8, 0x9F, 0xFF),
                           Color(0xAC, 0xBC, 0xAC, 0xFF), Color(0xFF, 0xFF, 0xFF, 0xFF)};
    TexRect icons[5] = {lbl_800F4738, lbl_800F4768, lbl_800F4758, lbl_800F4748, lbl_800F4728};
    TexRect none = lbl_800F4778;
    MenuPoint p = *at;
    if (row == -1) {
        SetScreenProjection();
        Setup2DColoredDepth();
        DrawFilledRect(at->x + 0x14, at->y, 0, 0x14F, 0x18, &sColorRow);
        DrawFilledRect(at->x + 0x14, at->y + 0x17, 0, 0x14F, 1, &sColorLine);
        return;
    }
    s8 index = f->mOrder[row];
    int group = f->mEntries[index].mGroup;
    Color band;
    band.r = 0;
    band.g = 0;
    band.b = 0;
    band.a = 0;
    if (group != -2) {
        band = groups[group];
    } else {
        band = sColorRow;
    }
    SetScreenProjection();
    Setup2DColoredDepth();
    DrawFilledRect(at->x + 0x14, at->y, 0, 0x14F, 0x18, &band);
    DrawFilledRect(at->x + 0x14, at->y + 0x17, 0, 0x14F, 1, &sColorLine);
    fn_8002FFD4();
    lbl_804D7CDC = 0x140;
    lbl_804D7CE6 = 2;
    SetColor(lbl_804D5C8C);
    PrintfFontText(p.x + 0x28, p.y + 2, 0, fn_3_C3DC(index));
    char text[0x100];
    FormatFullWidthNumber(f->mEntries[index].mRank, text);
    int y = p.y;
    p.x = at->x + 0xFA;
    int w = PrintfFontText(p.x, y, 0, text);
    lbl_804D7CDC = 0xC0;
    lbl_804D7CE6 = 2;
    sprintf(text, "\x82\xC4\x82\xF1");
    PrintfFontText(p.x + w, y + 6, 0, text);
    const TexRect* icon = group != -2 ? &icons[group] : &none;
    SetScreenProjection();
    Setup2DTexturedTinted();
    fn_8002FBA4(3, Color(0xFF, 0xFF, 0xFF, 0xFF));
    BeginQuads2D(1);
    EmitTexQuadS16(icon, at->x + 0x135, at->y + 1, at->x + 0x14D, at->y + 0x19, 0);
    EndPrims2D();
}

static inline void Piece(const TexRect* uv, s16 x0, s16 y0, s16 x1, s16 y1) {
    BeginQuads2D(1);
    EmitTexQuadS16(uv, x0, y0, x1, y1, 0);
    EndPrims2D();
}

// The window: its nine pieces (and the inside when opening).
extern "C" void DrawJintoriStatusWindow(MenuFrameJintoriStatus* f, const MenuPoint* at, int w, int h, u8 fill) {
    u16 x = at->x;
    u16 y = at->y;
    if (fill) {
        Setup2DColoredDepth();
        DrawFilledRect(x + 0x14, y + 0x14, 0, w + 0xA, h + 0xA, &sColorRow);
    }
    Setup2DTexturedTinted();
    fn_8002FBA4(3, Color(0xFF, 0xFF, 0xFF, 0xFF));
    Piece(&lbl_800F4688, x, y, x + 0x18, y + 0x18);
    int x1 = x + 0x18;
    int y1 = y + 0x18;
    Piece(&lbl_800F4698, x1, y, w + x1, y1);
    int x2 = w + x1;
    Piece(&lbl_800F46A8, x2, y, x + w + 0x30, y1);
    int x3 = x + w + 0x30;
    int y2 = h + y1;
    Piece(&lbl_800F46B8, x, y1, x1, y2);
    Piece(&lbl_800F46C8, x2, y1, x3, y2);
    Piece(&lbl_800F46D8, x, y2, x1, y2 + 0x40);
    Piece(&lbl_800F46E8, x1, y2, x2, y2 + 0x40);
    Piece(&lbl_800F46F8, x2, y2, x3, y2 + 0x40);
    int tx = x + 0x32;
    int ty = y2 + 0x17;
    Piece(&lbl_800F4718, tx, ty, tx + 0x78, ty + 0x18);
    int bx = x + 0x113;
    int by = y2 + 0x1C;
    Piece(&lbl_800F4708, bx, by, bx + 0x38, by + 0x10);
}

extern "C" u8 JintoriStatusCanScrollUp(MenuFrameJintoriStatus* f) {
    return f->mTop > 0;
}

extern "C" u8 JintoriStatusCanScrollDown(MenuFrameJintoriStatus* f) {
    return f->mTop + 7 < f->mCount;
}

// As MenuStrategyStatusMy's arrow fade.
static inline s16 Min16(s16 a, s16 b) { return a < b ? a : b; }
static inline s16 Max16(s16 a, s16 b) { return a > b ? a : b; }
static inline s16 ClampAlpha(s16 a) {
    return Max16(Min16(a, 0xFF), 0);
}

extern "C" void UpdateJintoriStatusArrows(MenuFrameJintoriStatus* f) {
    if (JintoriStatusCanScrollUp(f)) {
        f->mUpAlpha += 0x40;
    } else {
        f->mUpAlpha -= 0x40;
    }
    if (JintoriStatusCanScrollDown(f)) {
        f->mDownAlpha += 0x40;
    } else {
        f->mDownAlpha -= 0x40;
    }
    f->mUpAlpha = ClampAlpha(f->mUpAlpha);
    f->mDownAlpha = ClampAlpha(f->mDownAlpha);
}
