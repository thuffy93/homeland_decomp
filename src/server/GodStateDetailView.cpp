// The god view's detail screen of a zone (GodState id 3): the zone's map
// scrolled after the cursor (or a picked creature), the creatures marked on
// it, a count of the players there, and the way back to the world or
// dungeon map. Names are placeholders.
// NONMATCHING: Scroll (81%), PickNext (77%), UpdateMarks (94%), Start
// (95%): register allocation (and the pool's 2.0/640 order); SetTarget and
// SetCursor (40%): the original converts and stores x before loading y.
#include "types.h"
#include "game/common.h"
#include "game/GodState.h"
#include "game/main/Frame.h"
#include "game/SCreature.h"
#include "game/main/Pad.h"

#define HANG() while (true) {}

// Unreferenced in this unit; kept as in the original (see HostRodata.h).
static const u32 sGodRodataMask[2] = {0xEC8B445E, 0xABAFAFB0};
static const u32 sRodataHead[2] = {0, 0};
static const u32 sRodataHead6[2] = {6, 0};

// The host units' unreferenced file statics (as in SerLoaderLinear).
static u32 sRed = 0xA40025FF;
static u32 sYellow = 0xFFD63FFF;
static u32 sGreen = 0x67CC67FF;
static u8 sUnkC = 1;
static f64 sUnk10 = 3.0;
static f64 sUnk18 = 0.5;

// The god view's map (unk_0A4860).
struct GodView {
    f32 mScaleX;
    f32 mScaleY;
    s16 mMinX;
    s16 mMinY;
    s16 mMaxX;
    s16 mMaxY;
    f32 mWidth;
    f32 mHeight;
    int mMap;
};
extern GodView lbl_4_bss_69588;
extern ScreenPos lbl_4_bss_695A4; // the scroll

// A creature as the god view keeps it (GodCreature.cpp).
class GodCreature {
public:
    /* 0x000 */ u16 mId;
    u8 unk2[2];
    /* 0x004 */ // vtable (data members are declared first)
    virtual void V08(int a);
    virtual void* Label();

    u8 unk8[0x1AC - 8];
    /* 0x1AC */ int m1AC;
    /* 0x1B0 */ f32 mX;
    /* 0x1B4 */ f32 mY;
    /* 0x1B8 */ f32 mDX;
    /* 0x1BC */ f32 mDY;
};

// A server zone (only the fields read here).
struct GodZone {
    u8 unk0[0x104];
    /* 0x104 */ int mMap;
    u8 unk108[0x510 - 0x108];
    /* 0x510 */ int mState; // 3: active
    u8 unk514[0x524 - 0x514];
    /* 0x524 */ int m524;
};

class GodStateDetailView : public GodState {
public:
    virtual void Update(GodSystem* owner);
    virtual void Enter(GodSystem* owner);
    virtual void Exit(GodSystem* owner);
    virtual void UpdateTexts();
    virtual void GetCursor(ScreenPos* out);
    virtual void SetCursor(const ScreenPos* pos);
    virtual int GetId();
    virtual void Cancel();

    void Start();
    void Frame1(GodSystem* owner);
    u8 Scroll(GodSystem* owner, PlayerPad* pad);
    void UpdateMarks(u16* marks);
    GodZone* Zone();
    int PickedValue();
    u8 SetZone(int zone);
    void FocusOn(u16* id);
    void SetTarget(const ScreenPos* pos, int value);
    void PickNext(u8 sound);

    /* 0x28 */ int mPhase; // 0: loading, 1: waiting, 2: shown
    /* 0x2C */ int mZone;
    /* 0x30 */ GodCreature* mPicked;
    /* 0x34 */ u16 mPickedId;
    /* 0x36 */ u16 mMarks[0x41];
    /* 0xB8 */ Frame* mCountText;
    /* 0xBC */ Frame* mWarnText;
    /* 0xC0 */ u16* mFocus;
    /* 0xC4 */ u8 mC4;
    /* 0xC5 */ s8 mFollowing;
};

static Vec2 sCursor(0.0f, 0.0f); // the cursor on the zone's map
static Vec2 sTarget;             // where to go back to
static s8 sHasTarget;

