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
void fn_80006350(void (*done)());         // waits for the network (main.dol)
extern int lbl_804D959C; // the timer's place
extern int lbl_804D95A0;
}
int CountPlayers();
const char* FormatTime(u32 frames, int players);
const char* FormatTime2(u32 frames);
extern Mode* gCurrentMode;

// A link's state (main.dol; as in unk_05CA5C.cpp).
struct LinkState {
    /* 0x00 */ s8 mActive;
    /* 0x01 */ u8 unk1[0x2E];
    /* 0x2F */ s8 m2F;
};
extern LinkState lbl_8017C660;

// The frames' closed flag.
static const u8 sClosed = 0x40;

int lbl_3_bss_5BC14; // (sState) 0 off, 1 counting, 2 leaving, 3 left, 4 waiting, 5 the host's countdown
static int sTimer;
static FrameText* sFrame;
static s8 sShown;

static char sNone[8] = "";

extern "C" void fn_3_83484();
extern "C" void fn_3_8310C();
extern "C" void fn_3_83274();
extern "C" void fn_3_833E4();
extern "C" void fn_3_832F4();

extern "C" void fn_3_83008() {
    lbl_3_bss_5BC14 = 0;
    sTimer = 0;
    sFrame = 0;
    sShown = 0;
}

extern "C" void fn_3_83028() {
    fn_3_83008();
    if (NetMsgBegin(0x168)) {
        NetMsgEnd();
    }
    lbl_3_bss_5BC14 = 1;
}

extern "C" void fn_3_83068() {
    if (lbl_3_bss_5BC14 >= 4 || lbl_3_bss_5BC14 < 2) {
        fn_3_83484();
        lbl_3_bss_5BC14 = 0;
    }
}

extern "C" void fn_3_830AC() {
    switch (lbl_3_bss_5BC14) {
    case 1:
        fn_3_8310C();
        break;
    case 2:
        fn_3_83274();
        break;
    case 3:
        break;
    case 5:
        fn_3_833E4();
        break;
    }
}

extern "C" void fn_3_8310C() {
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
    if (lbl_3_bss_5BC14 == 1) {
        sTimer = msg[0];
        if (!sFrame) {
            sFrame = new FrameText(lbl_804D959C, lbl_804D95A0, sNone);
        }
    }
}

extern "C" void PsOn_02E7() {
    fn_3_83484();
    lbl_3_bss_5BC14 = 2;
}

extern "C" void fn_3_83274() {
    Mode* mode = gCurrentMode;
    if ((u8)(mode ? mode->mId == 11 : false)) {
        LinkState* s = &lbl_8017C660;
        if (s->mActive) {
            s->m2F = 0;
        }
        fn_80006350(fn_3_832F4);
        lbl_3_bss_5BC14 = 3;
    }
}

extern "C" void fn_3_832F4() {
    if (NetMsgBegin(0x169)) {
        NetMsgEnd();
    }
    lbl_3_bss_5BC14 = 0;
}

extern "C" void fn_3_83330() {
    if (lbl_3_bss_5BC14 != 0) {
        while (true) {
        }
    }
    lbl_3_bss_5BC14 = 4;
}

// The host's countdown: whether to show it, and from how far.
struct CountMsg {
    s8 mShow;
    int mFrames;
};

extern "C" void PsOn_02E8(const CountMsg* msg) {
    sShown = msg->mShow;
    sTimer = msg->mFrames;
    fn_3_83484();
    if (sShown) {
        sFrame = new FrameText(lbl_804D959C, lbl_804D95A0, sNone);
    }
    lbl_3_bss_5BC14 = 5;
}

extern "C" void fn_3_833E4() {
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
    lbl_3_bss_5BC14 = 0;
}

extern "C" void fn_3_83484() {
    if (sFrame) {
        ((u8*)sFrame)[2] |= sClosed;
        sFrame = 0;
    }
}
