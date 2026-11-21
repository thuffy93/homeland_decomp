// The spiral menu's window (client and alone): its items on a spiral
// that turns to the selection (stick directions pick the item that way),
// fading in and out, with the selection's help in a box. Placeholder
// names.
// NONMATCHING: draft (the per-item draw, fn_3_7A18, is still to write).
#include "game/RelMenu.h"
#include "game/main/Pad.h"
#include "game/common.h"
#ifdef MODULE_ALONE
#include "alone/MenuFrameSpiral.h"
#endif

// The help box's window style (passed to the window drawer).
static const u32 sHelpStyle[2] = {0xEBEBEBE6, 0x10101010};

extern "C" {
double ceil(double x);
double floor(double x);
s8 fn_80022B54(s8 dir);                 // the stick's direction, repeating (main.dol)
s8 fn_80022A9C(s8 dir, PlayerPad* pad); // the d-pad's
void fn_8002FF78();
void fn_8002F108();
void fn_8002FFD4();
void fn_8002FC38();
void fn_8002FA24(int a, int b);
void fn_80030228(f32* uv, int a, const void* rect); // a texture rectangle's UVs
void fn_8000B180(f32 t, const void* style, int a, const void* rect); // a window
int fn_8002D72C(const char* text);
int fn_8002DF28(s16 x, s16 y, int color, const char* format, ...);
void GXSetVtxAttrFmt(int fmt, int attr, int cnt, int type, int frac);
void GXSetBlendMode(int type, int src, int dst, int op);
void GXSetChanMatColor(int chan, Color color);
void GXSetTevOp(int stage, int mode);
void PSMTXTrans(f32 m[3][4], f32 x, f32 y, f32 z);
void PSMTXRotRad(f32 m[3][4], char axis, f32 rad);
void PSMTXConcat(const f32 a[3][4], const f32 b[3][4], f32 out[3][4]);
void PSMTXMultVecArray(const f32 m[3][4], const Vec3* src, Vec3* dst, u32 count);
extern s16 lbl_804D7CDC;
extern s16 lbl_804D7CE6;
extern Color lbl_804D5C8C;
s16 lbl_3_data_4E68 = 4; // the frames a choice takes to close
}
f32 GetDirAngle(s8 dir);

// A spiral menu's entry (its default methods are this unit's).
class MenuItemSpiral {
public:
    /* 0x0 */ int m0;

    virtual const char* GetLabel(void* user) = 0;
    virtual Color GetColor(void* user);
    virtual int IsEnabled(void* user);
    virtual int Run(void* user, Menu* menu) = 0;
    virtual const char* GetHelp(void* user);
};

typedef int (*SpiralCallback)(void* user, Menu* menu);

// The spiral's items.
struct SpiralLayout {
    u32 mCount;
    MenuItemSpiral** mItems;
    SpiralCallback mOnCancel;
};

class MenuFrameSpiral : public MenuFrame {
public:
    void Init(const void* center, void* user, void* layout, Menu* menu, int a, int b);
    virtual ~MenuFrameSpiral() {}
    virtual void Draw();
    virtual int Input(PlayerPad* pad);

    /* 0x44 */ u32 mCount;
    /* 0x48 */ MenuItemSpiral** mItems;
    /* 0x4C */ SpiralCallback mOnCancel;
    /* 0x50 */ void* mUser;
    /* 0x54 */ int mState; // 0, 1 opening, 2 open, 3 closing, 4 closed
    /* 0x58 */ u32 mSel;
    /* 0x5C */ f32 mAngle;
    /* 0x60 */ int mChosen; // -1: cancelled
    /* 0x64 */ f32 mPos;    // eased toward mSel
    /* 0x68 */ s16 mHelpX;
    /* 0x6A */ s16 mHelpY;
    /* 0x6C */ s16 mTimer;
    /* 0x6E */ s16 mFadeIn[8];
    /* 0x7E */ s16 mFadeOut[8];
    /* 0x90 */ int mInState[8];
    /* 0xB0 */ int mOutState[8];
    /* 0xD0 */ s8 mDir;
};

extern "C" {
void fn_3_7A18(MenuFrameSpiral* f, u32 i);
int fn_3_8530(u32 from, u32 to);
}

static inline u32 Slot(int k) {
    return (12 - (k & 7)) & 7;
}

void MenuFrameSpiral::Init(const void* center, void* user, void* layout, Menu* menu, int a, int b) {
    MenuFrame::Init(*(const MenuPoint*)center, MenuPoint(0, 0), menu, 0, 0x19);
    const SpiralLayout* l = (const SpiralLayout*)layout;
    mPadMode = 1;
    mUser = user;
    mCount = l->mCount;
    mItems = l->mItems;
    mOnCancel = l->mOnCancel;
    mState = 1;
    mTimer = 0;
    mSel = a;
    mAngle = 0.7853982f * (u32)((12 - (mSel & 7)) & 7);
    mDir = -1;
    mPos = (u32)mSel;
    mHelpX = ((const s16*)b)[0];
    mHelpY = ((const s16*)b)[1];
    for (int i = 0; i < 8; i++) {
        mInState[i] = 0;
        mOutState[i] = 0;
    }
    if (mSel >= mCount) {
        while (true) {
        }
    }
}

