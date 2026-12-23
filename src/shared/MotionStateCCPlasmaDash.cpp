// The plasma dash (alone and client): the creature streaks to a point,
// accelerating over the first 80% of the way and easing out, stretched
// along its direction and hidden mid-dash; the camera is dragged along
// for the local player.
// NONMATCHING: Update (99.8%): focus.y (the ground plus 2.5) and focus.z swap f4
// and f5 while the camera is moved. No change or worse: focus.y through a named
// local, += or an inline; the sum with the offset written by hand, as its own
// local or in either order; operator+ and - with a named result or by-value
// parameters; rsearch.py (2500 tries).
#include "game/StateCC.h"
#include "game/StateCCP.h"
#include "game/Camera.h"

extern "C" f32 Vec2Distance(const Vec2* from, const Vec2* to);           // distance
extern "C" void StepAlongAnglePtr(Vec2* pos, const f32* angle, f32 distance); // move along an angle
extern "C" void Vec2ToXZ(Vec3* out, const Vec2* in);                 // (x, 0, y) from a Vec2
extern "C" void MovePointAlongAngle(Vec3* pos, const f32* angle, f32 distance); // move along an angle

static inline Vec3 operator-(const Vec3& a, const Vec3& b) {
    return Vec3(a.x - b.x, a.y - b.y, a.z - b.z);
}

static inline Vec3 operator+(const Vec3& a, const Vec3& b) {
    return Vec3(a.x + b.x, a.y + b.y, a.z + b.z);
}

// Unreferenced in this unit; kept as in the original.
static const u32 sPlasmaDashUnk[6] = {0xEBEBEBE6, 0x10101010, 0, 0, 6, 0};

class MotionStateCCPlasmaDash : public MotionStateCCMES {
public:
    MotionStateCCPlasmaDash(int motion, const f32& angle, const Vec2& to);
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();
    virtual int Unk18();
    virtual void ShowMessage(CCreature* owner);

    /* 0x98 */ f32 mAngle;
    /* 0x9C */ Vec2 mFrom;
    /* 0xA4 */ Vec2 mTo;
    /* 0xAC */ u8 mCameraMode;
};

MotionStateCCPlasmaDash::MotionStateCCPlasmaDash(int motion, const f32& angle, const Vec2& to)
    : MotionStateCCMES(motion) {
    mAngle = angle;
    mTo = to;
}

void MotionStateCCPlasmaDash::Enter(CCreature* owner) {
    MotionStateCCMES::Enter(owner);
    if (!(owner->mFlags23 & 0x10)) {
        owner->mFacing = mAngle;
    }
    if (!(owner->mFlags23 & 0x10)) {
        owner->mFacing2E8 = owner->mFacing;
    }
    if (Vec2Distance(&owner->mPos, &mTo) > 0.0f) {
        f32 angle;
        fn_800087E0(&angle, &owner->mPos, &mTo);
        if (!(owner->mFlags23 & 0x10)) {
            owner->mFacing = angle;
        }
        if (!(owner->mFlags23 & 0x10)) {
            owner->mFacing2E8 = owner->mFacing;
        }
    }
    owner->mModel->SetScale(1.0f);
    mFrom = owner->mPos;
    bool player = owner->mType == 0x4011 || owner->mType == 0x4012;
    if (player) {
        ((CControllablePlayer*)owner)->mWarping = 1;
    }
    owner->mWarpCount++;
    if (owner->mType == 0x4011) {
        mCameraMode = gCamera.mFollow.mCur.mMode;
        if (mCameraMode == 2) {
            HANG();
        }
        gCamera.mFollow.mCur.mMode = 2;
    }
}

// The ground's height under a point.
static inline f32 GroundAt(const Vec3& at, f32 fallback) {
    Vec3 ground = at;
    return gCamera.GetField()->GroundY(&ground, fallback);
}

// Moves the camera to a new target, keeping the eye's offset from it.
static inline void MoveView(CameraState* view, const Vec3& target) {
    Vec3 eye = target + (view->mFocus - view->mTarget);
    view->mTarget = target;
    view->mFocus = eye;
}

void MotionStateCCPlasmaDash::Update(CCreature* owner) {
    if (owner->mMover.mActive) {
        owner->ToIdleMotion();
        return;
    }
    mPlayer.GetLength();
    f32 dist = Vec2Distance(&mFrom, &mTo);
    f32 frame = mPlayer.mCurFrame;
    f32 total = 25.0f * (dist / 150.0f);
    f32 accelEnd = 0.8f * total;
    f32 t;
    if (frame >= total) {
        t = 1.0f;
    } else if (frame <= accelEnd) {
        t = 0.5f * (frame / accelEnd);
    } else {
        t = 0.5f + 0.5f * ((frame - accelEnd) / (total - accelEnd));
    }
    f32 moved = dist * t;
    Vec2 pos = mFrom;
    StepAlongAnglePtr(&pos, &owner->mFacing, moved);
    owner->mPos.x = pos.x;
    owner->mPos.y = pos.y;
    f32 stretch = t <= 0.5f ? moved : dist * (1.0f - t);
    const CreatureModelInfo* info = gModelInfo;
    info += owner->unk2;
    f32 length = info->mLength * info->mScale;
    stretch += length;
    owner->mModel->SetScale3(1.0f, 1.0f, stretch / length);
    if (owner->mType == 0x4011) {
        Camera* camera = &gCamera;
        Vec3 focus;
        if (t <= 0.5f) {
            Vec3 from;
            Vec2ToXZ(&from, &mFrom);
            focus = from;
            MovePointAlongAngle(&focus, &owner->mFacing, 2.0f * moved);
        } else {
            Vec3 to;
            Vec2ToXZ(&to, &mTo);
            focus = to;
        }
        focus.y = 2.5f + GroundAt(focus, camera->mFollow.mFollowPos.y);
        MoveView(&camera->mFollow.mCur, focus);
    }
    if (0.0f == t || 1.0f == t) {
        owner->mModel->SetVisible(1);
    } else {
        owner->mModel->SetVisible(0);
    }
    MotionStateCCMES::Update(owner);
}

void MotionStateCCPlasmaDash::Exit(CCreature* owner) {
    MotionStateCCMES::Exit(owner);
    owner->mPos.x = mTo.x;
    owner->mPos.y = mTo.y;
    owner->mModel->SetScale(1.0f);
    owner->mModel->SetVisible(1);
    bool player = owner->mType == 0x4011 || owner->mType == 0x4012;
    if (player) {
        ((CControllablePlayer*)owner)->mWarping = 0;
    }
    owner->mWarpCount--;
    if (owner->mType == 0x4011) {
        gCamera.mFollow.mCur.mMode = mCameraMode;
    }
}

void MotionStateCCPlasmaDash::ShowMessage(CCreature* owner) {
    MotionStateCCreature* state = owner->mMotions.Current();
    u8 keep = state ? state->Unk18() : 0;
    if (!keep) {
        owner->mPos.x = mTo.x;
        owner->mPos.y = mTo.y;
    }
}

int MotionStateCCPlasmaDash::GetId() {
    return 0x21;
}

int MotionStateCCPlasmaDash::Unk18() {
    return 1;
}
