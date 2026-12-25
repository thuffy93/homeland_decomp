// main.dol 0x8000F21C-0x8000FBE4: MenuFrameScroll, a row/column frame that
// shows mRows of its mLines rows and scrolls (smoothly) to follow the cursor,
// with a scroll bar.
#include "game/main/Menu.h"

extern "C" {
// Draws a scroll bar along the right edge of rect (Frame.cpp).
void DrawWindowScrollBar(s16 visible, s16 total, s16 top, u8 flag, const int* rect, TextColor color);
}

// Item and window colors (MenuFrame.cpp).
extern TextColor gFocusedWindowColor;
extern const TextColor gUnfocusedWindowColor;

// The window color: lighter when focused.
static inline const TextColor& WindowColor(const MenuFrame* frame) {
    return *((frame->mFrameFlags & 1) ? &gFocusedWindowColor : &gUnfocusedWindowColor);
}

inline u8 PadHeld(PlayerPad* pad, int bit) {
    return IsPadUsable(pad) ? (gPads[pad->mPort].mButtons >> bit) & 1 : 0;
}

inline u8 PadRepeat(PlayerPad* pad, int bit) {
    return IsPadUsable(pad) ? (gPads[pad->mPort].mRepeat >> bit) & 1 : 0;
}

static inline int Max0(int v) {
    return v > 0 ? v : 0;
}

// A size built in place for an argument.
struct MenuSize : MenuPoint {
    MenuSize(u16 w, u16 h) {
        x = w;
        y = h;
    }
};

void MenuFrameScroll::Init(const MenuPoint& pos, const MenuGrid* grid, Menu* menu,
                           MenuStrategy* strategy) {
    MenuFrameRowCol::Init(pos, grid, menu, strategy);
    mLines = (mCount + mCols - 1) / mCols;
    mTop = 0;
    mPaging = 1;
    mWrap = 0;
    mBarInset = 16;
    mSmoothScroll = 1;
    mScrollStep = mFontSize / 3;
}

void MenuFrameScroll::GetRowCol(int* row, int* col, int index) {
    int cols = mCols;
    *row = index / cols - mTop;
    *col = index % cols;
}

int MenuFrameScroll::GetFirstItem() {
    int top = mTop + (mScrollY > 0.0f ? -1 : 0);
    return top * mCols;
}

void MenuFrameScroll::DrawCursor() {
    int row;
    int col;
    GetRowCol(&row, &col, mCursor);
    DrawArrow(MenuSize(mX + 8 + col * (mItemWidth + 16),
                       mY + 8 + mItemHeight * row + (mItemHeight - 20u) / 2));
}

void MenuFrameScroll::SetCursor(int cursor) {
    mCursor = cursor;
    int row;
    int col;
    GetRowCol(&row, &col, mCursor);
    if (row < 0) {
        mTop += row;
    }
    if (row >= mRows) {
        mTop += row - mRows + 1;
    }
}

int MenuFrameScroll::Input(PlayerPad* pad) {
    if (mMoveTimer != 0) {
        mMoveTimer--;
    }
    UpdateMenuScroll(this);
    int row;
    int col;
    u8 moved = false;
    u8 paged = false;
    u8 scrolled = false;
    GetRowCol(&row, &col, mCursor);
    int oldRow = row;
    int oldCol = col;
    if (PadRepeat(pad, 27)) {
        if (mTop + row == 0) {
            if (mWrap && PadHeld(pad, 27)) {
                mTop = Max0(mLines - mRows);
                row = Max0(mLines - 1 - mTop);
            }
        } else if (row > 0) {
            row--;
        } else if (mTop > 0) {
            mTop--;
            scrolled = true;
        }
        moved = true;
    } else if (PadRepeat(pad, 26)) {
        int& cur = row; // an alias of the cursor's row (read in the original as a value of its own)
        if (mLines - 1 == mTop + cur) {
            if (mWrap && PadHeld(pad, 26)) {
                mTop = 0;
                row = 0;
                mScrollY = 0.0f;
            }
        } else if (cur < mRows - 1) {
            cur++;
        } else if (mTop + mRows < mLines) {
            mTop++;
            scrolled = true;
        }
        moved = true;
    } else if (mPaging) {
        if (PadRepeat(pad, 24)) {
            if (col > 0) {
                col--;
            } else if (mTop == 0) {
                row = 0;
            } else {
                mTop -= mRows;
                if (mTop < 0) {
                    mTop = 0;
                }
            }
            paged = true;
            moved = true;
        } else if (PadRepeat(pad, 25)) {
            if (col < mCols - 1) {
                col++;
            } else if (mTop + mRows >= mLines) {
                row = mLines - mTop - 1;
                if (row < 0) {
                    row = 0;
                }
            } else {
                mTop += mRows;
                if (mTop + mRows > mLines) {
                    int top = mLines - mRows;
                    mTop = top < 0 ? 0 : top;
                }
            }
            paged = true;
            moved = true;
        }
    }
    if (moved) {
        s16 old = mCursor;
        mCursor = (row + mTop) * mCols + col;
        if (mCursor >= mCount) {
            int last = mCount - 1;
            mCursor = last < 0 ? 0 : last;
        }
        if (mTop > mCursor) {
            mTop = mCursor;
        }
        if (mCursor != old) {
            PlaySystemSound(4);
            if (!paged) {
                mMoveDY = oldRow - row;
                mMoveDX = oldCol - col;
                if (!scrolled) {
                    mMoveTimer = 2;
                }
                if (mMoveDY == 0) {
                    mScrollY = mCursor - old < 0 ? -mFontSize : mFontSize;
                }
            }
        }
    }
    return mStrategy ? mStrategy->Input(mCursor, pad) : 0;
}

void UpdateMenuScroll(MenuFrameScroll* frame) {
    if (!frame->mSmoothScroll) {
        return;
    }
    if (0.0f == frame->mScrollY) {
        return;
    }
    if (frame->mScrollY < 0.0f) {
        frame->mScrollY += frame->mScrollStep;
        if (frame->mScrollY >= 0.0f) {
            frame->mScrollY = 0.0f;
        }
    } else {
        frame->mScrollY -= frame->mScrollStep;
        if (frame->mScrollY <= 0.0f) {
            frame->mScrollY = 0.0f;
        }
    }
}

void MenuFrameScroll::SetCount(int count) {
    MenuFrameRowCol::SetCount(count);
    if (mRows >= mLines) {
        mTop = 0;
    }
    if (mTop > mCursor) {
        mTop = mCursor;
    }
    mLines = (mCount + mCols - 1) / mCols;
}

void MenuFrameScroll::Draw() {
    MenuFrameRowCol::Draw();
    if (mOpenTimer == 0 && MenuNeedsScrollBar(this)) {
        DrawWindowScrollBar(mRows, mLines, mTop, 1, &mX, WindowColor(this));
    }
}

bool MenuNeedsScrollBar(MenuFrameScroll* frame) {
    if (frame->mRows >= frame->mLines && frame->mTop == 0) {
        return false;
    }
    return true;
}

MenuFrameScroll::~MenuFrameScroll() {}
