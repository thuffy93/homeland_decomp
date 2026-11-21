// The camera that follows the local player (client and alone): its model,
// the eye from the target, distance, pitch and roll, tweens of each, a
// shake, following a creature and scripted views. Placeholder names.
// NONMATCHING: draft.
#include "game/CCreature.h"
#include "game/Camera.h"
#include "game/main/TFHSubstNode.h"
#include "game/common.h"
#ifdef MODULE_ALONE
#include "alone/unk_0172C4.h"
#endif

// Unreferenced in this unit; kept as in the original (see HostRodata.h).
static const u32 sCameraUnk[8] = {0x6000, 0x6000, 0xC000, 0x4000, 0x10000, 0x4000, 0x14000, 0xC000};
static const u32 sRodataMask[2] = {0xEBEBEBE6, 0x10101010};
static const u32 sRodataHead[2] = {0, 0};
static const u32 sRodataHead6[2] = {6, 0};

extern "C" {
double sin(double x);
double cos(double x);
ModelSkeleton* fn_80036FB8(u32 id, void* buffer, int size, int align); // loads a model (main.dol)
int fn_80037130(ModelSkeleton* model);
void fn_800370C8(ModelSkeleton* model); // frees a model
f32 fn_8001AA98(void* random, f32 lo, f32 hi); // a random number (main.dol)
Vec2* fn_80008738(Vec2* out, const Vec3* in); // (x, z) (main.dol)
f32 fn_8000874C(const Vec2* a, const Vec2* b);
int GetInputMode__19CControllablePlayerFv(CCreature* player);
extern void* gTFHCamera;   // the camera node in use (main.dol)
extern Vec3 lbl_801703DC; // the eye (main.dol)
extern u8 lbl_801ACAA4[]; // the random state (main.dol)
extern s8 lbl_804D6DFE;   // zooming allowed (placeholder)

void fn_3_17424(CameraFollow* f);
void fn_3_1758C(CameraFollow* f);
void fn_3_17664(CameraFollow* f, ModelSkeleton* model);
void fn_3_176C0(CameraFollow* f);
void fn_3_178B4(CameraFollow* f, f32 fov);
void fn_3_17B30(CameraFollow* f, const Vec3* at);
u8 fn_3_18478(CameraFollow* f);
u8 fn_3_186E4(CameraFollow* f);
u8 fn_3_187EC(CameraFollow* f);
u8 fn_3_188F4(CameraFollow* f);
}
extern CCreature* gLocalPlayer;

static const Vec3 sZero(0.0f, 0.0f, 0.0f);

// A model's node by index (checked).
static inline void* Bone(ModelSkeleton* m, u32 i) {
    if (i >= m->mCount) {
        while (true) {
        }
    }
    return m->mBones[i];
}

static inline void* RootOf(ModelSkeleton* m) {
    return m->mBones ? m->mBones[0] : 0;
}

#define NODE(p, T, off) (*(T*)((u8*)(p) + (off)))

extern "C" void fn_3_172C4(CameraFollow* f) {
    f->mModel = 0;
    f->mOverride = 0;
    f->mShaking = 0;
    f->mMoveFrames = 0;
    f->mDistFrames = 0;
    f->mPitchFrames = 0;
    f->mRollFrames = 0;
    f->mSpinning = 0;
    f->mZoomed = 0;
}

// Its deleting destructor.
extern "C" CameraFollow* fn_3_172F0(CameraFollow* f, s16 flags) {
    if (f) {
        fn_3_17424(f);
        if (flags > 0) {
            ::operator delete(f);
        }
    }
    return f;
}

// Loads the camera model and resets the view.
extern "C" void fn_3_17340(CameraFollow* f) {
    if (!f->mModel) {
        f->mModel = fn_80036FB8(0x70000007, 0, 0, 4);
        if (!f->mModel) {
            while (true) {
            }
        }
        if (f->mModel) {
            gTFHCamera = Bone(f->mModel, 4);
            fn_80037130(f->mModel);
        }
    }
    f->mOverride = 0;
    f->mFollowed = 0;
    f->mRoll = 0.0f;
    f->mShaking = 0;
    f->mShake = 0.125f;
    f->mHeight = 2.5f;
    f->mMoveFrames = 0;
    f->mDistFrames = 0;
    f->mPitchFrames = 0;
    f->mRollFrames = 0;
    f->mSpinning = 0;
    f->mZoomed = 0;
    f->mZoomDistance = 100.0f;
}

