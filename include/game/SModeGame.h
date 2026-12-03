#ifndef GAME_SMODEGAME_H
#define GAME_SMODEGAME_H

#include "types.h"
#include "game/Mode.h"

class SSocketMS;

extern "C" void fn_4_3C700(void* p); // the clock's constructor (unk_03C700; placeholder)

// The host's game mode (server; RTTI "SModeGame", mode 0x11): runs the
// hosted world, reports it to the master server and clears it when the
// game ends. SModeGameInit constructs it (the constructor is inline).
class SModeGame : public Mode {
public:
    SModeGame() : Mode(0x11) { fn_4_3C700(mClock); }
    virtual void Enter();
    virtual void Exit();
    virtual void Update();
    virtual void Draw();

    void SetStep(int step);
    void UpdateWait();
    void UpdatePlay();
    static void OnPlayerList(void* ctx, void* reply);
    static void OnReported(void* ctx, int result);
    static void OnText(void* ctx, const char* text);
    static int OnNotice(void* ctx, void* reply);
    void StopReporting();
    void ClearWorld(int kind);
    void UpdateClear();
    static void OnNetStartup(void* ctx, bool ok);
    static SModeGame* Get(); // the current mode (it must be this one)
    static void Nop();

    /* 0x410 */ int mStep; // 0 wait for the god system, 1 play, 2 clear, 3 ended, 4 failed
    /* 0x414 */ SSocketMS* mSocket;
    /* 0x418 */ s8 mReporting;     // reports the world to the master server
    /* 0x41A */ s16 mReportTimer;  // seconds until the next report
    /* 0x41C */ s8 mPlayersAsked;  // (mode 0x12) the master server was asked for the players
    /* 0x420 */ u32 mClock[0x94 / 4]; // (unk_03C700; placeholder)
};

#endif
