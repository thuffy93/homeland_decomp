// Picking a technique's targets (client and alone): the targets its filter
// allows, aimed with the stick or stepped through, marked with spinning
// models round the player. The state is a block of the player's data.
// Placeholder names.
// NONMATCHING: draft.
#include "game/CCreature.h"
#include "game/StateCC.h"
#include "game/TargetFilter.h"
#include "game/Camera.h"
#include "game/Angle.h"
#include "game/main/Pad.h"
#include "game/common.h"
#ifdef MODULE_ALONE
#include "alone/unk_055370.h"
#endif

#define PF(p, T, off) (*(T*)((u8*)(p) + (off)))

struct TFHSubstNodeTransform;
struct PlayerData;

extern "C" {
double asin(double x);
double sin(double x);
double cos(double x);
double pow(double x, double y);
ModelSkeleton* fn_80036FB8(u32 id, void* buffer, int size, int align); // loads a model (main.dol)
int fn_80037130(ModelSkeleton* model);
void fn_800370C8(ModelSkeleton* model);                         // frees a model
void* fn_80037250(int id, void* buffer, int size, int align);   // loads an animation
void fn_800373BC(void* anim);
void fn_80037360(void* anim);                                   // frees an animation
void fn_800322AC(void* anim, ModelSkeleton* model);
void fn_8003A888(ModelSkeleton* model, int mode);
void fn_8003A8D0(ModelSkeleton* model, Color color);
void* fn_8001983C(void* table, u16 id); // the object with an ID (main.dol)
f32 fn_800227C8(s8 x, s8 y);            // the stick's angle (main.dol)
f32 fn_80022840(s8 x, s8 y);            // how far the stick is pushed (main.dol)
void fn_800088D0(Vec2* pos, const f32* angle, f32 distance);
Vec3* fn_80008E84(Vec3* out, const Vec2* pos);
int fn_3_84D7C(int technique);                     // its target filter
ModelSkeleton* fn_3_37C64(PlayerData* data);       // the HUD's aim model
void fn_3_37D34(PlayerData* data);
extern u8 gObjectTable[];
extern const u32 lbl_3_rodata_367D4;               // a float text colour
extern const char* const lbl_3_rodata_26EF4;       // "no target"
}
f32 CreatureDistance(CCreature* a, CCreature* b);
void AngleBetween(f32* angle, CCreature* from, CCreature* to);
f32 NormalizeAngle(f32 angle);
u8 CanControlCamera(CCreature* creature);
// Angle::Distance (main.dol; not declared in Angle.h).
extern "C" f32 Distance__5AngleCFRC5Angle(const Angle* a, const Angle* b);
static inline f32 AngleDistance(const Angle& a, const Angle& b) {
    return Distance__5AngleCFRC5Angle(&a, &b);
}

struct TFHSubstNodeTransform {
    u8 unk0[0x20];
    Vec3 mPos;
    u8 unk2C[0xC];
    Vec3 mScale;
    u8 unk44[0x110 - 0x44];
    u8 mVisible;
};

static inline TFHSubstNodeTransform* Root(ModelSkeleton* model) {
    return model->mBones ? (TFHSubstNodeTransform*)model->mBones[0] : 0;
}

struct ObjectRange {
    ObjectRange(Camera* area);
    void Next();

    CCreature** mBegin;
    CCreature** mEnd;
    CCreature** mCur;
};

// The creatures a filter gives.
struct TargetList {
    CCreature* mItems[TargetFilter::kMax];
};

// Walks a list's creatures, skipping empty entries.
struct TargetIter {
    TargetIter(TargetList& list) : mBegin(list.mItems), mCur(list.mItems) {
        if (!*mCur) {
            Next();
        }
    }
    void Next() {
        do {
            mCur++;
            if (*mCur) {
                break;
            }
        } while (mCur < mBegin + TargetFilter::kMax);
    }
    bool IsDone() const { return mCur >= mBegin + TargetFilter::kMax; }
    CCreature* Get() const { return *mCur; }