extern "C" void fn_3_17424(CameraFollow* f) {
    if (f->mModel) {
        fn_3_17664(f, 0);
        fn_800370C8(f->mModel);
        f->mModel = 0;
    }
    f->mShaking = 0;
}

// A frame: the tweens, then the eye from a model's camera or our own.
extern "C" void fn_3_17478(CameraFollow* f) {
    fn_3_1758C(f);
    if (f->mOverride) {
        ModelSkeleton* m = f->mOverride;
        TFHSubstNodeTransform* target = (TFHSubstNodeTransform*)Bone(m, 2);
        TFHSubstNodeTransform* eye = (TFHSubstNodeTransform*)Bone(m, 1);
        void* camera = Bone(m, 3);
        f32 a[3][4];
        eye->CalcWorldMatrix(a);
        f32 x = a[0][3];
        f32 y = a[1][3];
        f32 z = a[2][3];
        f32 b[3][4];
        target->CalcWorldMatrix(b);
        Vec3 d;
        d.y = y - b[1][3];
        d.x = x - b[0][3];
        d.z = z - b[2][3];
        f32 length = PSVECMag((const Vec*)&d);
        lbl_801703DC.x = x;
        lbl_801703DC.y = y;
        lbl_801703DC.z = z;
        NODE(camera, f32, 0x18) = length;
    } else {
        fn_3_176C0(f);
    }
}

extern "C" void fn_3_1758C(CameraFollow* f) {
    u8 moved = fn_3_18478(f);
    u8 pitched = fn_3_186E4(f);
    u8 distanced = fn_3_187EC(f);
    u8 rolled = fn_3_188F4(f);
    if (moved || (f->mHeld && (distanced || rolled || pitched))) {
        fn_3_17B30(f, &f->mTarget);
    }
}

// Uses a model's camera (one whose camera node is of kind 2).
extern "C" void fn_3_1761C(CameraFollow* f, ModelSkeleton* model) {
    if (!model) {
        return;
    }
    void* camera = Bone(model, 3);
    if (!camera) {
        return;
    }
    if (NODE(camera, u8, 5) != 2) {
        return;
    }
    f->mOverride = model;
    gTFHCamera = camera;
}

extern "C" void fn_3_17664(CameraFollow* f, ModelSkeleton* model) {
    if (!f->mOverride) {
        return;
    }
    if (!f->mModel) {
        return;
    }
    if (!f->mOverride) {
        return;
    }
    if (model != f->mOverride) {
        return;
    }
    gTFHCamera = Bone(f->mModel, 4);
    f->mOverride = 0;
}

// Places the camera model: the eye (following or shaken) and the target.
extern "C" void fn_3_176C0(CameraFollow* f) {
    if (!f->mModel) {
        return;
    }
    if (f->mMode != 2 && !f->mHeld) {
        Vec3 at;
        at.x = f->mFollowPos.x;
        at.y = f->mFollowPos.y + f->mHeight;
        at.z = f->mFollowPos.z;
        fn_3_17B30(f, &at);
    }
    f32 sx;
    f32 sy;
    f32 sz;
    if (f->mShaking) {
        f32 s = f->mShake;
        sx = fn_8001AA98(lbl_801ACAA4, -s, s);
        sy = fn_8001AA98(lbl_801ACAA4, -s, s);
        sz = fn_8001AA98(lbl_801ACAA4, -s, s);
    } else {
        sz = 0.0f;
        sy = sz;
        sx = sz;
    }
    NODE(Bone(f->mModel, 4), f32, 0x18) = f->mDistance;
    Vec3 target = sZero;
    target.x = f->mTarget.x + sx;
    target.y = f->mTarget.y + sy;
    target.z = f->mTarget.z + sz;
    void* camera = Bone(f->mModel, 4);
    NODE(camera, f32, 0x20) = target.x;
    NODE(camera, f32, 0x24) = target.y;
    NODE(camera, f32, 0x28) = target.z;
    NODE(camera, u8, 0x2C) = 1;
    void* root = RootOf(f->mModel);
    NODE(root, f32, 0x20) = f->mFocus.x;
    NODE(root, f32, 0x24) = f->mFocus.y;
    NODE(root, f32, 0x28) = f->mFocus.z;
    lbl_801703DC = target;
}

