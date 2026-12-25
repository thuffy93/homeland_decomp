// The offline host's network root (alone; RTTI "SNetStartupTask"): the
// local link's host end (LocalLink.cpp) stands in for the player server
// system, so starting the "network" only opens the link; the alone
// counterpart of server SNetStartupTask.cpp. Other units call these by
// their address names. Placeholder names.
#include "types.h"
#include "game/NetStartupTask.h"

class LocalLink; // LocalLink.cpp

// The link's start parameters (unused by the local link).
struct NetConfig {
    /* 0x0 */ int unk0;
};

class SNetStartupTask : public NetStartupTask {
public:
    SNetStartupTask() {}
    virtual int Unk08();
    virtual void Unk0C();
    virtual void Unk10();
    virtual void Unk14();
    virtual int Unk18();
    virtual int Unk1C();
    virtual int Unk20();
    virtual void Unk24();
};

extern "C" {
void OSYieldThread(void);
extern LocalLink lbl_2_bss_2934; // the link (LocalLink.cpp)
extern int lbl_2_bss_2C88;       // the host is connected (LocalLinkState.cpp)
int LocalLinkHostStart(LocalLink* link, const NetConfig* config);  // opens it
int LocalLinkHostStartBlocking(LocalLink* link, const NetConfig* config);  // (blocking)
void LocalLinkHostStop(LocalLink* link);                          // closes it
int LocalLinkHostPoll(LocalLink* link);                           // polls it
void UpdateLocalLink(LocalLink* link);                          // its frame
}
void ResetHostMsg();
void ResetHostMsg2();
void OpenHostMsg();
void CloseHostMsg();
void GameObjectStart();
void GameObjectStop();

// (Other units call these by their address names.)
#define NetSetup AloneHostNetSetup
#define NetShutdown AloneHostNetShutdown
#define NetStart AloneHostNetStart
#define NetUpdate HostNetUpdate
extern "C" {
void NetSetup();
void NetShutdown();
void NetStart(int a, int b, int c);
void NetUpdate();
}

#define HANG() while (true) {}

LocalLink* gClientsActive;
static NetConfig sNetConfig;
static SNetStartupTask sNetStartupTask;
u8 lbl_2_bss_49BA0; // the world was continued/published

void NetSetup() {
    gClientsActive = &lbl_2_bss_2934;
    ResetHostMsg();
}

void NetShutdown() {
    sNetStartupTask.Abort();
    ResetHostMsg2();
    for (int i = 0; i < 100; i++) {
        OSYieldThread();
    }
}

void NetStart(int a, int b, int c) {
    if (sNetStartupTask.mState != 0) {
        HANG();
    }
    sNetStartupTask.Start((void*)a, (NetStartupTask::Callback)b, c);
}

void NetUpdate() {
    UpdateLocalLink(gClientsActive);
    sNetStartupTask.Update();
    OSYieldThread();
}

int SNetStartupTask::Unk08() {
    return LocalLinkHostStart(gClientsActive, &sNetConfig);
}

void SNetStartupTask::Unk0C() {
    LocalLinkHostStartBlocking(gClientsActive, &sNetConfig);
}

void SNetStartupTask::Unk10() {}

void SNetStartupTask::Unk14() {
    LocalLink* link = gClientsActive;
    CloseHostMsg();
    GameObjectStop();
    LocalLinkHostStop(link);
    for (int i = 0; i < 100; i++) {
        OSYieldThread();
    }
}

int SNetStartupTask::Unk18() {
    return LocalLinkHostPoll(gClientsActive);
}

int SNetStartupTask::Unk1C() {
    return lbl_2_bss_2C88;
}

int SNetStartupTask::Unk20() {
    GameObjectStart();
    OpenHostMsg();
    return 0;
}

void SNetStartupTask::Unk24() {}
