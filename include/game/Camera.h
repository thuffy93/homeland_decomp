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
// client, +0xCC in alone). Placeholder names.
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

    /* 0x00 */ u8 unk0[8];
    /* 0x08 */ u8 mMode; // 2 = scripted (placeholder)
    /* 0x09 */ u8 unk9[0xF];
    /* 0x18 */ Vec3 mFocus;
    /* 0x24 */ Vec3 mTarget;
    /* 0x30 */ u8 mHeld;
    /* 0x31 */ u8 unk31[0xB];
    /* 0x3C */ f32 mDefaultDistance;
    /* 0x40 */ f32 mDefaultPitch;
    /* 0x44 */ u8 unk44[0x8C];
    /* 0xD0 */ u8 mShaking;
    /* 0xD4 */ f32 mShake;
    /* 0xD8 */ u8 unkD8[4];
    /* 0xDC */ f32 mGroundFallback;
    /* 0xE0 */ u8 unkE0[8];
    /* 0xE8 */ f32 mHeight;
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