extern PlayerPad lbl_4_rodata_29E70; // the god's pad (previous unit)
extern const int lbl_4_rodata_266A0[]; // each map's world
struct MapInfo {
    u8 unk0[0xC];
    u32 mFile;
};
extern const MapInfo lbl_4_rodata_28930[];
extern int lbl_4_bss_5A158;


extern "C" {
u8 fn_80023CDC(void);
void fn_800232C8(void);
void fn_80023694(void (*done)(int a, int b, void* data));
void fn_8002EA54(int slot, void* data);
void fn_8002EAC8(int slot);
void fn_80031268(void);
void fn_80031240(int a);
void fn_80030E50(int a, int b, int c);
u32 fn_80015A68(int a);
void fn_80021EEC(int a, PlayerPad* pad);

void fn_80029A78(int screen, int a, int b, int c, int d, int e);
void fn_8001B56C(int value, char* out);
GodZone* fn_4_57FA4(int zone);
void fn_4_96DD0(int zone);
s16 fn_4_96DF8(int map);
void fn_4_97D98(void);
void fn_4_97DE4(void);
u16 fn_4_97384(GodCreature* c);
void fn_4_97F6C(void);
GodCreature* fn_4_980C8(u16 id);
GodCreature* fn_4_98170(const ScreenPos* pos);
void fn_4_981F8(void);
void fn_4_98270(void);
void fn_4_98450(GodCreature* c);
u8 fn_4_99340(void);
void fn_4_99B40(GodStateDetailView* s);
void fn_4_99C88(GodStateDetailView* s);
int fn_4_E6C7C(void);
}
extern "C" char* strcpy(char* dst, const char* src);
extern "C" char* strcat(char* dst, const char* src);
extern "C" u32 strlen(const char* s);
extern "C" int memcmp(const void* a, const void* b, u32 n);
extern "C" void* memcpy(void* dst, const void* src, u32 n);
void GodShowMap(int map);
void GodHide();
void EffectTick();
void fn_4_A5CDC(const Vec2* pos, ScreenPos* out);
extern "C" void fn_4_A5CDC(const Vec2* pos, ScreenPos* out);

void GodStateDetailView::Enter(GodSystem* owner) {
    mPhase = 0;
    mNext = 0;
    sHasTarget = 0;
    mC4 = 0;
    mWarnText = 0;
    mCountText = 0;
}

static void OnMapLoaded(int a, int b, void* data);

void GodStateDetailView::Update(GodSystem* owner) {
    switch (mPhase) {
    case 0:
        if (fn_80023CDC()) {
            fn_800232C8();
            fn_4_96DD0(mZone);
            fn_80023694(OnMapLoaded);
            mPhase = 1;
        }
        break;
    case 1:
        break;
    default:
        Tick();
        Frame1(owner);
        break;
    }
}

// The zone's map file is in.
static void OnMapLoaded(int a, int b, void* data) {
    fn_8002EA54(0x45, data);
    ((GodStateDetailView*)gActingList.mCurrent)->Start();
}

// Keeps the scroll inside the map with the cursor centered.
static inline void ScrollToCursor(GodView* v, ScreenPos* sc) {
    sc->x = sCursor.x - 160.0f * (v->mWidth / v->mScaleX);
    sc->y = sCursor.y - 120.0f * (v->mHeight / v->mScaleY);
    if (sc->x < v->mMinX) {
        sc->x = v->mMinX;
    }
    if (sc->y < v->mMinY) {
        sc->y = v->mMinY;
    }
    f32 w = 640.0f * v->mWidth / (2.0f * v->mScaleX);
    if ((f32)sc->x + w > (f32)v->mMaxX) {
        sc->x = (f32)v->mMaxX - w;
    }
    f32 h = 480.0f * v->mHeight / (2.0f * v->mScaleY);
    if ((f32)sc->y + h > (f32)v->mMaxY) {
        sc->y = (f32)v->mMaxY - h;
    }
}

