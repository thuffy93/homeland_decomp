#ifndef GAME_CAMERA_H
#define GAME_CAMERA_H

#include "types.h"

// Part of the camera that follows the local player (gCamera+0x110 in
// client). Placeholder names.
struct CameraFollow {
    void Hold();    // fn_3_17C70: stop following
    void Release(); // fn_3_17A30: follow again
};

// The game camera (gCamera). alone's has 0x44 bytes less before these
// fields. Placeholder names.
struct Camera {
#ifdef MODULE_ALONE
    /* 0x000 */ u8 unk0[0xCC];
#else
    /* 0x000 */ u8 unk0[0x110];
#endif
    CameraFollow mFollow;
    u8 unkFollow[0xD0 - 1];
    u8 mShaking;
    f32 mShake;
};

extern Camera gCamera;

#endif
