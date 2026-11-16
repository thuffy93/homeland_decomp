#ifndef GAME_CMODEGAMEINIT_H
#define GAME_CMODEGAMEINIT_H

#include "game/Mode.h"

// First mode of alone/client: sets up the game task lists, then runs the
// login / world-setup states until CModeGame takes over (mode ID 10).
class CModeGameInit : public Mode {
public:
    CModeGameInit(int resume);
    virtual ~CModeGameInit() {}
    virtual void Enter();
    virtual void Exit();
    virtual void Update();
    virtual void Draw();

    void UpdateFlowA();
    void UpdateFlowB();
    static void OnNetStartup(CModeGameInit* self, bool ok); // client only

    static CModeGameInit* sInstance;

    /* 0x410 */ int mStep;
    /* 0x414 */ int mResume;
};

#endif
