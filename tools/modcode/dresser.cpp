// More accessories for the dresser in the bedroom (the screen of CModeGameAccessory.cpp).
//
// The original has 60: 15 for each of the four parts, one page of the grid per part. Here
// the numbers go on, 60 to a page: accessory = 60 * page + 15 * part + place in the grid.
// They fit the byte that saves and messages have for a worn accessory, up to 0xFF for none.
//
// The screen's own code stays and works with 0 to 59. tools/accessories.py makes some calls
// go to the functions here, which add the page: see CALLS there. X turns the page.
// In client.rel, which has no screen, it only shows what players wear.
// The tool also adds gDresserItems, gDresserItemCount, gDresserModels and gDresserIcons.
#include "game/CCreature.h"
#include "game/PlayerMotionPose.h"
#include "game/main/Pad.h"
#include "game/main/SerLoader.h"

#define PAGE_SIZE 60
#define NONE 0xFF
#define HIDDEN 0xFE       // stands for a worn accessory of another page
#define ICON_TEXTURE 0x44 // a 2D texture no code uses
#define ICON_COLUMNS 10
#define ICON_SIZE 48
#define BUTTON_X 10

struct PlayerMotionInfo {
    int mModel;
    u8 mVariant;
    int mIndex;
};

struct DresserItem {
    int mId;
    u32 mOffset; // the model, in gDresserModels
    u32 mSize;
    PlayerMotionInfo mInfo; // its module id
    char mName[32];
    PlayerMotionPose mPoses[14];       // in the game, by gCreatureKindTable
    PlayerMotionPose mFigurePoses[14]; // on the screen
    PlayerMotionPose mOwnPose;         // on a mascot with a body of its own (tools/mascot.py)
};

// CModeGameAccessory, as far as it is used here.
struct Screen {
    u8 unk0[0x410];
    /* 0x410 */ int mState; // 2: choosing, 3: leaving
    u8 unk414[0x420 - 0x414];
    /* 0x420 */ PlayerPad mPad;
    u8 unk428[0x454 - 0x420 - sizeof(PlayerPad)];
    /* 0x454 */ void* mMenus;
    u8 unk458[0x478 - 0x458];
    /* 0x478 */ int mPart;
    u8 unk47C[0x488 - 0x47C];
    /* 0x488 */ f32 mLabelFade;
    /* 0x48C */ int mLabelItem;
    /* 0x490 */ s16 mLabelDelay;
    u8 unk492[0x4E0 - 0x492];
    /* 0x4E0 */ int mWorn[4];
};

struct IconPlace {
    int u0, v0, u1, v1;
};

struct Box {
    int x0, y0, x1, y1;
};

struct TextRGBA {
    u8 r, g, b, a;
};

struct ScreenFigure {
    u32 mModel;
    u32 mAnim;
    f32 mScale;
};

extern "C" {
extern const DresserItem gDresserItems[];
extern const int gDresserItemCount;
extern const int gDresserPages; // with the original's
extern u8 gDresserModels[];
extern const u8 gDresserKinds[0x21]; // the creature kind whose poses each player kind has
extern const int gDresserOwnKind;     // that mascot's kind, or -1
extern const u32 gDresserOwnFigure;   // its model on the screen
extern const PlayerMotionPose gDresserOwnPoses[60]; // the original accessories on it
extern ScreenFigure sFigureModels[14]; // by body; the mascot's is in the place of another's
extern const u8 gDresserIcons[]; // a .tpl
extern const u32 gDresserIconsSize;

// what the calls and the vtable had
void NextLoad(void* self);
void Setup__18CModeGameAccessoryFv(Screen* self);
void Teardown__18CModeGameAccessoryFv(Screen* self);
void Input__18CModeGameAccessoryFv(Screen* self);
void DrawScreen__18CModeGameAccessoryFv(Screen* self);
const PlayerMotionInfo* GetPlayerMotion__Fi(int i);
const PlayerMotionPose* GetPlayerMotionPose__Fii(int i, int kind);

// main.dol
int IsAccessoryOwned(int accessory);
void DrawTexturePartScaled(int texture, const void* uv, f32 x, f32 y, f32 z, f32 sx, f32 sy);
int TextPixelWidth(const char* text);
int PrintfFontText(s16 x, s16 y, s16 z, const char* format, ...);
void DrawWindowBackScaled(int a, const void* style, int b, const void* rect, f32 t);
void SetupScreenFont();
void SetScreenProjection();
void Setup2DTexturedWhite();
void GXSetChanMatColor(int channel, TextRGBA color);
void* OpenMenuCount(void* menus);
void PlaySystemSound(int sound);
void* LoadModule(u32 key, SerLoader* loader, void* buffer, int size, int align, int flag);
void* GameHeapAlloc(int heap, u32 size);
void DCFlushRange(void* start, u32 size);
void* memcpy(void* to, const void* from, u32 size);
bool IsTexture2DLoaded(int texture);
void SetTexture2DPalette(int texture, void* data);
void FreeTexture2D(int texture);
extern int gWornAccessories[4];
extern s16 gFontGlyphSize;
extern s16 gFontLineSpacing;
}