void GodStateDetailView::Start() {
    mPhase = 2;
    fn_4_97D98();
    GodState::Enter(&gActingList);
    GodShowMap(mZone);
    fn_80031268();
    fn_80030E50(0, 1, 5);
    for (int i = 0; i < 0x41; i++) {
        mMarks[i] = 0xFFFF;
    }
    UpdateMarks(mMarks);
    mPicked = 0;
    ScreenPos* sc = &lbl_4_bss_695A4;
    GodView* v = &lbl_4_bss_69588;
    if (sHasTarget) {
        sCursor = sTarget;
        FocusOn(mFocus);
        sHasTarget = 0;
    } else {
        sCursor.x = (f32)v->mMinX + v->mWidth * 0.5f;
        sCursor.y = (f32)v->mMinY + v->mHeight * 0.5f;
        PickNext(0);
    }
    ScrollToCursor(v, sc);
    mFollowing = 0;
}

static const u8 sFrameHidden[1] = {0x20};

// A frame of the screen.
void GodStateDetailView::Frame1(GodSystem* owner) {
    if (fn_4_99340()) {
        return;
    }
    GodZone* zone = fn_4_57FA4(mZone);
    if (zone == 0 || zone->mState != 3) {
        Cancel();
        return;
    }
    UpdateMarks(mMarks);
    if (!mFollowing) {
        if (Scroll(owner, &lbl_4_rodata_29E70)) {
            return;
        }
    } else {
        u8 b;
        if (fn_80022DE0(&lbl_4_rodata_29E70)) {
            b = (lbl_8030A138[lbl_4_rodata_29E70.mPort].mButtons >> 10) & 1;
        } else {
            b = 0;
        }
        if (b) {
            PickNext(1);
        }
    }
    if (fn_80015A68(*(int*)((u8*)owner + 0x1BC)) == 0 && !mFollowing && zone->mMap != 0x104) {
        fn_4_99C88(this);
    }
    fn_4_981F8();
    EffectTick();
    if (mPicked != 0 && mPicked->Label() && mPickedId == fn_4_97384(mPicked)) {
        Vec2 pos;
        pos.x = mPicked->mX;
        pos.y = mPicked->mY;
        ScreenPos sp;
        fn_4_A5CDC(&pos, &sp);
        ShowLabel(mPicked->Label(), sp);
        *(int*)((u8*)mFrame + 0x120) = mPicked->m1AC;
        return;
    }
    mFrame->mFlags |= sFrameHidden[0];
    *(int*)((u8*)mFrame + 0x120) = 0;
}

static inline s8 PadX(PlayerPad* pad) {
    return fn_80022DE0(pad) ? lbl_8030A138[pad->mPort].mStickX : 0;
}

static inline s8 PadY(PlayerPad* pad) {
    return fn_80022DE0(pad) ? (s8)lbl_8030A138[pad->mPort].unk3[0] : 0;
}

static inline u8 PadButton(PlayerPad* pad, int bit) {
    return fn_80022DE0(pad) ? (lbl_8030A138[pad->mPort].mButtons >> bit) & 1 : 0;
}

