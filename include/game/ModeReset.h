#ifndef GAME_MODERESET_H
#define GAME_MODERESET_H

#include "game/Mode.h"

// Mode that tears the game down and resets the console (mode ID 9).
class ModeReset : public Mode {
public:
    ModeReset(bool hotReset);
    virtual ~ModeReset() {}
    virtual void Enter();
    virtual void Exit();
    virtual void Update();
    virtual void Draw();

    /* 0x410 */ int mStep;
    /* 0x414 */ s8 mHotReset;
};

#endif