extern "C" void fn_3_178B4(CameraFollow* f, f32 fov) {
    f->mFov = fov;
    if (!f->mModel) {
        return;
    }
    f32 radians = 6.2831855f * f->mFov / 360.0f;
    NODE(Bone(f->mModel, 4), f32, 0x1C) = radians;
}

static inline void Save(CameraFollow* f) {
    f->mSavedMode = f->mMode;
    f->mSavedFov = f->mFov;
    f->mDefaultDistance = f->mDistance;
    f->mDefaultPitch = f->mPitch;
    f->mSavedFocus.x = f->mFocus.x;
    f->mSavedFocus.y = f->mFocus.y;
    f->mSavedFocus.z = f->mFocus.z;
    f->mSavedTarget.x = f->mTarget.x;
    f->mSavedTarget.y = f->mTarget.y;
    f->mSavedTarget.z = f->mTarget.z;
    f->mSavedHeld = f->mHeld;
}

// A pitch straight up or down is kept just short of it.
static inline f32 SafePitch(f32 pitch) {
    if (90.0f == (f32)__fabs(pitch)) {
        return pitch < 0.0f ? -89.9f : 89.9f;
    }
    return pitch;
}

// A scripted view (or the default one) that the camera keeps.
extern "C" void fn_3_17900(CameraFollow* f, u8 mode, const Vec3* view) {
    f32 fov;
    f32 distance;
    f32 pitch;
    if (mode == 1) {
        fov = view->x;
        distance = view->y;
        pitch = view->z;
    } else {
        fov = 10.0f;
        distance = 160.0f;
        pitch = -40.0f;
    }
    f->mMode = 1;
    f->mHeld = 0;
    fn_3_178B4(f, fov);
    f->mDistance = distance;
    f->mPitch = SafePitch(pitch);
    Save(f);
}

// Back to the saved view, every tween stopped.
void CameraFollow::Release() {
    mMode = mSavedMode;
    mFov = mSavedFov;
    mDistance = mDefaultDistance;
    mPitch = mDefaultPitch;
    mFocus.x = mSavedFocus.x;
    mFocus.y = mSavedFocus.y;
    mFocus.z = mSavedFocus.z;
    mTarget.x = mSavedTarget.x;
    mTarget.y = mSavedTarget.y;
    mTarget.z = mSavedTarget.z;
    mHeld = mSavedHeld;
    fn_3_178B4(this, mFov);
    mPitch = SafePitch(mPitch);
    mShaking = 0;
    mRoll = 0.0f;
    mFollowed = 0;
    mMoveFrames = 0;
    mDistFrames = 0;
    mPitchFrames = 0;
    mRollFrames = 0;
    mSpinning = 0;
    mZoomed = 0;
}

static inline f32 Radians(f32 degrees) {
    return 6.2831855f * degrees / 360.0f;
}

// Looks at a point: the eye from the distance, the pitch and the roll.
extern "C" void fn_3_17B30(CameraFollow* f, const Vec3* at) {
    f->mTarget = *at;
    if (!(f->mDistance > 0.0f)) {
        while (true) {
        }
    }
    f32 up = f->mDistance * (f32)sin(Radians(-f->mPitch));
    f32 flat = f->mDistance * (f32)cos(Radians(-f->mPitch));
    f32 roll = Radians(-f->mRoll);
    f32 x = flat * (f32)sin(roll);
    f32 z = flat * (f32)cos(roll);
    f->mFocus.x = f->mTarget.x + x;
    f->mFocus.y = f->mTarget.y + up;
    f->mFocus.z = f->mTarget.z + z;
}

void CameraFollow::Hold() {
    mMode = 2;
    mHeld = 1;
}

// A fixed view: the eye and the target.
extern "C" void fn_3_17C84(CameraFollow* f, f32 fov, const Vec3* eye, const Vec3* target) {
    f->Hold();
    fn_3_178B4(f, fov);
    f->mFocus = *eye;
    f->mTarget = *target;
    Save(f);
}

// Whether a point is within a distance of the target.
u8 CameraFollow::ShakeAt(const Vec2* pos, f32 radius) {
    Vec2 at;
    fn_80008738(&at, &mTarget);
    return fn_8000874C(&at, pos) < radius;
}

// Starts a tween of the target (frames 0: at once).
static inline void StartMove(CameraFollow* f, const Vec3* pos, int frames, int ease) {
    f32 step = 1.0f / frames;
    f->mMoveFrom = f->mTarget;
    f->mMoveTo = *pos;
    Vec3 d;
    d.x = f->mMoveTo.x - f->mMoveFrom.x;
    d.y = f->mMoveTo.y - f->mMoveFrom.y;
    d.z = f->mMoveTo.z - f->mMoveFrom.z;
    f->mMoveStep.x = d.x * step;
    f->mMoveStep.y = d.y * step;
    f->mMoveStep.z = d.z * step;
    f->mMoveEase = ease;
}