int MenuFrameSpiral::Input(PlayerPad* pad) {
    s8 dir = fn_80022B54(mDir);
    if (dir == -1) {
        dir = fn_80022A9C(mDir, pad);
    }
    mDir = dir;
    switch (mState) {
    case 0:
        if (++mTimer >= 6) {
            mState = 2;
        }
        break;
    case 1:
        if (++mTimer >= 4) {
            mState = 2;
        }
        break;
    case 2:
        if (PadConfirmHeld(pad)) {
            if (mItems[mSel]->IsEnabled(mUser)) {
                fn_80029D18(0x10);
                mChosen = mSel;
                mState = 3;
                lbl_3_data_4E68 = 0;
                mTimer = 0;
            } else {
                fn_80029D18(0x12);
            }
        } else if (PadCancelHeld(pad)) {
            fn_80029D18(3);
            mChosen = -1;
            mState = 3;
            lbl_3_data_4E68 = 0;
            mTimer = 0;
        }
        if (mState == 2) {
            if (dir != -1 && dir % 2 != 0) {
                while (true) {
                }
            }
            if (dir != -1) {
                int step = fn_3_8530(mSel, (12 - dir / 2) & 7);
                u32 sel = mSel;
                int to = sel + step;
                if (step != 4 && to >= -1 && to <= (int)mCount) {
                    int last = mCount - 1;
                    int c = to < last ? to : last;
                    u32 clamped = c > 0 ? c : 0;
                    if (sel != clamped) {
                        fn_80029D18(4);
                        mSel = clamped;
                    }
                }
            }
            break;
        }
        if (lbl_3_data_4E68 > 0) {
            break;
        }
    case 3:
        if (++mTimer >= lbl_3_data_4E68) {
            mState = 4;
            mAngle = GetDirAngle((mSel & 7) << 1);
            int r;
            if (mChosen != -1) {
                r = mItems[mChosen]->Run(mUser, mMenu);
            } else if (mOnCancel) {
                r = mOnCancel(mUser, mMenu);
            } else {
                r = 1;
            }
            if (r) {
                return r;
            }
        }
        break;
    case 4:
        mState = 1;
        mTimer = 0;
        break;
    }
    f32 old = mPos;
    f32 d = (f32)mSel - old;
    if ((f32)__fabs(d) > 0.22222222f) {
        mPos = old + 0.5f * d;
    } else {
        mPos = (f32)mSel;
    }
    for (int i = 0; i < 8; i++) {
        switch (mInState[i]) {
        case 1:
            if (--mFadeIn[i] <= 0) {
                mInState[i] = 0;
            }
            break;
        case 2:
            if (++mFadeIn[i] >= 4) {
                mInState[i] = 0;
            }
            break;
        }
        switch (mOutState[i]) {
        case 1:
            if (--mFadeOut[i] <= 0) {
                mOutState[i] = 0;
            }
            break;
        case 2:
            if (++mFadeOut[i] >= 4) {
                mOutState[i] = 0;
            }
            break;
        }
    }
    if (d > 0.0f) {
        int from = (f32)ceil(5.0f + old);
        int to = (f32)ceil(5.0f + mPos);
        for (int k = from; k < to; k++) {
            u32 s = Slot(k);
            mOutState[s] = 1;
            mFadeOut[s] = 3;
        }
        from = (f32)ceil(old - 3.0f);
        to = (f32)ceil(mPos - 3.0f);
        for (int k = from; k < to; k++) {
            u32 s = Slot(k);
            mInState[s] = 2;
            mFadeIn[s] = 1;
        }
        f32 lo = floor(old);
        int hi = (f32)floor(mPos);
        for (int k = 1.0f + lo; k <= hi; k++) {
            u32 s = Slot(k);
            mInState[s] = 0;
            mOutState[s] = 0;
        }
    } else if (d < 0.0f) {
        int from = (f32)floor(mPos - 3.0f);
        int to = (f32)floor(old - 3.0f);
        for (int k = from; k < to; k++) {
            u32 s = Slot(k);
            mInState[s] = 1;
            mFadeIn[s] = 3;
        }
        from = (f32)floor(5.0f + mPos);
        to = (f32)floor(5.0f + old);
        for (int k = from; k < to; k++) {
            u32 s = Slot(k);
            mOutState[s] = 2;
            mFadeOut[s] = 1;
        }
        f32 lo = ceil(mPos);
        f32 hi = ceil(old);
        for (int k = lo; k <= (int)(hi - 1.0f); k++) {
            u32 s = Slot(k);
            mInState[s] = 0;
            mOutState[s] = 0;
        }
    }
    f32 angle = 3.1415927f - 0.7853982f * mPos;
    while (angle < 0.0f) {
        angle += 6.2831855f;
    }
    while (angle > 6.2831855f) {
        angle -= 6.2831855f;
    }
    mAngle = angle;
    return 0;
}

