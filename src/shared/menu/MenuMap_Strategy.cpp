// The map menu (client and alone): the map texture with a mark at a point,
// the music lowered while it is open; confirm or cancel calls back.
// Placeholder names.
#include "types.h"
#ifdef MODULE_ALONE
#include "alone/MenuMap_Strategy.h"
#endif
#include "game/RelMenu.h"
#include "game/main/Pad.h"
#include "game/common.h"

struct TexRect;
extern "C" {
void GXSetChanMatColor(int chan, TextColor color);
void GXSetNumTevStages(int n);
void GXSetTevOrder(int stage, int coord, int map, int color);
void GXSetTevOp(int stage, int mode);
void Setup2DTexturedTinted();
void SetScreenProjection();
void BeginTexQuadsPremultiplied(int a, int texture);
void EmitTexQuadS16(const TexRect* uv, s16 x0, s16 y0, s16 x1, s16 y1, s16 z);
void EndPrims2D();
void FadeMusicVolume(int volume, int fade); // the music volume (MusicManager.cpp)
void RestoreMusicVolume(int fade);             // and back
extern const TexRect kRectWholeTexture;     // the map's parts (main.dol)
extern const TexRect kRectWholeTextureRotated;
extern const TexRect kRectMapStar;     // the mark
}

class MenuMap;

typedef int (*MapCallback)(void* user, int result);

class MenuMap : public Menu {
public:
    class Strategy : public MenuStrategy {
    public:
        Strategy(MenuMap* menu, void* user, MapCallback callback);
        virtual int Input(int sel, PlayerPad* pad);
        virtual void DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const;
        virtual int Close();

        /* 0x08 */ void* mUser;
        /* 0x0C */ MapCallback mCallback;
        /* 0x10 */ MenuMap* mMenu;
        /* 0x14 */ s16 mX; // the mark
        /* 0x16 */ s16 mY;
    };

    MenuMap(void* user, MenuStack* stack, s16 x, s16 y, MapCallback callback);
    virtual ~MenuMap() {} // inline: no key function, so the vtable follows Strategy's

    /* 0x10 */ Strategy mStrategy;
};

MenuMap::MenuMap(void* user, MenuStack* stack, s16 x, s16 y, MapCallback callback)
    : Menu(stack), mStrategy(this, user, callback) {
    MenuFrame* frame = new MenuFrame(MenuPoint(0x98, 0x88), this, &mStrategy, 0x14, 0);
    frame->mAnimate = 0;
    mFrame = frame;
    Show();
    mStrategy.mX = x;
    mStrategy.mY = y;
    FadeMusicVolume(0x50, 100);
}

void MenuMap::Strategy::DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const {
    static const TextColor sBlack = {0, 0, 0, 0xFF};
    TextColor color = sBlack;
    GXSetChanMatColor(4, color);
    Setup2DTexturedTinted();
    SetScreenProjection();
    GXSetNumTevStages(2);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetTevOrder(1, 0, 0, 6);
    GXSetTevOp(0, 0);
    GXSetTevOp(1, 1);
    BeginTexQuadsPremultiplied(2, 5);
    EmitTexQuadS16(&kRectWholeTexture, 0x98, 0x88, 0xA8, 0x150, 0x384);
    EmitTexQuadS16(&kRectWholeTextureRotated, 0x1E4, 0x88, 0x1F4, 0x150, 0x384);
    EndPrims2D();
    BeginTexQuadsPremultiplied(1, 0xE);
    EmitTexQuadS16(&kRectWholeTexture, 0xA5, 0x88, 0x1E7, 0x150, 0x384);
    EndPrims2D();
    s16 x = mX - 0x10;
    s16 y = mY - 0x20;
    BeginTexQuadsPremultiplied(1, 3);
    EmitTexQuadS16(&kRectMapStar, x, y, x + 0x20, y + 0x20, 0x384);
    EndPrims2D();
}

int MenuMap::Strategy::Input(int sel, PlayerPad* pad) {
    int result = 1;
    if (PadConfirmHeld(pad)) {
        RestoreMusicVolume(100);
        PlaySystemSound(0x10);
        mResult = 0;
        if (mCallback) {
            result = mCallback(mUser, mResult);
        }
        return result;
    }
    if (PadCancelHeld(pad)) {
        RestoreMusicVolume(100);
        PlaySystemSound(3);
        mResult = -1;
        if (mCallback) {
            result = mCallback(mUser, mResult);
        }
        return result;
    }
    return 0;
}

MenuMap::Strategy::Strategy(MenuMap* menu, void* user, MapCallback callback) {
    mMenu = menu;
    mUser = user;
    mCallback = callback;
}

int MenuMap::Strategy::Close() {
    RestoreMusicVolume(100);
    PlaySystemSound(3);
    mResult = -3;
    int result = 1;
    if (mCallback) {
        result = mCallback(mUser, mResult);
    }
    return result;
}