void CameraFollow::MoveTo(const Vec3* pos, int frames, int ease) {
    if (frames < 0) {
        while (true) {
        }
    }
    mMoveFrames = frames;
    mMoveTotal = frames;
    if (frames == 0) {
        mTarget = *pos;
        fn_3_17B30(this, &mTarget);
    } else {
        StartMove(this, pos, frames, ease);
    }
    mHeld = 1;
    mFollowed = 0;
}

void CameraFollow::Follow(CCreature* creature, const Vec3* focus, int frames, int ease) {
    if (frames < 0) {
        while (true) {
        }
    }
    mFollowed = creature;
    mMoveFrames = frames;
    mMoveTotal = frames;
    if (frames == 0) {
        mTarget = *focus;
        mFollowPos = *focus;
        mFollowPos.y -= mHeight;
        mHeld = 0;
    } else {
        StartMove(this, focus, frames, ease);
        mHeld = 1;
    }
}

void CameraFollow::Track(CCreature* creature, int frames, int ease) {
    f32 z = creature->mPos.y;
    f32 h = mHeight;
    Vec3 at;
    at.x = creature->mPos.x;
    at.y = creature->mModel->Position().y + h;
    at.z = z;
    Follow(creature, &at, frames, ease);
}

void CameraFollow::SetDistance(f32 distance, int frames, int ease) {
    if (frames < 0) {
        while (true) {
        }
    }
    if (!(distance > 0.0f)) {
        while (true) {
        }
    }
    mDistFrames = frames;
    mDistTotal = frames;
    if (frames == 0) {
        mDistance = distance;
    } else {
        f32 step = 1.0f / frames;
        mDistTarget = distance;
        mDistStep = step * (mDistTarget - mDistance);
        mDistEase = ease;
    }
}

void CameraFollow::SetPitch(f32 pitch, int frames, int ease) {
    if (frames < 0) {
        while (true) {
        }
    }
    mPitchFrames = frames;
    mPitchTotal = frames;
    if (frames == 0) {
        mPitch = pitch;
    } else {
        f32 step = 1.0f / frames;
        mPitchTarget = pitch;
        mPitchStep = step * (mPitchTarget - mPitch);
        mPitchEase = ease;
    }
}

static inline f32 WrapDegrees(f32 a) {
    while (a < 0.0f) {
        a += 360.0f;
    }
    while (a > 360.0f) {
        a -= 360.0f;
    }
    return a;
}

void CameraFollow::SetRoll(f32 roll, int frames, int ease) {
    if (frames < 0) {
        while (true) {
        }
    }
    mSpinning = 0;
    if (roll == mRoll) {
        frames = 0;
    }
    mRollFrames = frames;
    mRollTotal = frames;
    if (frames == 0) {
        mRoll = roll;
        while (mRoll < 0.0f) {
            mRoll += 360.0f;
        }
        while (mRoll > 360.0f) {
            mRoll -= 360.0f;
        }
    } else {
        f32 from = mRoll;
        if (0.0f == roll) {
            from = WrapDegrees(from);
            if (from > 180.0f) {
                roll = 360.0f;
            }
        }
        f32 step = 1.0f / frames;
        mRollTarget = roll;
        mRollStep = step * (mRollTarget - from);
        mRollEase = ease;
    }
}

// Keeps rolling at a speed.
extern "C" void fn_3_182C0(CameraFollow* f, f32 speed) {
    f->mSpinning = 1;
    f->mRollFrames = 0;
    f->mRollTotal = 0;
    f->mRollStep = speed;
}

// Zooms out for something of a size (when zooming is allowed).
extern "C" void fn_3_182DC(CameraFollow* f, f32 size) {
    if (lbl_804D6DFE) {
        f->mZoomed = 1;
        f32 d = 20.0f * (size - 0.5f);
        f32 distance = 100.0f;
        if (d >= 100.0f) {
            distance = d;
        }
        f->mZoomDistance = distance;
        if (f->mDefaultDistance < f->mZoomDistance) {
            f->mZoomDistance = f->mDefaultDistance;
        }
        f->SetDistance(f->mZoomDistance, 6, -1);
    }
}