int MenuItemSpiral::IsEnabled(void* user) {
    return 1;
}

// A texture rectangle (built at first use).
struct SpiralRect {
    SpiralRect(int x0, int y0, int x1, int y1) : mX0(x0), mY0(y0), mX1(x1), mY1(y1) {}
    int mX0;
    int mY0;
    int mX1;
    int mY1;
};

struct HelpRect {
    int mX0;
    int mY0;
    int mX1;
    int mY1;
};

static const Vec3 sCursor[4] = {
    Vec3(20.0f, 50.0f, 0.0f), Vec3(-20.0f, 50.0f, 0.0f), Vec3(-20.0f, 18.0f, 0.0f), Vec3(20.0f, 18.0f, 0.0f)};

#define WGPIPE (*(volatile f32*)0xCC008000)

void MenuFrameSpiral::Draw() {
    if (mState == 4) {
        return;
    }
    static SpiralRect sCursorRect(0x38, 0x98, 0x60, 0xB8);
    fn_8002FF78();
    for (int i = mCount - 1; i >= 0; i--) {
        fn_3_7A18(this, i);
    }
    Vec3 quad[4];
    for (int i = 0; i < 4; i++) {
        quad[i] = sCursor[i];
    }
    Color color = COLOR_WHITE;
    switch (mState) {
    case 0:
        color.a = 255.0f * (mTimer / 6.0f);
        break;
    case 1:
        color.a = 255.0f * (mTimer * 0.25f);
        break;
    case 3:
        color.a = 255.0f * (1.0f - mTimer / (f32)lbl_3_data_4E68);
        break;
    }
    f32 m[3][4];
    PSMTXTrans(m, mX, mY, 0.0f);
    f32 r[3][4];
    PSMTXRotRad(r, 'z', -mAngle);
    PSMTXConcat(m, r, m);
    PSMTXMultVecArray(m, quad, quad, 4);
    fn_8002F108();
    GXSetVtxAttrFmt(0, 9, 0, 4, 0);
    GXSetBlendMode(1, 4, 5, 0);
    GXSetChanMatColor(4, color);
    GXSetTevOp(0, 0);
    f32 t[4];
    fn_80030228(t, 3, &sCursorRect);
    f32 uv[4];
    uv[0] = t[0];
    uv[1] = t[1];
    uv[2] = t[2];
    uv[3] = t[3];
    fn_8002FA24(1, 3);
    WGPIPE = quad[0].x;
    WGPIPE = quad[0].y;
    WGPIPE = uv[0];
    WGPIPE = uv[1];
    WGPIPE = quad[1].x;
    WGPIPE = quad[1].y;
    WGPIPE = uv[2];
    WGPIPE = uv[1];
    WGPIPE = quad[2].x;
    WGPIPE = quad[2].y;
    WGPIPE = uv[2];
    WGPIPE = uv[3];
    WGPIPE = quad[3].x;
    WGPIPE = quad[3].y;
    WGPIPE = uv[0];
    WGPIPE = uv[3];
    fn_8002FC38();
    const char* help = mItems[mSel]->GetHelp(mUser);
    if (mHelpX < 0 || mHelpY < 0 || !help) {
        return;
    }
    f32 shown = 1.0f;
    switch (mState) {
    case 0:
        shown = (mTimer + 1) / 6.0f;
        break;
    case 1:
        shown = (mTimer + 1) * 0.25f;
        break;
    case 3:
        if (lbl_3_data_4E68 > 0) {
            shown = (f32)(lbl_3_data_4E68 - mTimer) / (f32)lbl_3_data_4E68;
        }
        break;
    }
    lbl_804D7CDC = 0x140;
    lbl_804D7CE6 = 2;
    f32 w = fn_8002D72C(help) + 0x10;
    HelpRect box;
    box.mX0 = mHelpX;
    box.mY0 = mHelpY;
    box.mY1 = mHelpY + (int)36.0f;
    box.mX1 = mHelpX + (int)w;
    fn_8002F108();
    fn_8000B180(shown, sHelpStyle, 0, &box);
    if (1.0f == shown) {
        fn_8002FFD4();
        GXSetChanMatColor(4, lbl_804D5C8C);
        lbl_804D7CDC = 0x140;
        lbl_804D7CE6 = 2;
        fn_8002DF28(box.mX0 + 8, box.mY0 + 8, 0, help);
    }
}

const char* MenuItemSpiral::GetHelp(void* user) {
    return 0;
}

Color MenuItemSpiral::GetColor(void* user) {
    return COLOR_WHITE;
}

// The shortest way round from one slot to another (-3..4).
extern "C" int fn_3_8530(u32 from, u32 to) {
    int d = (to & 7) - (from & 7);
    if (d <= -4) {
        return d + 8;
    }
    return d + (d >= 4 ? -8 : 0);
}
