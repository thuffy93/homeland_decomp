// Server network root (RTTI "SNetStartupTask"): owns the player server
// system (gClientsActive) and the master-server socket, configures the mps
// layer (buffer sizes, cipher keys, message-ID table) and brings the network
// interface up from the saved network settings; the host counterpart of the
// client's CNetStartupTask.cpp. Other units call these by their address
// names. Placeholder names.
#include "types.h"
#include "game/SSocketMS.h"
#include "game/NetStartupTask.h"
#include "game/GodState.h"

// Saved network settings (main.dol, 0x428 bytes).
struct NetSettings {
    /* 0x000 */ u8 type[4];
    /* 0x004 */ int dns1;
    /* 0x008 */ int dns2;
    /* 0x00C */ int mtu;
    /* 0x010 */ char dhcpHostName[0x101];
    /* 0x111 */ char pppUser[0x101];
    /* 0x212 */ char pppPassword[0x206];
    /* 0x418 */ u32 ipAddress;
    /* 0x41C */ u32 netmask;
    /* 0x420 */ u32 gateway;
    /* 0x424 */ u8 loaded[4];
};

// Interface configuration handed to the mps library (mpsServerSystem.h's
// mpsNetStartParams, which clashes with SSocketMS.h).
struct NetConfig {
    /* 0x00 */ int callback;
    /* 0x04 */ int context;
    /* 0x08 */ u16 mtu;
    /* 0x0C */ u8 unkC[0xC];
    /* 0x18 */ const char* pppUser;
    /* 0x1C */ const char* pppPassword;
    /* 0x20 */ u8 noAccomp;
    /* 0x21 */ u8 noPcomp;
    /* 0x22 */ u8 noMagic;
    /* 0x24 */ u16 connectTimeout;
    /* 0x28 */ const char* dhcpHostName;
    /* 0x2C */ u32 ipAddress;
    /* 0x30 */ u32 netmask;
    /* 0x34 */ u32 broadcast;
    /* 0x38 */ u32 gateway;
    /* 0x3C */ int dns1;
    /* 0x40 */ int dns2;
};