static const DresserItem* FindItem(int id) {
    for (int i = 0; i < gDresserItemCount; i++) {
        if (gDresserItems[i].mId == id) {
            return &gDresserItems[i];
        }
    }
    return 0;
}

// The models, with those that stay loaded.
extern "C" void DresserLoad(void* self) {
    NextLoad(self);
    for (int i = 0; i < gDresserItemCount; i++) {
        SerMemSegment segments[2];
        segments[0].mStart = gDresserModels + gDresserItems[i].mOffset;
        segments[0].mSize = gDresserItems[i].mSize;
        segments[1].mStart = 0;
        segments[1].mSize = 0;
        SerLoaderMem loader(segments);
        LoadModule(gDresserItems[i].mInfo.mModel, &loader, 0, 0, 2, 1);
    }
}

// An accessory's model and its place on a character, on the screen and in the game.
extern "C" const PlayerMotionInfo* DresserModel(int i) {
    if (i < PAGE_SIZE) {
        return GetPlayerMotion__Fi(i);
    }
    const DresserItem* item = FindItem(i);
    return item ? &item->mInfo : GetPlayerMotion__Fi(0);
}

static const PlayerMotionPose* PoseOf(int i, int kind, u8 onScreen) {
    const DresserItem* item = i < PAGE_SIZE ? 0 : FindItem(i);
    bool own = kind == gDresserOwnKind;
    kind = gDresserKinds[kind];
#ifdef MODULE_ALONE
    if (onScreen && gCreatureKindTable[kind] < 14) {
        own = sFigureModels[gCreatureKindTable[kind]].mModel == gDresserOwnFigure;
    }
#endif
    if (own) {
        return item ? &item->mOwnPose : &gDresserOwnPoses[i < PAGE_SIZE ? i : 0];
    }
    if (!item) {
        return GetPlayerMotionPose__Fii(i < PAGE_SIZE ? i : 0, kind);
    }
    int body = gCreatureKindTable[kind];
    if (body >= 14) {
        body = 0;
    }
    return onScreen ? &item->mFigurePoses[body] : &item->mPoses[body];
}

extern "C" const PlayerMotionPose* DresserPose(int i, int kind) {
    return PoseOf(i, kind, 0);
}

#ifdef MODULE_ALONE
static int sPage;
static Screen* sScreen;
static u8 sHasIcons;

extern "C" const PlayerMotionPose* DresserFigurePose(int i, int kind) {
    return PoseOf(i, kind, 1);
}

extern "C" void DresserSetup(Screen* self) {
    Setup__18CModeGameAccessoryFv(self);
    sPage = 0;
    sScreen = self;
    sHasIcons = 0;
    if (!IsTexture2DLoaded(ICON_TEXTURE)) {
        void* icons = GameHeapAlloc(5, gDresserIconsSize);
        if (icons) {
            memcpy(icons, gDresserIcons, gDresserIconsSize);
            DCFlushRange(icons, gDresserIconsSize); // the graphics chip reads memory, not the cache
            SetTexture2DPalette(ICON_TEXTURE, icons);
            sHasIcons = 1;
        }
    }
}

extern "C" void DresserTeardown(Screen* self) {
    Teardown__18CModeGameAccessoryFv(self);
    if (sHasIcons) {
        FreeTexture2D(ICON_TEXTURE);
        sHasIcons = 0;
    }
}