    CCreature** mBegin;
    CCreature** mCur;
};

static inline u16 CountTargets(const TargetList& list) {
    u16 n = 0;
    for (int i = 0; i < TargetFilter::kMax; i++) {
        if (list.mItems[i]) {
            n++;
        }
    }
    return n;
}

// The target picker (a block of the player's data).
struct TechniqueTargeting {
    /* 0x0000 */ u8 mMarkerBuffers[40][0x400];
    /* 0xA000 */ u8 mCursorBuffer[0x400];
    /* 0xA400 */ u8 mCursorAnimBuffer[0x400];
    /* 0xA800 */ CCreature* mTarget;
    /* 0xA804 */ u16 mMarked[35]; // 0xFFFF: none
    /* 0xA84C */ TargetFilter* mFilter;
    /* 0xA850 */ CCreature* mActor;
    /* 0xA854 */ ModelSkeleton* mAimModel;
    /* 0xA858 */ ModelSkeleton* mCursor;
    /* 0xA85C */ void* mCursorAnim;
    /* 0xA860 */ ModelSkeleton* mMarkers[40];
    /* 0xA900 */ int mTechnique;
    /* 0xA904 */ u8 unkA904[8];
    /* 0xA90C */ f32 mSpin;
    /* 0xA910 */ f32 mRingRadius;
    /* 0xA914 */ Angle mAim;
    /* 0xA918 */ Vec2 mFrom;
    /* 0xA920 */ u16 mFocus;
    /* 0xA922 */ s16 mBlink;
};

extern "C" {
void fn_3_55E64(TechniqueTargeting* t, TargetList* list, u8 update);
void fn_3_568D0(TechniqueTargeting* t);
Color fn_3_56BF0(TechniqueTargeting* t);
void fn_3_56CD8(TechniqueTargeting* t, TargetList* list, PlayerPad* pad);
void fn_3_572E8(TechniqueTargeting* t, TargetList* list);
int fn_3_574C4(TechniqueTargeting* t);
void fn_3_57558(TechniqueTargeting* t);
void fn_3_575A4(TechniqueTargeting* t);
}

extern "C" void fn_3_55370(TechniqueTargeting* t) {
    t->mTarget = 0;
    t->mFilter = 0;
    t->mActor = 0;
    t->mAimModel = 0;
    t->mCursor = 0;
    t->mCursorAnim = 0;
    t->mTechnique = -1;
    t->mFocus = 0xFFFF;
    for (int i = 0; i < 35; i++) {
        t->mMarked[i] = 0xFFFF;
    }
}

static inline PlayerData* DataOf(CCreature* c) {
    return (*(PlayerData* (**)(CCreature*))(*(u8**)((u8*)c + 0x54) + 0x110))(c);
}

