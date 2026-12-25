// The lobby timer (client): the countdown to a game (with the player
// count) shown in a corner and refreshed every frame, the request to leave
// the lobby, and a second countdown the host can show. Placeholder names.
#include "types.h"
#include "game/RelFrame.h"
#include "game/NetMsg.h"
#include "game/Mode.h"
#include "game/common.h"

extern "C" {
void* CurrentGameMode();                       // the play mode (placeholder)
void GameModeEnd(void* mode, int id, int a); // changes mode
void StoreSystemSave(void (*done)());         // saves the settings (main.dol)
extern int kCountdownFrameX; // the timer's place
extern int kCountdownFrameY;
}
int CountPlayers();
const char* FormatTime(u32 frames, int players);
const char* FormatTime2(u32 frames);
extern Mode* gCurrentMode;

// A link's state (main.dol; as in GameModeSystems.cpp).
struct LinkState {
    /* 0x00 */ s8 mActive;
    /* 0x01 */ u8 unk1[0x2E];
    /* 0x2F */ s8 mUnsaved;
};
extern LinkState gJoinedWorld;

// The frames' closed flag.
static const u8 sClosed = 0x40;

int gLobbyTimerState; // (sState) 0 off, 1 counting, 2 leaving, 3 left, 4 waiting, 5 the host's countdown
static int sTimer;
static FrameText* sFrame;
static s8 sShown;

static char sNone[8] = "";

extern "C" void CloseLobbyTimerFrame();
extern "C" void TickLobbyTimer();
extern "C" void StartLobbyTimeUpExit();
extern "C" void TickHostCountdown();
extern "C" void ConfirmLobbyTimeUp();

extern "C" void ResetLobbyTimer() {
    gLobbyTimerState = 0;
    sTimer = 0;
    sFrame = 0;
    sShown = 0;
}

extern "C" void StartLobbyTimer() {
    ResetLobbyTimer();
    if (NetMsgBegin(0x168)) {
        NetMsgEnd();
    }
    gLobbyTimerState = 1;
}

extern "C" void StopLobbyTimer() {
    if (gLobbyTimerState >= 4 || gLobbyTimerState < 2) {
        CloseLobbyTimerFrame();
        gLobbyTimerState = 0;
    }
}

extern "C" void UpdateLobbyTimer() {
    switch (gLobbyTimerState) {
    case 1:
        TickLobbyTimer();
        break;
    case 2:
        StartLobbyTimeUpExit();
        break;
    case 3:
        break;
    case 5:
        TickHostCountdown();
        break;
    }
}

extern "C" void TickLobbyTimer() {
    if (sFrame) {
        if (--sTimer < 0) {
            sTimer = 0;
        }
        if (sTimer > 0 && (u32)sTimer % 18000 == 0) {
            if (NetMsgBegin(0x168)) {
                NetMsgEnd();
            }
        }
        int code = (int)FormatTime(sTimer, CountPlayers());
        sFrame->SetCode(code);
    }
}

extern "C" void PsOn_02E6(const int* msg) {
    if (gLobbyTimerState == 1) {
        sTimer = msg[0];
        if (!sFrame) {
            sFrame = new FrameText(kCountdownFrameX, kCountdownFrameY, sNone);
        }
    }
}

extern "C" void PsOn_02E7() {
    CloseLobbyTimerFrame();
    gLobbyTimerState = 2;
}

extern "C" void StartLobbyTimeUpExit() {
    Mode* mode = gCurrentMode;
    if ((u8)(mode ? mode->mId == 11 : false)) {
        LinkState* s = &gJoinedWorld;
        if (s->mActive) {
            s->mUnsaved = 0;
        }
        StoreSystemSave(ConfirmLobbyTimeUp);
        gLobbyTimerState = 3;
    }
}

extern "C" void ConfirmLobbyTimeUp() {
    if (NetMsgBegin(0x169)) {
        NetMsgEnd();
    }
    gLobbyTimerState = 0;
}

extern "C" void WaitForHostCountdown() {
    if (gLobbyTimerState != 0) {
        while (true) {
        }
    }
    gLobbyTimerState = 4;
}

// The host's countdown: whether to show it, and from how far.
struct CountMsg {
    s8 mShow;
    int mFrames;
};

extern "C" void PsOn_02E8(const CountMsg* msg) {
    sShown = msg->mShow;
    sTimer = msg->mFrames;
    CloseLobbyTimerFrame();
    if (sShown) {
        sFrame = new FrameText(kCountdownFrameX, kCountdownFrameY, sNone);
    }
    gLobbyTimerState = 5;
}

extern "C" void TickHostCountdown() {
    if (sShown) {
        if (--sTimer < 0) {
            sTimer = 0;
        }
        int code = (int)FormatTime2(sTimer);
        sFrame->SetCode(code);
    }
}

extern "C" void PsOn_02E9() {
    GameModeEnd(CurrentGameMode(), 11, 1);
    gLobbyTimerState = 0;
}

extern "C" void CloseLobbyTimerFrame() {
    if (sFrame) {
        ((u8*)sFrame)[2] |= sClosed;
        sFrame = 0;
    }
}