// Moves the cursor with the stick (the scroll follows it to the edges) and
// picks the creature under it.
u8 GodStateDetailView::Scroll(GodSystem* owner, PlayerPad* pad) {
    u8 keep = 0;
    int owner1BC = *(int*)((u8*)owner + 0x1BC);
    if (fn_80015A68(owner1BC) == 0 || mFollowing) {
        int ox = sCursor.x;
        int oy = sCursor.y;
        if (fn_80015A68(*(int*)((u8*)owner + 0x1BC)) == 0) {
            fn_80021EEC(1, pad);
        }
        fn_80022DE0(pad);
        f32 dx = 0.05f * (f32)PadX(pad);
        f32 dy = 0.05f * (f32)PadY(pad);
        if (0.0f == dx && 0.0f == dy) {
            if (mPicked != 0) {
                keep = 1;
            }
        } else {
            sCursor.y -= dy;
            sCursor.x += dx;
        }
        f32 kx = 2.0f * lbl_4_bss_69588.mScaleX;
        f32 ky = 2.0f * lbl_4_bss_69588.mScaleY;
        s16 sx = kx * (sCursor.x - (f32)lbl_4_bss_695A4.x) / lbl_4_bss_69588.mWidth;
        s16 sy = ky * (sCursor.y - (f32)lbl_4_bss_695A4.y) / lbl_4_bss_69588.mHeight;
        if ((f32)sx <= 64.0f) {
            lbl_4_bss_695A4.x = (f32)lbl_4_bss_695A4.x - lbl_4_bss_69588.mWidth * (64.0f - (f32)sx) / kx;
            if (lbl_4_bss_695A4.x < lbl_4_bss_69588.mMinX) {
                lbl_4_bss_695A4.x = lbl_4_bss_69588.mMinX;
                if (sx < 0) {
                    sCursor.x = ox;
                }
            }
        }
        if ((f32)sy <= 64.0f) {
            lbl_4_bss_695A4.y = (f32)lbl_4_bss_695A4.y - lbl_4_bss_69588.mHeight * (64.0f - (f32)sy) / ky;
            if (lbl_4_bss_695A4.y < lbl_4_bss_69588.mMinY) {
                lbl_4_bss_695A4.y = lbl_4_bss_69588.mMinY;
                if (sy < 0) {
                    sCursor.y = oy;
                }
            }
        }
        if ((f32)sx >= 576.0f) {
            f32 w = 640.0f * lbl_4_bss_69588.mWidth / kx;
            lbl_4_bss_695A4.x = (f32)lbl_4_bss_695A4.x + lbl_4_bss_69588.mWidth * ((f32)sx - 576.0f) / kx;
            if ((f32)lbl_4_bss_695A4.x + w > (f32)lbl_4_bss_69588.mMaxX) {
                lbl_4_bss_695A4.x = (f32)lbl_4_bss_69588.mMaxX - w;
                if ((f32)sx > 640.0f) {
                    sCursor.x = ox;
                }
            }
        }
        if ((f32)sy >= 416.0f) {
            f32 h = 480.0f * lbl_4_bss_69588.mHeight / ky;
            lbl_4_bss_695A4.y = (f32)lbl_4_bss_695A4.y + lbl_4_bss_69588.mHeight * ((f32)sy - 416.0f) / ky;
            if ((f32)lbl_4_bss_695A4.y + h > (f32)lbl_4_bss_69588.mMaxY) {
                lbl_4_bss_695A4.y = (f32)lbl_4_bss_69588.mMaxY - h;
                if ((f32)sy > 480.0f) {
                    sCursor.y = oy;
                }
            }
        }
    } else if (mPicked != 0) {
        keep = 1;
    }
    if (fn_80015A68(*(int*)((u8*)owner + 0x1BC)) == 0) {
        fn_80021EEC(1, pad);
        if (PadButton(pad, 8)) {
            if (Zone()->mMap != 0x104) {
                fn_4_99B40(this);
            }
        } else if (PadButton(pad, 10)) {
            PickNext(1);
        }
    }
    if (!keep) {
        ScreenPos p;
        p.x = sCursor.x;
        p.y = sCursor.y;
        mPicked = fn_4_98170(&p);
        if (mPicked != 0) {
            mPickedId = fn_4_97384(mPicked);
            fn_4_98450(mPicked);
        } else {
            mPickedId = 0xFFFF;
        }
    } else if (mPicked != 0) {
        if (mPickedId == fn_4_97384(mPicked)) {
            Vec2 d(mPicked->mDX, mPicked->mDY);
            sCursor.x += d.x;
            sCursor.y += d.y;
        } else {
            mPicked = 0;
        }
    }
    return 0;
}

static void OnCancelDone(int a, int b, void* data);

// Back to the map the zone is on.
void GodStateDetailView::Cancel() {
    FadeOut(OnCancelDone);
    fn_80031240(5);
    mNext = 5;
}

static void OnCancelDone(int a, int b, void* data) {
    GodSystem* sys = &gActingList;
    GodStateDetailView* self = (GodStateDetailView*)sys->mCurrent;
    GodZone* zone = fn_4_57FA4(self->mZone);
    if (zone != 0 && fn_4_96DF8(self->mZone) == 2) {
        GodStateDungeonView* s = new (sys) GodStateDungeonView;
        lbl_4_bss_5A158 = lbl_4_rodata_266A0[zone->mMap];
        sys->Change(s);
    } else {
        GodStateWorldView* s = new (sys) GodStateWorldView;
        sys->Change(s);
    }
}

