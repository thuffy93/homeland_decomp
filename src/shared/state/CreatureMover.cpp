// CreatureMover (client and alone): walks a creature to a point a step a
// frame, facing the way it goes (or backwards, or a creature it watches),
// and gives up when it stops getting nearer. Placeholder names.

#include "types.h"

// Unreferenced in this unit; kept as in the original (see HostRodata.h).
static const u32 sRodataMask[2] = {0xEBEBEBE6, 0x10101010};
static const u32 sRodataHead[2] = {0, 0};
static const u32 sRodataHead6[2] = {6, 0};
static const f32 sUnused[2] = {0.1f, 1.7453293f};

#include "game/CCreature.h"
#include "game/StateCC.h"
#include "game/StateCCP.h"
#include "game/Camera.h"
#include "game/common.h"
#ifdef MODULE_ALONE
#include "alone/CreatureMover.h"
#endif

extern "C" {
f32 Vec2Distance(const Vec2* a, const Vec2* b);                 // the distance between two points
void StepAlongAnglePtr(Vec2* pos, const f32* angle, f32 distance);  // move along an angle
u8 IsCreatureInWayAt(CCreature* creature, Camera* camera, const Vec2* pos, int level);
u8 CanCreatureWalkTo(CCreature* c, const Vec2* pos, int level); // whether it can stand there
f32 EffectiveWalkSpeed(CCreature* c);                             // its walking speed
CControllablePlayer* ToControllablePlayer(CCreature* c);
}
f32 NormalizeAngle(f32 angle);
u8 IsAngleNear(f32 a, f32 b, f32 range);

CreatureMover::CreatureMover() {
    mTimeout = 0;
    mMode = 0;
    mFaceId = 0xFFFF;
    mActive = 0;
    mPaused = 0;
    mForce = 0;
}

void CreatureMover::Start(CCreature* creature, const Vec2* to, const f32* angle, int force, int moving, int mode,
                          f32 speed) {
    mActive = 1;
    mMovingFlag = moving;
    mSpeed = speed;
    if (mode) {
        mMode = mode;
    }
    mForce = mForce || (u8)force;
    mFaceId = 0xFFFF;
    mTo = *to;
    mAngle = *angle;
    creature->SetControl(moving, mMode, 1, 0);
    creature->mWalkMode = mMode;
    f32 distance = Vec2Distance(&creature->mPos, to);
    int frames = distance / Speed(creature);
    if (mTimeout <= 0) {
        mTimeout = 60;
    }
    u8 there = 0;
    if (creature->mPos.x == to->x && creature->mPos.y == to->y) {
        there = 1;
    }
    if (there || (s16)frames > 60) {
        Finish(creature);
    }
}

// Turns a creature toward another (unless its facing is locked); the host's movers have the same helper.
static inline void FaceToward(CCreature* creature, CCreature* target) {
    if (target) {
        Vec2* to = &target->mPos;
        if (creature->mPos != *to) {
            f32 angle;
            fn_800087E0(&angle, &creature->mPos, to);
            if (!(creature->mFlags23 & 0x10)) {
                creature->mFacing = angle;
            }
        }
    }
}

void CreatureMover::Update(CCreature* creature) {
    if (mPaused) {
        return;
    }
    if (mActive) {
        int level = 0;
        if (IsCreatureInWayAt(creature, &gCamera, &creature->mPos, 0)) {
            level = 3;
        }
        f32 angle;
        f32 distance = Vec2Distance(&creature->mPos, &mTo);
        if (distance < 0.1f) {
            if (mForce || CanCreatureWalkTo(creature, &mTo, level)) {
                Finish(creature);
                return;
            }
        }
        u8 nearer = 0;
        if (!(distance < 0.1f)) {
            f32 dir;
            f32 a;
            fn_800087E0(&a, (const Vec2*)&creature->mPos, &mTo);
            angle = a;
            if (creature->V74() && !(creature->mFlags21 & 0x80)) {
                creature->SetFacing(NormalizeAngle(angle + NormalizeAngle(0.7853982f)));
                creature->SetModelFlag(1);
            } else {
                switch (mMode) {
                case 2:
                    creature->SetFacing(NormalizeAngle(3.1415927f + angle));
                    creature->SetModelFlag(1);
                    break;
                case 1:
                    creature->SetModelFlag(0);
                    break;
                default:
                    creature->SetFacing(angle);
                    creature->SetModelFlag(1);
                    break;
                }
            }
            f32 step = Speed(creature);
            if (distance < step) {
                step = distance;
            }
            dir = angle;
            StepAlongAnglePtr(&creature->mPos, &dir, step);
            f32 now;
            fn_800087E0(&now, (const Vec2*)&creature->mPos, &mTo);
            if (!IsAngleNear(angle, now, 1.7453293f)) {
                if (mForce || CanCreatureWalkTo(creature, &mTo, level)) {
                    Finish(creature);
                    return;
                }
            }
            if (Vec2Distance(&creature->mPos, &mTo) < distance) {
                nearer = 1;
            }
        }
        if (!nearer) {
            if (mTimeout-- <= 0) {
                Finish(creature);
                return;
            }
        }
    }
    if (mFaceId != 0xFFFF) {
        CCreature* target = FindCreature(mFaceId);
        if (target) {
            creature->mTurning = 0;
            FaceToward(creature, target);
        } else {
            mFaceId = 0xFFFF;
        }
    }
}

void CreatureMover::Finish(CCreature* creature) {
    mActive = 0;
    mForce = 0;
    mTimeout = 0;
    mFaceId = 0xFFFF;
    creature->mPos = mTo;
    switch (mMode) {
    case 1:
        creature->SetModelFlag(0);
        break;
    default: {
        if (!(creature->mFlags23 & 0x10)) {
            creature->mFacing = mAngle;
        }
        u8 controllable = 0;
        u16 type = creature->mType;
        if (type == 0x4011 || type == 0x4012) {
            controllable = 1;
        }
        if (controllable) {
            CControllablePlayer* p = ToControllablePlayer(creature);
            p->mAimFacing = mAngle;
        }
        if (!IsAngleNear(creature->mFacing, creature->mFacing2E8, 1.2217306f)) {
            creature->mTurning = 1;
        } else {
            creature->mTurning = 0;
        }
        creature->SetModelFlag(mMovingFlag != 0);
        break;
    }
    }
    mMode = 0;
    creature->mWalkMode = 0;
}

void CreatureMover::Stop(CCreature* creature) {
    mActive = 0;
    mForce = 0;
    mMode = 0;
    creature->mWalkMode = 0;
    mFaceId = 0xFFFF;
    creature->mTurning = 0;
    creature->SetModelFlag(0);
}

f32 CreatureMover::Speed(CCreature* creature) {
    if (mSpeed != 0.0f) {
        return mSpeed;
    }
    return EffectiveWalkSpeed(creature);
}
