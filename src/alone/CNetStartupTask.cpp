// The network start-up (alone): no network stack; "starting" opens the
// local link (game/LocalLink.h) and the task's steps are the link client's
// calls. Placeholder names (client CNetStartupTask.cpp has the full one).
#include "types.h"
#include "game/NetStartupTask.h"
#include "game/CSocket.h"
#include "game/common.h"

#define HANG() while (true) {}

// The client end of the local link (LocalLinkClient.cpp).
struct LocalClient {
    u8 m0[0x44];
};

extern "C" {
void OpenLocalLink(); // opens the local link (LocalLinkState.cpp)
void CloseLocalLink(); // closes it
int StartLocalLink(LocalClient* c);
int StartLocalLinkBlocking(LocalClient* c);
void CancelLocalLinkStart(); // (these ignore the client)
void StopLocalLink();
int PollLocalLinkStart();
int IsLocalLinkUp();
}

class CNetStartupTask : public NetStartupTask {
public:
    CNetStartupTask() {}
    virtual int Unk08();
    virtual void Unk0C();
    virtual void Unk10();
    virtual void Unk14();
    virtual int Unk18();
    virtual int Unk1C();
    virtual int Unk20();
    virtual void Unk24();
};

static s8 sStarted;
extern "C" {
CSocketPS lbl_2_bss_46A00; // the game socket (NetMsg.cpp's lbl_3_bss_54BE0)
}
static LocalClient sClient;
static CNetStartupTask sTask;

extern "C" u8 AloneNetSetup();
extern "C" void AloneNetShutdown();

// NetInit.
extern "C" void AloneNetInit() {
    sStarted = AloneNetSetup();
    if (sStarted) {
        lbl_2_bss_46A00.Init();
    }
}

// NetTerm.
extern "C" void AloneNetTerm() {
    AloneNetShutdown();
}

extern "C" u8 AloneNetSetup() {
    OpenLocalLink();
    return 1;
}

extern "C" void AloneNetShutdown() {
    sTask.Abort();
    CloseLocalLink();
}

// NetStart (NetConnectTask.cpp).
extern "C" void AloneNetStart(void* ctx, void (*callback)(void* ctx, int result), int arg) {
    if (sTask.mState != 0) {
        HANG();
    }
    if (!sStarted) {
        HANG();
    }
    sTask.Start(ctx, callback, arg);
}

// NetUpdate (ClientNetUpdate in client).
extern "C" void AloneNetUpdate() {
    sTask.Update();
    lbl_2_bss_46A00.Update();
}

// NetDrawStatus.
extern "C" void AloneNetDrawStatus() {}

int CNetStartupTask::Unk08() {
    return StartLocalLink(&sClient);
}

void CNetStartupTask::Unk0C() {
    StartLocalLinkBlocking(&sClient);
}

void CNetStartupTask::Unk10() {
    CancelLocalLinkStart();
}

void CNetStartupTask::Unk14() {
    StopLocalLink();
}

int CNetStartupTask::Unk18() {
    return PollLocalLinkStart();
}

int CNetStartupTask::Unk1C() {
    return IsLocalLinkUp();
}

int CNetStartupTask::Unk20() {
    return 0;
}

void CNetStartupTask::Unk24() {}