static const u8 sFrameHidden2[1] = {0x40};

void GodStateDetailView::Exit(GodSystem* owner) {
    fn_8002EAC8(0x45);
    GodHide();
    GodState::Exit(owner);
    fn_4_97DE4();
    if (mCountText != 0) {
        mCountText->mFlags |= sFrameHidden2[0];
    }
    if (mWarnText != 0) {
        mWarnText->mFlags |= sFrameHidden2[0];
    }
}

// (Shift-JIS) "hitori", "futari", "nin", " (are here).", "event".
#define sTextOne "\x82\xd0\x82\xc6\x82\xe8"
#define sTextTwo "\x82\xd3\x82\xbd\x82\xe8"
#define sTextMany "\x82\xc9\x82\xf1"
#define sTextHere " \x82\xa9\x82\xad\x82\xea\x82\xc4\x82\xa2\x82\xdc\x82\xb7\x81\x42"
#define sTextWarn "\x83\x43\x83\x78\x83\x93\x83\x67\x92\x86"

// The count of the players in the zone's world, and a warning.
void GodStateDetailView::UpdateTexts() {
    GodZone* zone = fn_4_57FA4(mZone);
    if (zone == 0) {
        return;
    }
    fn_4_98270();
    int map = zone->mMap;
    int count = 0;
    int world = lbl_4_rodata_266A0[map];
    if (fn_4_96DF8(map) != 2) {
        for (int i = 0; i < 0x146; i++) {
            if (world == lbl_4_rodata_266A0[i]) {
                GodZone* z = fn_4_57FA4(i);
                if (z != 0) {
                    if (z == zone) {
                        fn_4_E6C7C();
                    } else {
                        count += fn_4_E6C7C();
                    }
                }
            }
        }
        char text[0x64];
        if (count != 0) {
            if (count == 1) {
                strcpy(text, sTextOne);
            } else if (count == 2) {
                strcpy(text, sTextTwo);
            } else {
                fn_8001B56C(count, text);
                strcat(text, sTextMany);
            }
            strcat(text, sTextHere);
            if (strlen(text) >= 0x64) {
                HANG();
            }
            if (mCountText != 0) {
                mCountText->SetCode((int)text);
            } else {
                mCountText = new FrameText(0x1A4, 0x172, text);
            }
            mCountText->Move(0x26C - (mCountText->mRight - mCountText->mX), 0x172);
        } else if (mCountText != 0) {
            mCountText->mFlags |= sFrameHidden2[0];
            mCountText = 0;
        }
    }
    if (zone->m524 != 0) {
        if (mWarnText != 0) {
            mWarnText->SetCode((int)sTextWarn);
            return;
        }
        mWarnText = new FrameText(0x50, 0x50, sTextWarn);
        return;
    }
    if (mWarnText != 0) {
        mWarnText->mFlags |= sFrameHidden2[0];
        mWarnText = 0;
    }
}

// The zone's creatures' slots, in table order.
static inline void** FirstSlot(ZoneTable& t) {
    void** p = t.mSlots;
    while (*p == 0 && ++p < t.mSlots + 0x41) {
    }
    return p;
}

static inline void** NextSlot(ZoneTable& t, void** p) {
    while (*++p == 0 && p < t.mSlots + 0x41) {
    }
    return p;
}