// Starts picking targets for a technique: its filter, the first targets
// and the marker models.
extern "C" void fn_3_553C4(TechniqueTargeting* t, CCreature* actor, const int* technique) {
    t->mTechnique = *technique;
    t->mActor = actor;
    t->mFilter = TargetFilter::Create(fn_3_84D7C(t->mTechnique), t->mActor, 4);
    if (!t->mFilter) {
        while (true) {
        }
    }
    t->mTarget = 0;
    t->mFocus = 0xFFFF;
    t->mAim.value = PF(t->mActor, f32, 0x434);
    TargetList all = {0};
    TargetList found = {0};
    t->mFilter->Collect(all.mItems, 0);
    t->mFilter->FromList(found.mItems, all.mItems);
    for (int i = 0; i < 35; i++) {
        t->mMarked[i] = 0xFFFF;
    }
    if (fn_3_574C4(t)) {
        fn_3_572E8(t, &found);
    }
    t->mAimModel = fn_3_37C64(DataOf(t->mActor));
    TFHSubstNodeTransform* aim = Root(t->mAimModel);
    aim->mScale.x = aim->mScale.y = aim->mScale.z = 3.0f;
    Root(t->mAimModel)->mVisible = 0;
    fn_3_55E64(t, &found, 0);
    t->mSpin = 0.0f;
    t->mRingRadius = 0.0f;
    t->mBlink = 0;
    Color color = fn_3_56BF0(t);
    for (u32 i = 0; i < 40; i++) {
        ModelSkeleton* m = fn_80036FB8(0x69C, t->mMarkerBuffers[i], 0x400, 4);
        if (!m) {
            while (true) {
            }
        }
        fn_80037130(m);
        t->mMarkers[i] = m;
        Root(m)->mVisible = 0;
        fn_8003A888(m, 1);
        fn_8003A8D0(m, color);
    }
    t->mCursor = fn_80036FB8(0x69C, t->mCursorBuffer, 0x400, 4);
    t->mCursorAnim = fn_80037250(0x69D, t->mCursorAnimBuffer, 0x400, 4);
    if (!t->mCursor) {
        while (true) {
        }
    }
    if (!t->mCursorAnim) {
        while (true) {
        }
    }
    fn_80037130(t->mCursor);
    fn_800373BC(t->mCursorAnim);
    Root(t->mCursor)->mVisible = 0;
    fn_800322AC(t->mCursorAnim, t->mCursor);
    (*(u8**)((u8*)t->mCursorAnim + 4))[0x18] = 1;
    fn_3_57558(t);
    PF(DataOf(t->mActor), u8, 0xB17E) = 0;
    if (CanControlCamera(t->mActor)) {
        u16 kind = gTechniqueClass[t->mTechnique].mFlags & 0x3000;
        if (kind == 0x3000 || kind == 0x2000) {
            gCamera.mFollow.ResetDistance();
        }
    }
}

// Ends picking: frees the models and lets the targets go.
extern "C" void fn_3_55784(TechniqueTargeting* t) {
    fn_3_575A4(t);
    fn_3_37D34(DataOf(t->mActor));
    if (t->mCursorAnim) {
        fn_80037360(t->mCursorAnim);
        t->mCursorAnim = 0;
    }
    if (t->mCursor) {
        fn_800370C8(t->mCursor);
        t->mCursor = 0;
    }
    for (u32 i = 0; i < 40; i++) {
        if (t->mMarkers[i]) {
            fn_800370C8(t->mMarkers[i]);
            t->mMarkers[i] = 0;
        }
    }
    if (t->mActor->mType == 0x4011) {
        for (ObjectRange r(&gCamera); r.mCur < r.mEnd; r.Next()) {
            ((Appearance*)PF(*r.mCur, void*, 0x300))->SetColor(0, &COLOR_WHITE);
        }
    }
    CCreature* focus = (CCreature*)fn_8001983C(gObjectTable, t->mFocus);
    if (focus && PF(focus, u8, 0x36B)) {
        PF(focus, u8, 0x36B)--;
    }
    t->mFocus = 0xFFFF;
    for (int i = 0; t->mMarked[i] != 0xFFFF; i++) {
        CCreature* c = (CCreature*)fn_8001983C(gObjectTable, t->mMarked[i]);
        if (c && PF(c, u8, 0x36B)) {
            PF(c, u8, 0x36B)--;
        }
        t->mMarked[i] = 0xFFFF;
    }
    if (t->mFilter) {
        ::operator delete(t->mFilter);
        t->mFilter = 0;
    }
    t->mTarget = 0;
    PF(DataOf(t->mActor), u8, 0xB17E) = 1;
}

static inline bool Contains(const TargetList& list, CCreature* c) {
    for (int i = 0; i < TargetFilter::kMax; i++) {
        if (list.mItems[i] == c) {
            return 1;
        }
    }
    return 0;
}

