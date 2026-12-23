#ifndef GAME_PLAYERMOTIONPOSE_H
#define GAME_PLAYERMOTIONPOSE_H
#include "types.h"

struct PlayerMotionPose {
    /* 0x00 */ f32 mValues[7];
};
extern const PlayerMotionPose gPlayerMotionPoses[14][60]; // PlayerMotionPoses.cpp

#endif
