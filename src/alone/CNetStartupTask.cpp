// The network start-up (alone): no network stack; "starting" opens the
// local link (game/LocalLink.h) and the task's steps are the link client's
// calls. Placeholder names (client CNetStartupTask.cpp has the full one).
#include "types.h"
#include "game/NetStartupTask.h"
#include "game/CSocket.h"
#include "game/common.h"

#define HANG() while (true) {}

// The client end of the local link (unk_01A960.cpp).
struct LocalClient {
    u8 m0[0x44];
};

extern "C" {
void OpenLocalLink(); // opens the local link (unk_01B72C.cpp)
void fn_2_1B784(); // closes it
int fn_2_1A960(LocalClient* c);
int fn_2_1A978(LocalClient* c);
void fn_2_1A990(); // (these ignore the client)
void fn_2_1A994();
int fn_2_1A9A4();
int fn_2_1A9AC();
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

extern "C" u8 fn_2_9255C();
extern "C" void fn_2_92580();

// NetInit.
extern "C" void AloneNetInit() {
    sStarted = fn_2_9255C();
    if (sStarted) {
        lbl_2_bss_46A00.Init();
    }
}

// NetTerm.
extern "C" void AloneNetTerm() {
    fn_2_92580();
}

extern "C" u8 fn_2_9255C() {
    OpenLocalLink();
    return 1;
}

extern "C" void fn_2_92580() {
    sTask.Abort();
    fn_2_1B784();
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

// NetUpdate (fn_3_74918 in client).
extern "C" void AloneNetUpdate() {
    sTask.Update();
    lbl_2_bss_46A00.Update();
}

// NetDrawStatus.
extern "C" void AloneNetDrawStatus() {}

int CNetStartupTask::Unk08() {
    return fn_2_1A960(&sClient);
}

void CNetStartupTask::Unk0C() {
    fn_2_1A978(&sClient);
}

void CNetStartupTask::Unk10() {
    fn_2_1A990();
}

void CNetStartupTask::Unk14() {
    fn_2_1A994();
}

int CNetStartupTask::Unk18() {
    return fn_2_1A9A4();
}

int CNetStartupTask::Unk1C() {
    return fn_2_1A9AC();
}

int CNetStartupTask::Unk20() {
    return 0;
}

void CNetStartupTask::Unk24() {}
