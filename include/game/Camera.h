#ifndef GAME_CAMERA_H
#define GAME_CAMERA_H

#include "types.h"
#include "game/common.h"

// Ground lookup returned by Camera::GetField (fn_3_BBC0). Placeholder
// names.
struct CameraField {
    f32 GroundY(const Vec3* pos, f32 fallback); // fn_3_14148
    u8 HasGround(const Vec3* pos);              // fn_3_141B4
    u8 IsBlocked(const Vec2* from, const Vec2* to); // fn_3_16C9C: line of sight blocked (placeholder)
};

class CCreature;

// The part of the camera that follows the local player (gCamera+0x110 in
// client, +0xCC in alone; unk_0172C4.cpp). Placeholder names.
struct CameraFollow {
    void Hold();    // fn_3_17C70: stop following
    void Release(); // fn_3_17A30: follow again
    void MoveTo(const Vec3* pos, int frames, int a);              // fn_3_17DC4
    void Follow(CCreature* creature, const Vec3* focus, int a, int b); // fn_3_17EE4
    void Track(CCreature* creature, int a, int b);                // fn_3_18000
    void SetDistance(f32 distance, int frames, int a);            // fn_3_180A0
    void SetPitch(f32 pitch, int frames, int a);                  // fn_3_18130
    void SetRoll(f32 roll, int frames, int a);                    // fn_3_181A8
    void ResetDistance();                                         // fn_3_18364 (placeholder)
    u8 ShakeAt(const Vec2* pos, f32 radius); // fn_3_17D68 (placeholder)
    void Reset();                                                 // fn_3_183F4

    // The camera's state (saved at mSaved* while scripted).
    /* 0x00 */ struct ModelSkeleton* mModel;    // the camera model
    /* 0x04 */ struct ModelSkeleton* mOverride; // a model's camera in use instead
    /* 0x08 */ u8 mMode;  // 2 = scripted (placeholder)
    /* 0x0C */ f32 mFov;  // degrees
    /* 0x10 */ f32 mDistance;
    /* 0x14 */ f32 mPitch;
    /* 0x18 */ Vec3 mFocus; // the eye
    /* 0x24 */ Vec3 mTarget;
    /* 0x30 */ u8 mHeld;
    /* 0x31 */ u8 unk31[3];
    /* 0x34 */ u8 mSavedMode;
    /* 0x38 */ f32 mSavedFov;
    /* 0x3C */ f32 mDefaultDistance;
    /* 0x40 */ f32 mDefaultPitch;
    /* 0x44 */ Vec3 mSavedFocus;
    /* 0x50 */ Vec3 mSavedTarget;
    /* 0x5C */ u8 mSavedHeld;
    /* 0x5D */ u8 unk5D[7];
    // Tweens: the target, the distance, the pitch and the roll.
    /* 0x64 */ Vec3 mMoveTo;
    /* 0x70 */ Vec3 mMoveFrom;
    /* 0x7C */ Vec3 mMoveStep;
    /* 0x88 */ s16 mMoveFrames;
    /* 0x8A */ s16 mMoveTotal;
    /* 0x8C */ int mMoveEase;
    /* 0x90 */ u8 unk90[4];
    /* 0x94 */ f32 mDistTarget;
    /* 0x98 */ f32 mDistStep;
    /* 0x9C */ s16 mDistFrames;
    /* 0x9E */ s16 mDistTotal;
    /* 0xA0 */ int mDistEase;
    /* 0xA4 */ u8 mZoomed;
    /* 0xA8 */ f32 mZoomDistance;
    /* 0xAC */ f32 mPitchTarget;
    /* 0xB0 */ f32 mPitchStep;
    /* 0xB4 */ s16 mPitchFrames;
    /* 0xB6 */ s16 mPitchTotal;
    /* 0xB8 */ int mPitchEase;
    /* 0xBC */ f32 mRollTarget;
    /* 0xC0 */ f32 mRollStep;
    /* 0xC4 */ s16 mRollFrames;
    /* 0xC6 */ s16 mRollTotal;
    /* 0xC8 */ int mRollEase;
    /* 0xCC */ u8 mSpinning;
    /* 0xCD */ u8 unkCD[3];
    /* 0xD0 */ u8 mShaking;
    /* 0xD4 */ f32 mShake;
    /* 0xD8 */ Vec3 mFollowPos; // the followed point, less mHeight
    /* 0xE4 */ f32 mRoll;
    /* 0xE8 */ f32 mHeight;
    /* 0xEC */ CCreature* mFollowed;
};

// The game camera (gCamera). Placeholder names.
struct Camera {
    CameraField* GetField(); // fn_3_BBC0

#ifdef MODULE_ALONE
    /* 0x000 */ u8 unk0[0xCC];
#else
    /* 0x000 */ u8 unk0[0x110];
#endif
    CameraFollow mFollow;
};

extern Camera gCamera;

#endif