// A frame of picking: 0 picked, 1 cancelled, 2 still picking.
extern "C" int fn_3_5599C(TechniqueTargeting* t, PlayerPad* pad) {
    TargetList all = {0};
    TargetList found = {0};
    t->mFilter->Collect(all.mItems, 0);
    t->mFilter->FromList(found.mItems, all.mItems);
    if (((u8*)t->mActor->GetStatus())[4] == 6 && t->mFilter->Unk08()) {
        TargetList near = {0};
        t->mFilter->FromListInRange(near.mItems, found.mItems, 8.0f);
        found = near;
    }
    if (!Contains(found, t->mTarget)) {
        t->mTarget = 0;
    }
    switch (fn_3_574C4(t)) {
    case 1:
        fn_3_56CD8(t, &found, pad);
        break;
    case 2: {
        f32 angle = NormalizeAngle(fn_80022DE0(pad) ? fn_800227C8(lbl_8030A138[pad->mPort].mStickX,
                                                                  ((s8*)&lbl_8030A138[pad->mPort])[3])
                                                    : 0.0f);
        f32 push = fn_80022DE0(pad) ? fn_80022840(lbl_8030A138[pad->mPort].mStickX,
                                                  ((s8*)&lbl_8030A138[pad->mPort])[3])
                                    : 0.0f;
        if (push >= 50.0f) {
            t->mAim.value = angle;
        } else if (t->mTarget) {
            f32 a;
            AngleBetween(&a, t->mActor, t->mTarget);
            t->mAim.value = a;
        }
        fn_3_572E8(t, &found);
        break;
    }
    }
    fn_3_55E64(t, &found, 1);
    fn_3_568D0(t);
    if (PadConfirmHeld(pad)) {
        if (!t->mTarget && (gTechniqueClass[t->mTechnique].mFlags & 3) == 1) {
            FloatText* ft = &t->mActor->mFloatText;
            ft->ShowColored(lbl_3_rodata_26EF4, lbl_3_rodata_367D4);
            return 2;
        }
        return 0;
    }
    if (PadCancelHeld(pad)) {
        return 1;
    }
    return 2;
}

// Whether anything is marked.
extern "C" u8 fn_3_55D5C(TechniqueTargeting* t) {
    if (t->mFocus != 0xFFFF) {
        return 1;
    }
    for (int i = 0; i < 35; i++) {
        if (t->mMarked[i] != 0xFFFF) {
            return 1;
        }
    }
    return 0;
}

// Whether a creature is within the aim (or too near to miss).
extern "C" u8 fn_3_55DAC(TechniqueTargeting* t, CCreature* c, const Angle* aim) {
    f32 radius = c->mRadius;
    f32 d = CreatureDistance(t->mActor, c);
    if (0.0f == d || radius > d) {
        return 1;
    }
    f32 half = asin(radius / d);
    Angle a;
    AngleBetween(&a.value, t->mActor, c);
    return !(AngleDistance(*aim, a) > half);
}

// The ring of markers round the player, spinning (for area techniques).
extern "C" void fn_3_568D0(TechniqueTargeting* t) {
    f32 radius;
    f32 speed;
    u32 count;
    if ((gTechniqueClass[t->mTechnique].mFlags & 0x3000) == 0x1000 && fn_3_574C4(t) != 2) {
        radius = 6.0f;
        count = 7;
        speed = -4.0f;
    } else if ((gTechniqueClass[t->mTechnique].mFlags & 0x3000) == 0x2000) {
        radius = 2.0f + (t->mTechnique == 7 ? 20.0f : 18.0f);
        speed = -2.0f;
        count = 20;
    } else {
        return;
    }
    Root(t->mCursor)->mVisible = 0;
    for (u32 i = 0; i < 40; i++) {
        Root(t->mMarkers[i])->mVisible = 0;
    }
    Color color = fn_3_56BF0(t);
    t->mRingRadius = radius;
    for (u32 i = 0; i < 40; i++) {
        ModelSkeleton* m = t->mMarkers[i];
        TFHSubstNodeTransform* root = Root(m);
        if (i >= count) {
            root->mVisible = 0;
            continue;
        }
        f32 angle = NormalizeAngle(t->mSpin + 6.2831855f * i / (f32)(int)count);
        Vec2 p = t->mActor->mPos;
        fn_800088D0(&p, &angle, t->mRingRadius);
        Vec3 w;
        fn_80008E84(&w, &p);
        if (!gCamera.GetField()->HasGround(&w)) {
            root->mVisible = 0;
            continue;
        }
        w.y += 1.5f;
        Vec3 at = w;
        root->mPos = at;
        root->mVisible = 1;
        fn_8003A8D0(m, color);
    }
    t->mSpin = t->mSpin + 6.2831855f * speed / 360.0f;
    f32 spin = t->mSpin;
    while (spin < 0.0f) {
        spin += 6.2831855f;
    }
    while (spin > 6.2831855f) {
        spin -= 6.2831855f;
    }
    t->mBlink = (t->mBlink + 1) % 60;
}