// The marks of the zone's creatures that show (their ids): the ones gone
// lose their mark, the new ones get one.
void GodStateDetailView::UpdateMarks(u16* marks) {
    u16 now[0x41];
    for (int i = 0; i < 0x41; i++) {
        now[i] = 0xFFFF;
    }
    int n = 0;
    GodZone* zone = fn_4_57FA4(mZone);
    if (zone != 0) {
        ZoneTable t = ((SZone*)zone)->Collect(0, 0);
        for (void** p = FirstSlot(t); p < t.mSlots + 0x41; p = NextSlot(t, p)) {
            u8* c = (u8*)*p;
            if (*(void**)(c + 0x110) == 0) {
                HANG();
            }
            u32 flags = *(u16*)(c + 4);
            if ((flags & 0x20) || (flags & 0x10) || (flags & 0x40) || (flags & 0x80)) {
                now[n++] = *(u16*)c;
            }
        }
    }
    if (n > 0x41) {
        HANG();
    }
    if (memcmp(marks, now, sizeof(now)) == 0) {
        return;
    }
    for (int i = 0; i < n; i++) {
        int j;
        for (j = 0; j < 0x41; j++) {
            if (now[i] == marks[j]) {
                marks[j] = 0xFFFF;
                break;
            }
        }
        if (j == 0x41) {
            ((SZone*)zone)->Find(now[i]);
            fn_4_97F6C();
        }
    }
    for (int i = 0; i < 0x41; i++) {
        if (marks[i] != 0xFFFF) {
            if (mPickedId == marks[i]) {
                mPicked = 0;
            }
            GodCreature* c = fn_4_980C8(marks[i]);
            if (c != 0) {
                c->V08(1);
            }
        }
    }
    memcpy(marks, now, sizeof(now));
}

GodZone* GodStateDetailView::Zone() {
    return fn_4_57FA4(mZone);
}

int GodStateDetailView::PickedValue() {
    if (mPicked != 0) {
        return mPicked->m1AC;
    }
    return 0;
}

u8 GodStateDetailView::SetZone(int zone) {
    if (lbl_4_rodata_28930[zone].mFile == 0xFFFFFFFF) {
        return 0;
    }
    mZone = zone;
    return 1;
}

void GodStateDetailView::FocusOn(u16* id) {
    fn_4_98450(fn_4_980C8(*id));
}

void GodStateDetailView::SetTarget(const ScreenPos* pos, int value) {
    sTarget.x = pos->x;
    sTarget.y = pos->y;
    mFocus = (u16*)value;
    sHasTarget = 1;
}

// Picks the next marked creature after the picked one and centers on it.
void GodStateDetailView::PickNext(u8 sound) {
    GodCreature* old = mPicked;
    GodZone* zone = fn_4_57FA4(mZone);
    if (zone == 0) {
        return;
    }
    if (zone->mState == 3) {
    u16 cur = 0xFFFF;
    if (mPicked != 0) {
        cur = fn_4_97384(mPicked);
    }
    u16* first = 0;
    u8 found = 0;
    u8 passed = 0;
    ZoneTable t = ((SZone*)zone)->Collect(0, 0);
    for (void** p = FirstSlot(t); p < t.mSlots + 0x41; p = NextSlot(t, p)) {
        u8* c = (u8*)*p;
        if (*(void**)(c + 0x110) == 0) {
            HANG();
        }
        s8 f = c[0x21];
        if ((*(u16*)(c + 4) & 0x10) && !((f >> 4) & 1) && !(f & 0x20) && !(f & 0x40)) {
            if (first == 0) {
                first = (u16*)c;
            }
            if (cur == 0xFFFF) {
                mPicked = fn_4_980C8(*(u16*)c);
                found = 1;
                break;
            }
            if (passed) {
                mPicked = fn_4_980C8(*(u16*)c);
                found = 1;
                break;
            }
            if (cur == *(u16*)c) {
                passed = 1;
            }
        }
    }
    if (!found && first != 0) {
        mPicked = fn_4_980C8(*first);
    }
    if (mPicked != 0) {
        Vec2 at(mPicked->mX, mPicked->mY);
        ScreenPos p;
        p.x = at.x;
        p.y = at.y - 0.3;
        SetTarget(&p, PickedValue());
        sHasTarget = 1;
        sCursor = sTarget;
        FocusOn(mFocus);
        sHasTarget = 0;
        ScrollToCursor(&lbl_4_bss_69588, &lbl_4_bss_695A4);
        if (sound && old != mPicked) {
            fn_80029A78(0x21A, 0x64, 0x40, 0, 0, 0);
        }
    }
    }
}

void GodStateDetailView::GetCursor(ScreenPos* out) {
    out->x = sCursor.x;
    out->y = sCursor.y;
}

void GodStateDetailView::SetCursor(const ScreenPos* pos) {
    sCursor.x = pos->x;
    sCursor.y = pos->y;
}

int GodStateDetailView::GetId() {
    return 3;
}
