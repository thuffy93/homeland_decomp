// A menu strategy whose items can be unselectable (alone and client):
// subclasses say which items can be chosen and draw them; unselectable items
// are drawn in the grey colour and confirming one plays the error sound.
#include "game/RelMenu.h"
#include "game/main/Pad.h"

extern "C" {
void GXSetChanMatColor(int chan, TextColor color);
extern TextColor gItemTextColor; // item colour (main.dol), placeholder
extern TextColor gItemTextColorDim; // greyed-out item colour, placeholder
}

class MenuStrategyVariable : public MenuStrategy {
public:
    typedef int (*SelectHandler)(void* user, int sel);
    typedef int (*CancelHandler)(void* user);

    MenuStrategyVariable(void* user, SelectHandler onSelect, CancelHandler onCancel);

    virtual int Input(int sel, PlayerPad* pad);
    virtual void DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const;
    virtual bool IsSelectable(int index) const = 0;                                // slot 0x14
    virtual void DrawEntry(int index, const MenuPoint& pos, MenuFrame* frame) const = 0; // slot 0x18

    /* 0x08 */ void* mUser;
    /* 0x0C */ SelectHandler mOnSelect;
    /* 0x10 */ CancelHandler mOnCancel;
};

MenuStrategyVariable::MenuStrategyVariable(void* user, SelectHandler onSelect, CancelHandler onCancel) {
    mUser = user;
    mOnSelect = onSelect;
    mOnCancel = onCancel;
}

void MenuStrategyVariable::DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const {
    bool selectable = IsSelectable(index);
    bool lit = (frame->mFrameFlags & 1) && selectable;
    GXSetChanMatColor(4, lit ? gItemTextColor : gItemTextColorDim);
    DrawEntry(index, pos, frame);
}

int MenuStrategyVariable::Input(int sel, PlayerPad* pad) {
    if (PadConfirmHeld(pad)) {
        if (IsSelectable(sel)) {
            mResult = sel;
            PlaySystemSound(0x10);
            if (mOnSelect) {
                return mOnSelect(mUser, sel);
            }
            return 1;
        }
        PlaySystemSound(0x12);
    } else if (PadCancelHeld(pad)) {
        mResult = -1;
        PlaySystemSound(3);
        if (mOnCancel) {
            return mOnCancel(mUser);
        }
        return 1;
    }
    return 0;
}