// The mps server layer's set-up (placeholder field names).
struct MpsServerConfig {
    /* 0x00 */ int mode;
    /* 0x04 */ int tcpWindowSize;
    /* 0x08 */ u16 etherBufferCount;
    /* 0x0C */ void* gameObject;
    /* 0x10 */ s16 tickRate;
    /* 0x12 */ s16 maxClients;
    /* 0x14 */ int sendSize;
    /* 0x18 */ int recvSize;
    /* 0x1C */ s16 maxMessage;
    /* 0x1E */ s16 messageCount;
    /* 0x20 */ int timeout;
    /* 0x24 */ u8 cipher;
    /* 0x28 */ const char* key;
    /* 0x2C */ s16 keyLength;
    /* 0x2E */ s16 sendKeyLength;
    /* 0x30 */ int rekey;
    /* 0x34 */ s16 recvKeyLength;
    /* 0x38 */ const u16* msgIds;
    /* 0x3C */ s16 msgIdCount;
    /* 0x40 */ int linkSendSize;
    /* 0x44 */ int linkRecvSize;
    /* 0x48 */ s16 linkMaxMessage;
    /* 0x4A */ s16 linkMessageCount;
    /* 0x4C */ int keepAlive;
    /* 0x50 */ u8 linkCipher;
    /* 0x54 */ const char* key2;
    /* 0x58 */ s16 key2Length;
    /* 0x5A */ s16 linkSendKeyLength;
    /* 0x5C */ s16 linkRecvKeyLength;
    /* 0x60 */ int linkPlainIds;
    /* 0x64 */ s16 linkPlainCount;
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

struct NetCallback {
    void* ctx;
    void (*fn)(void* ctx, bool ok);
};

extern "C" {
extern NetSettings gNetSettings;
extern int kServerTcpWindowSize;
extern u16 kEtherBufferCount;
extern int kServerSendBufferSize;
extern int kServerReceiveBufferSize;
extern int kServerMessageCount;
extern u8 kPlayerLinkCipherOn;
extern int kServerRekeyInterval;
extern int kServerMasterSendBufferSize;
extern int kServerMasterReceiveBufferSize;
extern int kServerMasterMessageCount;
extern int kMasterKeepAliveInterval;
extern u8 kMasterLinkCipherOn;
extern int kPppConnectTimeout;
extern const u16 kHostPort; // the listen port
extern const u8 kSocketNoDelay;
extern const u8 kSocketKeepAlive;
extern int kOnlineLabelLeft;
extern int kOnlineLabelTop;
extern int kOnlineLabelRight;
extern int kOnlineLabelBottom;
extern const Color kOnlineLabelColor;
extern const char kPlayerLinkCipherKey[];
extern const char kMasterLinkCipherKey[];
extern u8 kRectOnlineLabel[];
extern void* gGameObject;

void* memset(void* p, int c, u32 n);
u32 strlen(const char* s);
int NetSettingsMpsMode(NetSettings* settings);
void* GameHeapAlloc(int heap, void* p);
void GameHeapFree(void* p);
void OSYieldThread(void);
void SetLoadingScreenStyle(int);
void Setup2DTexturedTinted(void);
void BeginTexQuadsColored(int, int, Color);
void EndPrims2D(void);
void EmitTexQuadS16(u8* p, s16 x, s16 y, s16 w, s16 h, int);

void MpsServerGetConfig(MpsServerConfig* config);   // the defaults
u8 MpsServerConfigure(MpsServerConfig* config);     // configures the layer
void* MpsServerMemorySize(void);                     // its memory
u8 MpsServerSetMemory(void* heap, void* p);
mpsPlayerServerSystem* MpsServerCreate(void);    // the player server system
void MpsServerDestroy(void);
void MpsDisconnectAllClients(mpsPlayerServerSystem* sys);
extern const u16 gPlainMessageIds[];      // the message IDs

// mpsPlayerServerSystem's (by symbol: SSocketMS.h's partial class lacks them).
void Update__21mpsPlayerServerSystemFv(mpsPlayerServerSystem* sys);
void StopListening__21mpsPlayerServerSystemFv(mpsPlayerServerSystem* sys);
void NetStop__21mpsPlayerServerSystemFv(mpsPlayerServerSystem* sys);
int NetStop2__21mpsPlayerServerSystemFv(mpsPlayerServerSystem* sys);
int NetPoll__21mpsPlayerServerSystemFv(mpsPlayerServerSystem* sys);
int IsLinkUp__21mpsPlayerServerSystemFv(mpsPlayerServerSystem* sys);
int NetStart__21mpsPlayerServerSystemFP17mpsNetStartParams(mpsPlayerServerSystem* sys, const NetConfig* p);
int NetStartBlocking__21mpsPlayerServerSystemFP17mpsNetStartParams(mpsPlayerServerSystem* sys, const NetConfig* p);
u8 Listen__21mpsPlayerServerSystemFUsUcUc(mpsPlayerServerSystem* sys, u16 port, u8 a, u8 b);

// The link-up helper (NetLinkTask; by address name).
void NetErrorWatchStart(NetLinkTask* task, void* ctx, void (*callback)(void* ctx, bool ok));
void NetErrorWatchStop(NetLinkTask* task);
void NetErrorWatchUpdate(NetLinkTask* task);
u8 NetLinkShowingError(NetLinkTask* task);
}
void ResetHostMsg();
void ResetHostMsg2();
void OpenHostMsg();
void CloseHostMsg();
void GameObjectStart();
void GameObjectStop();

// (Other units call these by their address names.)
#define NetSetup ServerNetSetup
#define NetShutdown ServerNetShutdown
#define NetStart ServerNetStart
#define NetIsBusy ServerNetIsBusy
#define NetIsUp IsNetworkUp
#define NetUpdate HostNetUpdate
#define NetDrawStatus ServerNetDrawStatus
#define NetLinkStart ServerNetLinkStart
#define NetLinkStop ServerNetLinkStop
extern "C" {
void NetSetup();
void NetShutdown();
void NetStart(int a, int b, int c);
bool NetIsBusy();
bool NetIsUp();
void NetUpdate();
void NetDrawStatus();
void NetLinkStart(void* ctx, void (*callback)(void* ctx, bool ok));
void NetLinkStop();
}

#define HANG() while (true) {}
mpsPlayerServerSystem* gClientsActive;
static NetConfig sNetConfig;
static SNetStartupTask sNetStartupTask;
u8 gHostReady; // the world was continued/published
static NetLinkTask sNetLinkTask;
static NetCallback sCallback;
SSocketMS gSSocketMS; // the master-server socket
static void* sHeap;

static void LoadConfig();
static void LoadPPP(NetSettings* settings);
static void LoadDHCP(NetSettings* settings);
static void LoadStatic(NetSettings* settings);
static void OnLinkDone(void* ctx, bool ok);

void NetSetup() {
    sCallback.ctx = NULL;
    sCallback.fn = NULL;
    sHeap = NULL;
    MpsServerConfig config;
    memset(&config, 0, sizeof(config));
    MpsServerGetConfig(&config);
    config.mode = NetSettingsMpsMode(&gNetSettings);
    config.tcpWindowSize = kServerTcpWindowSize;
    config.gameObject = &gGameObject;
    config.etherBufferCount = kEtherBufferCount;
    config.tickRate = 0x1E;
    config.maxClients = 0x23;
    config.sendSize = kServerSendBufferSize;
    config.recvSize = kServerReceiveBufferSize;
    config.maxMessage = 0x200;
    config.messageCount = kServerMessageCount;
    config.timeout = 0;
    config.cipher = kPlayerLinkCipherOn;
    config.key = kPlayerLinkCipherKey;
    config.keyLength = strlen(kPlayerLinkCipherKey);
    config.sendKeyLength = 0x10;
    config.rekey = kServerRekeyInterval;
    config.recvKeyLength = 0x10;
    config.msgIds = gPlainMessageIds;
    config.msgIdCount = 0x1E6;
    config.linkSendSize = kServerMasterSendBufferSize;
    config.linkRecvSize = kServerMasterReceiveBufferSize;
    config.linkMaxMessage = 0x400;
    config.linkMessageCount = kServerMasterMessageCount;
    config.keepAlive = kMasterKeepAliveInterval;
    config.linkCipher = kMasterLinkCipherOn;
    config.key2 = kMasterLinkCipherKey;
    config.key2Length = strlen(kMasterLinkCipherKey);
    config.linkSendKeyLength = 0x10;
    config.linkRecvKeyLength = 0x10;
    config.linkPlainIds = 0;
    config.linkPlainCount = 0;
    if (!MpsServerConfigure(&config)) {
        HANG();
    }
    void* p = MpsServerMemorySize();
    if (p == NULL) {
        HANG();
    }
    sHeap = GameHeapAlloc(2, p);
    if (sHeap == NULL) {
        HANG();
    }
    if (!MpsServerSetMemory(sHeap, p)) {
        HANG();
    }
    gClientsActive = MpsServerCreate();
    if (gClientsActive == NULL) {
        HANG();
    }
    gSSocketMS.Reset();
    ResetHostMsg();
}

void NetShutdown() {
    sNetStartupTask.Abort();
    ResetHostMsg2();
    gSSocketMS.Close2();
    for (int i = 0; i < 100; i++) {
        OSYieldThread();
    }
    if (gClientsActive != NULL) {
        MpsServerDestroy();
    }
    if (sHeap != NULL) {
        GameHeapFree(sHeap);
        sHeap = NULL;
    }
}

void NetStart(int a, int b, int c) {
    if (sNetStartupTask.mState != 0) {
        HANG();
    }
    LoadConfig();
    SetLoadingScreenStyle(2);
    sNetStartupTask.Start((void*)a, (NetStartupTask::Callback)b, c);
}

bool NetIsBusy() {
    return sNetStartupTask.mState != 0;
}

bool NetIsUp() {
    return sNetStartupTask.mState == 2;
}

static void LoadConfig() {
    MpsServerConfig config;
    MpsServerGetConfig(&config);
    memset(&sNetConfig, 0, sizeof(sNetConfig));
    sNetConfig.callback = 0;
    NetSettings* settings = &gNetSettings;
    sNetConfig.context = 0;
    sNetConfig.mtu = settings->mtu;
    sNetConfig.dns1 = settings->dns1;
    sNetConfig.dns2 = settings->dns2;
    switch (config.mode) {
    case 1:
        LoadPPP(settings);
        break;
    case 2:
        LoadDHCP(settings);
        break;
    case 3:
        LoadStatic(settings);
        break;
    }
}

static void LoadPPP(NetSettings* settings) {
    sNetConfig.pppUser = settings->pppUser;
    sNetConfig.pppPassword = settings->pppPassword;
    sNetConfig.noAccomp = 1;
    sNetConfig.noPcomp = 1;
    sNetConfig.noMagic = 1;
    sNetConfig.connectTimeout = kPppConnectTimeout;
}

static void LoadDHCP(NetSettings* settings) {
    if (settings->dhcpHostName[0]) {
        sNetConfig.dhcpHostName = settings->dhcpHostName;
    }
}

static void LoadStatic(NetSettings* settings) {
    sNetConfig.ipAddress = settings->ipAddress;
    sNetConfig.netmask = settings->netmask;
    sNetConfig.broadcast = settings->ipAddress | ~settings->netmask;
    sNetConfig.gateway = settings->gateway;
}

void NetUpdate() {
    NetErrorWatchUpdate(&sNetLinkTask);
    if (!NetLinkShowingError(&sNetLinkTask)) {
        Update__21mpsPlayerServerSystemFv(gClientsActive);
    }
    sNetStartupTask.Update();
    OSYieldThread();
    gSSocketMS.Update();
}

void NetDrawStatus() {
    Setup2DTexturedTinted();
    BeginTexQuadsColored(1, 3, kOnlineLabelColor);
    EmitTexQuadS16(kRectOnlineLabel, kOnlineLabelLeft, kOnlineLabelTop, kOnlineLabelRight, kOnlineLabelBottom, 0);
    EndPrims2D();
}

void NetLinkStart(void* ctx, void (*callback)(void* ctx, bool ok)) {
    sCallback.fn = callback;
    sCallback.ctx = ctx;
    NetErrorWatchStart(&sNetLinkTask, ctx, OnLinkDone);
}

void NetLinkStop() {
    NetErrorWatchStop(&sNetLinkTask);
    sCallback.ctx = NULL;
    sCallback.fn = NULL;
}

static void OnLinkDone(void* ctx, bool ok) {
    if (ok) {
        MpsDisconnectAllClients(gClientsActive);
        gHostReady = 0;
        gActingList.mHandler.ResetShutdown();
        gSSocketMS.OnError(0);
        sNetStartupTask.Abort();
    }
    sCallback.fn(sCallback.ctx, ok);
}

int SNetStartupTask::Unk08() {
    return NetStart__21mpsPlayerServerSystemFP17mpsNetStartParams(gClientsActive, &sNetConfig);
}

void SNetStartupTask::Unk0C() {
    NetStartBlocking__21mpsPlayerServerSystemFP17mpsNetStartParams(gClientsActive, &sNetConfig);
}

void SNetStartupTask::Unk10() {
    NetStop2__21mpsPlayerServerSystemFv(gClientsActive);
}

void SNetStartupTask::Unk14() {
    mpsPlayerServerSystem* const sys = gClientsActive;
    if (*(int*)((u8*)sys + 0x8C) == 1) {
        MpsDisconnectAllClients(sys);
        StopListening__21mpsPlayerServerSystemFv(sys);
        for (int i = 0; i < 10; i++) {
            OSYieldThread();
        }
    }
    gSSocketMS.Close();
    CloseHostMsg();
    GameObjectStop();
    NetStop__21mpsPlayerServerSystemFv(sys);
    for (int i = 0; i < 100; i++) {
        OSYieldThread();
    }
}

int SNetStartupTask::Unk18() {
    return NetPoll__21mpsPlayerServerSystemFv(gClientsActive);
}

int SNetStartupTask::Unk1C() {
    return IsLinkUp__21mpsPlayerServerSystemFv(gClientsActive);
}

int SNetStartupTask::Unk20() {
    u16 port = kHostPort;
    u8 a = kSocketNoDelay;
    u8 b = kSocketKeepAlive;
    if (!Listen__21mpsPlayerServerSystemFUsUcUc(gClientsActive, port, a, b)) {
        return -0x3E6;
    }
    GameObjectStart();
    OpenHostMsg();
    gSSocketMS.AcquireMessage();
    return 0;
}

void SNetStartupTask::Unk24() {}
