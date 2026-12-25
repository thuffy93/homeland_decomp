// The charge sheet's frame (alone, client and server): a scrolling list
// without a cursor; the shoulder buttons scroll a line (easing the text
// into place) and, when paging is on, the triggers scroll a page.
#include "game/RelMenu.h"
#include "game/main/Pad.h"

extern "C" void Setup2DTexturedTinted();

static inline u8 PadRepeat(PlayerPad* pad, int bit) {
    return IsPadUsable(pad) ? (lbl_8030A138[pad->mPort].mRepeat >> bit) & 1 : 0;
}

void MenuFrameChargeSheet::Init(const MenuPoint& pos, const MenuGrid* grid, Menu* menu, MenuStrategy* strategy) {
    MenuFrameScroll::Init(pos, grid, menu, strategy);
    mWrap = 1;
    mShowCursor = 0;
    mSmoothScroll = 1;
}

void MenuFrameChargeSheet::DrawCursor() {
    Setup2DTexturedTinted();
}

int MenuFrameChargeSheet::Input(PlayerPad* pad) {
    u8 moved;
    s16 old;
    if (mSmoothScroll && 0.0f != mScrollOffset) {
        if (mScrollOffset < 0.0f) {
            mScrollOffset += mFontSize / 3.0f;
            if (mScrollOffset >= 0.0f) {
                mScrollOffset = 0.0f;
            }
        } else {
            mScrollOffset -= mFontSize / 3.0f;
            if (mScrollOffset <= 0.0f) {
                mScrollOffset = 0.0f;
            }
        }
    }
    old = mTop;
    moved = 0;
    u8 paged = 0;
    if (PadRepeat(pad, 27)) {
        if (mTop > 0) {
            mTop--;
        }
        moved = 1;
    } else if (PadRepeat(pad, 26)) {
        if (mTop + mPageRows < mItemCount) {
            mTop++;
        }
        moved = 1;
    } else if (mPaging) {
        if (PadRepeat(pad, 24)) {
            mTop -= mPageRows;
            if (mTop < 0) {
                mTop = 0;
            }
            moved = 1;
            paged = 1;
        } else if (PadRepeat(pad, 25)) {
            mTop += mPageRows;
            if (mTop + mPageRows > mItemCount) {
                int top = mItemCount - mPageRows;
                mTop = top < 0 ? 0 : top;
            }
            moved = 1;
            paged = 1;
        }
    }
    if (moved) {
        if (old != mTop) {
            PlaySystemSound(4);
            mCursor = mTop;
            if (!paged) {
                mScrollOffset = mTop - old < 0 ? -mFontSize : mFontSize;
            }
        }
        return 0;
    }
    if (mStrategy) {
        return ((MenuStrategy*)mStrategy)->Input(mCursor, pad);
    }
    return 0;
}

MenuFrameChargeSheet::~MenuFrameChargeSheet() {}