void CameraFollow::ResetDistance() {
    mZoomed = 0;
    SetDistance(mDefaultDistance, 0x10, -1);
    mZoomDistance = 100.0f;
}

extern "C" void fn_3_183B0(CameraFollow* f) {
    if (lbl_804D6DFE) {
        f->mZoomed = 1;
        f->SetDistance(f->mZoomDistance, 0, 0);
    }
}

void CameraFollow::Reset() {
    Track(gLocalPlayer, 8, -1);
    SetDistance(mDefaultDistance, 8, -1);
    SetPitch(mDefaultPitch, 8, -1);
    SetRoll(0.0f, 8, -1);
}

// How much of a tween's step this frame takes (eased in, out or even).
static inline f32 Ease(s16 left, s16 total, int ease) {
    f32 k = 1.0f;
    if (total > 1 && ease != 0) {
        f32 span = ease > 0 ? 2.0f : 2.0f;
        f32 half = span * 0.5f;
        f32 step = span / (total - 1);
        if (ease > 0) {
            k = step * (total - left);
        } else {
            k = left * step;
        }
        k = k - half + 1.0f;
    }
    return k;
}

// The target's tween (dropped when the followed creature moves away).
extern "C" u8 fn_3_18478(CameraFollow* f) {
    u8 moved = 0;
    if (f->mMoveFrames > 0) {
        CCreature* c = f->mFollowed;
        moved = 1;
        if (c) {
            f32 z = c->mModel->Position().z;
            f32 y = c->mModel->Position().y + f->mHeight;
            f32 x = c->mModel->Position().x;
            bool away = 0;
            if (x != f->mMoveTo.x || y != f->mMoveTo.y || z != f->mMoveTo.z) {
                away = 1;
            }
            if (away) {
                f->mMoveFrames = 0;
                f->mHeld = 0;
                if (c == gLocalPlayer && GetInputMode__19CControllablePlayerFv(c) != 7) {
                    f->mFollowed = 0;
                }
                return 0;
            }
        }
        if (--f->mMoveFrames == 0) {
            f->mTarget.x = f->mMoveTo.x;
            f->mTarget.y = f->mMoveTo.y;
            f->mTarget.z = f->mMoveTo.z;
            if (f->mFollowed) {
                f->mHeld = 0;
            }
            if (f->mFollowed == gLocalPlayer) {
                f->mFollowed = 0;
            }
        } else {
            f32 k = Ease(f->mMoveFrames, f->mMoveTotal, f->mMoveEase);
            f->mTarget.x = f->mTarget.x + f->mMoveStep.x * k;
            f->mTarget.y = f->mTarget.y + f->mMoveStep.y * k;
            f->mTarget.z = f->mTarget.z + f->mMoveStep.z * k;
        }
    }
    return moved;
}

extern "C" u8 fn_3_186E4(CameraFollow* f) {
    u8 changed = 0;
    if (f->mPitchFrames > 0) {
        changed = 1;
        if (--f->mPitchFrames == 0) {
            f->mPitch = f->mPitchTarget;
        } else {
            f->mPitch = f->mPitch + f->mPitchStep * Ease(f->mPitchFrames, f->mPitchTotal, f->mPitchEase);
        }
    }
    return changed;
}

extern "C" u8 fn_3_187EC(CameraFollow* f) {
    u8 changed = 0;
    if (f->mDistFrames > 0) {
        changed = 1;
        if (--f->mDistFrames == 0) {
            f->mDistance = f->mDistTarget;
        } else {
            f->mDistance = f->mDistance + f->mDistStep * Ease(f->mDistFrames, f->mDistTotal, f->mDistEase);
        }
    }
    return changed;
}

extern "C" u8 fn_3_188F4(CameraFollow* f) {
    u8 changed = 0;
    if (f->mSpinning) {
        changed = 1;
        f->mRoll = f->mRoll + f->mRollStep;
        while (f->mRoll < 0.0f) {
            f->mRoll += 360.0f;
        }
        while (f->mRoll > 360.0f) {
            f->mRoll -= 360.0f;
        }
    } else if (f->mRollFrames > 0) {
        changed = 1;
        if (--f->mRollFrames == 0) {
            f->mRoll = f->mRollTarget;
        } else {
            f->mRoll = f->mRoll + f->mRollStep * Ease(f->mRollFrames, f->mRollTotal, f->mRollEase);
        }
    }
    return changed;
}