// The screen asks for a place of the first page.
extern "C" int DresserOwned(int place) {
    if (sPage == 0) {
        return IsAccessoryOwned(place);
    }
    return FindItem(sPage * PAGE_SIZE + place) != 0;
}

extern "C" void DresserIcon(int texture, const IconPlace* uv, f32 x, f32 y, f32 z, f32 sx, f32 sy) {
    if (sPage == 0) {
        DrawTexturePartScaled(texture, uv, x, y, z, sx, sy);
        return;
    }
    const DresserItem* item =
        FindItem(sPage * PAGE_SIZE + uv->v0 / ICON_SIZE * ICON_COLUMNS + uv->u0 / ICON_SIZE);
    if (item && sHasIcons) {
        int i = item - gDresserItems;
        IconPlace mine;
        mine.u0 = i % ICON_COLUMNS * ICON_SIZE;
        mine.v0 = i / ICON_COLUMNS * ICON_SIZE;
        mine.u1 = mine.u0 + ICON_SIZE;
        mine.v1 = mine.v0 + ICON_SIZE;
        DrawTexturePartScaled(ICON_TEXTURE, &mine, x, y, z, sx, sy);
    }
}

static const char* LabelName(const char* name) {
    if (sPage != 0) {
        const DresserItem* item = FindItem(sPage * PAGE_SIZE + sScreen->mLabelItem);
        if (item) {
            return item->mName;
        }
    }
    return name;
}

extern "C" int DresserNameWidth(const char* name) {
    return TextPixelWidth(LabelName(name));
}

extern "C" int DresserName(s16 x, s16 y, s16 z, const char* name) {
    return PrintfFontText(x, y, z, LabelName(name));
}

// What the screen's code is to see in the place of a worn accessory.
static int OnPage(int worn, int other) {
    if (worn == NONE) {
        return NONE;
    }
    return worn / PAGE_SIZE == sPage ? worn % PAGE_SIZE : other;
}

extern "C" void DresserDraw(Screen* self) {
    static const u32 kWindowStyle[2] = {0xEBEBEBE6, 0x10101010};
    static const TextRGBA kBlack = {0, 0, 0, 0xFF};
    int part = self->mPart;
    int worn = self->mWorn[part];
    self->mWorn[part] = OnPage(worn, NONE);
    DrawScreen__18CModeGameAccessoryFv(self);
    self->mWorn[part] = worn;

    // Text changes the vertex format, and windows are drawn with the one that is set. The
    // label may have left the font's, and the next menu's window needs this one again.
    SetScreenProjection();
    Setup2DTexturedWhite();
    gFontGlyphSize = 320;
    gFontLineSpacing = 2;
    Box box;
    box.x1 = 604;
    box.x0 = box.x1 - TextPixelWidth("X: Page 1/2") - 16;
    box.y0 = 194;
    box.y1 = 230;
    DrawWindowBackScaled(0, kWindowStyle, 0, &box, 1.0f);
    SetupScreenFont();
    GXSetChanMatColor(4, kBlack);
    gFontGlyphSize = 320;
    gFontLineSpacing = 2;
    PrintfFontText(box.x0 + 8, box.y0 + 8, 0, "X: Page %d/%d", sPage + 1, gDresserPages);
    SetScreenProjection();
    Setup2DTexturedWhite();
}

extern "C" void DresserInput(Screen* self) {
    if (!OpenMenuCount(self->mMenus) && IsPadUsable(&self->mPad) &&
        (gPads[self->mPad.mPort].mPressed >> BUTTON_X) & 1) {
        PlaySystemSound(4);
        sPage = (sPage + 1) % gDresserPages;
        self->mLabelFade = 0.0f;
        self->mLabelItem = NONE;
        self->mLabelDelay = 15;
        return;
    }
    int part = self->mPart;
    int worn = self->mWorn[part];
    self->mWorn[part] = OnPage(worn, HIDDEN);
    Input__18CModeGameAccessoryFv(self);
    int now = self->mWorn[part];
    if (now == HIDDEN) {
        now = worn;
    } else if (now != NONE) {
        now += sPage * PAGE_SIZE;
    }
    self->mWorn[part] = now;
    if (self->mState == 3) { // it has just stored them
        gWornAccessories[part] = now;
    }
}
#endif
