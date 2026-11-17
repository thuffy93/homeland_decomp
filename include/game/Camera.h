#ifndef GAME_CAMERA_H
#define GAME_CAMERA_H

#include "types.h"
#include "game/common.h"

// Ground lookup returned by Camera::GetField (fn_3_BBC0). Placeholder
// names.
struct CameraField {
    f32 GroundY(const Vec3* pos, f32 fallback); // fn_3_14148
};

class CCreature;

// The part of the camera that follows the local player (gCamera+0x110 in
// client, +0xCC in alone). Placeholder names.
struct CameraFollow {
    void Hold();    // fn_3_17C70: stop following
    void Release(); // fn_3_17A30: follow again
    void MoveTo(const Vec3* pos, int frames, int a);              // fn_3_17DC4
    void Follow(CCreature* creature, const f32* focus, int a, int b); // fn_3_17EE4

    /* 0x00 */ u8 unk0[0x18];
    /* 0x18 */ f32 mFocus[3];
    /* 0x24 */ u8 unk24[0xC];
    /* 0x30 */ u8 mHeld;
    /* 0x31 */ u8 unk31[0x9F];
    /* 0xD0 */ u8 mShaking;
    /* 0xD4 */ f32 mShake;
    /* 0xD8 */ u8 unkD8[0x10];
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