// A colour key of the markers' blink.
struct ColorKey {
    f32 mTime;
    u32 mColor;
};

#define WHITE (*(const u32*)&COLOR_WHITE)

// The markers' colour now (yellow for the local player, cyan otherwise).
extern "C" Color fn_3_56BF0(TechniqueTargeting* t) {
    static ColorKey sMine[4] = {
        {0.0f, WHITE}, {30.0f, 0xFFFF40FF}, {60.0f, WHITE}, {-1.0f, WHITE}};
    static ColorKey sOther[4] = {
        {0.0f, WHITE}, {30.0f, 0x40FFFFFF}, {60.0f, WHITE}, {-1.0f, WHITE}};
    const ColorKey* keys = sOther;
    if (t->mActor->mType == 0x4011) {
        keys = sMine;
    }
    extern Color fn_80007F40(const ColorKey* keys, f32 time);
    return fn_80007F40(keys, t->mBlink);
}

// The target nearest the aim (or the only one).
extern "C" void fn_3_572E8(TechniqueTargeting* t, TargetList* list) {
    if (CountTargets(*list) == 0) {
        t->mTarget = 0;
        return;
    }
    if (CountTargets(*list) == 1) {
        TargetIter it(*list);
        t->mTarget = it.Get();
        return;
    }
    if (t->mTarget && fn_3_55DAC(t, t->mTarget, &t->mAim)) {
        return;
    }
    f32 best = 6.2831855f;
    for (TargetIter it(*list); !it.IsDone(); it.Next()) {
        CCreature* c = it.Get();
        if (c == t->mActor) {
            t->mTarget = c;
            return;
        }
        Angle a;
        AngleBetween(&a.value, t->mActor, c);
        f32 d = AngleDistance(t->mAim, a);
        if (d < best) {
            best = d;
            t->mTarget = c;
        }
    }
}

// How the technique picks: 0 itself, 1 a creature in turn, 2 by aiming.
extern "C" int fn_3_574C4(TechniqueTargeting* t) {
    u16 flags = gTechniqueClass[t->mTechnique].mFlags;
    u16 area = flags & 0x3000;
    u16 kind = flags & 0xFF0;
    switch (flags & 3) {
    case 0:
    case 2:
    case 3:
        return 0;
    case 1:
        if (kind == 0x400 || kind == 0x200) {
            return 2;
        }
        if (kind & 0x40) {
            return 1;
        }
        if (area == 0x1000) {
            return 2;
        }
        return 1;
    }
    return 1;
}

static TechniqueTargeting* sActive[2];

extern "C" void fn_3_57558(TechniqueTargeting* t) {
    int i;
    for (i = 0; i < 2; i++) {
        if (!sActive[i]) {
            sActive[i] = t;
            goto added;
        }
    }
    i = -1;
added:
    if (i < 0) {
        while (true) {
        }
    }
}

extern "C" void fn_3_575A0() {
}

extern "C" void fn_3_575A4(TechniqueTargeting* t) {
    int i = 2;
    while (i-- != 0) {
        if (sActive[i] == t) {
            sActive[i] = 0;
            return;
        }
    }
}
