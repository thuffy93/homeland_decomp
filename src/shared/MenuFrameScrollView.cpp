// A scrolling frame without a cursor column (alone and client): the
// shoulder buttons scroll a line and, when paging is on, the triggers move
// between columns and then scroll a page.
#include "game/RelMenu.h"
#include "game/main/Pad.h"

extern "C" void UpdateMenuScroll(MenuFrameScroll* frame); // (main.dol)

class MenuFrameScrollView : public MenuFrameScroll {
public:
    void Init(const MenuPoint& pos, const MenuGrid* grid, Menu* menu, MenuStrategy* strategy);
    virtual ~MenuFrameScrollView();
    virtual int Input(PlayerPad* pad);
    virtual int HasCursorColumn() { return 0; }
    virtual void DrawBar(const MenuPos& pos) {}
};

static inline u8 PadRepeat(PlayerPad* pad, int bit) {
    return IsPadUsable(pad) ? (lbl_8030A138[pad->mPort].mRepeat >> bit) & 1 : 0;
}

void MenuFrameScrollView::Init(const MenuPoint& pos, const MenuGrid* grid, Menu* menu, MenuStrategy* strategy) {
    MenuFrameScroll::Init(pos, grid, menu, strategy);
}

int MenuFrameScrollView::Input(PlayerPad* pad) {
    if (mInputDelay != 0) {
        mInputDelay--;
    }
    UpdateMenuScroll(this);
    int row;
    int col;
    s16 old = mTop;
    u8 moved = 0;
    u8 paged = 0;
    GetRowCol(&row, &col, mCursor);
    if (PadRepeat(pad, 27)) {
        if (mTop > 0) {
            mTop--;
            moved = 1;
        }
    } else if (PadRepeat(pad, 26)) {
        if (mTop + mPageRows < mItemCount) {
            mTop++;
            moved = 1;
        }
    } else if (mPaging) {
        if (PadRepeat(pad, 24)) {
            if (col > 0) {
                col--;
                moved = 1;
            } else if (mTop > 0) {
                mTop -= mPageRows;
                if (mTop < 0) {
                    mTop = 0;
                }
                moved = 1;
                paged = 1;
            }
        } else if (PadRepeat(pad, 25)) {
            if (col < mCols - 1) {
                col++;
                moved = 1;
            } else if (mTop + mPageRows < mItemCount) {
                mTop += mPageRows;
                if (mTop + mPageRows > mItemCount) {
                    int top = mItemCount - mPageRows;
                    mTop = top < 0 ? 0 : top;
                }
                moved = 1;
                paged = 1;
            }
        }
    }
    if (moved) {
        if (!paged) {
            if (mTop < old) {
                mScrollOffset = -mFontSize;
            } else if (mTop > old) {
                mScrollOffset = mFontSize;
            } else {
                mScrollOffset = 0.0f;
            }
        }
        return 0;
    }
    if (mStrategy) {
        return ((MenuStrategy*)mStrategy)->Input(mCursor, pad);
    }
    return 0;
}

MenuFrameScrollView::~MenuFrameScrollView() {}
