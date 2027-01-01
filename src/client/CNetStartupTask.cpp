// All functions match.
//
// Client network root: owns the sockets and the startup task, configures the
// mps layer (buffer sizes, cipher key, message-ID table) and brings the
// network interface up from the saved network settings.
#include "game/CSocket.h"
#include "game/NetStartupTask.h"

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

// Interface configuration handed to the mps library.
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

// A session's buffer sizes (two sessions: the game socket's and the master server's).
struct MpsBufferConfig {
    /* 0x0 */ int mSendSize;
    /* 0x4 */ int mReceiveSize;
    /* 0x8 */ u16 mMaxMessage;
};

// A session's cipher setup (see docs/game/network.md): handshake key, key and buffer sizes,
// and the table of message IDs sent unencrypted (mpsClientCipherManager.h has the same).
struct MpsCipherConfig {
    /* 0x00 */ u8 mOn;
    /* 0x04 */ const char* mKey;
    /* 0x08 */ u16 mKeyLength;
    /* 0x0A */ u16 mClientKeyLength;
    /* 0x0C */ u16 mSessionKeyLength;
    /* 0x0E */ u16 mBlockLength;
    /* 0x10 */ u16 mHeaderLength;
    /* 0x14 */ const u16* mPlainIds;
    /* 0x18 */ u16 mPlainIdCount;
};

struct MpsConfig {
    /* 0x00 */ int mode;
    /* 0x04 */ int tcpWindowSize;
    /* 0x08 */ u16 etherBufferCount;
    /* 0x0C */ MpsBufferConfig* buffers;
    /* 0x10 */ MpsCipherConfig* cipher;
    /* 0x14 */ u8 configCount;
};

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

struct NetCallback {
    void* ctx;
    void (*fn)(void* ctx, bool ok);
};

extern "C" {
extern NetSettings gNetSettings;
extern int kClientSendBufferSize;
extern int kClientReceiveBufferSize;
extern int kClientTcpWindowSize;
extern int kClientMasterSendBufferSize;
extern int kClientMasterReceiveBufferSize;
extern u8 kPlayerLinkCipherOn;
extern u8 kMasterLinkCipherOn;
extern u16 kEtherBufferCount;
extern int kPppConnectTimeout;
extern int kOnlineLabelLeft;
extern int kOnlineLabelTop;
extern int kOnlineLabelRight;
extern int kOnlineLabelBottom;
extern const ColorBytes kOnlineLabelColor;
extern const ColorBytes kOnlineLabelColorSlow;
extern const char kPlayerLinkCipherKey[]; // "abcdefgh"
extern const char kMasterLinkCipherKey[]; // "abcdefgh"
extern u8 kRectOnlineLabel[];
extern const u16 gPlainMessageIds[];

void* memset(void* p, int c, u32 n);
u32 strlen(const char* s);
int NetSettingsMpsMode(NetSettings* settings);
void* GameHeapAlloc(int heap, void* p);
void GameHeapFree(void* p);
void OSYieldThread(void);
void SetLoadingScreenStyle(int);
void Setup2DTexturedTinted(void);
void BeginTexQuadsColored(int, int, ColorBytes);
void EndPrims2D(void);
void EmitTexQuadS16(u8* p, s16 x, s16 y, s16 w, s16 h, int);

void MpsGetConfig(MpsConfig* config);
u8 MpsSetupLibrary(MpsConfig* config);
void SetPingListenerPort(int);
void* MpsLibraryHeapSize(void);
u8 MpsSetLibraryHeap(void* heap, void* p);
u8 MpsCreateSessions(void);
u8 OpenPingListener(void);
void ClosePingListener(void);
void MpsTerminateLibrary(void);
int MpsStartLink(NetConfig* config);
void MpsStartLinkBlocking(NetConfig* config);
void MpsStopLink(void);
void MpsAbortLink(void);
int MpsPollLinkStart(void);
int MpsIsLinkUp(void);

// The link-up helper (NetLinkTask, NetErrorWatch.cpp; by address name).
void NetErrorWatchStart(NetLinkTask* task, void* ctx, void (*callback)(void* ctx, bool ok));
void NetErrorWatchStop(NetLinkTask* task);
void NetErrorWatchUpdate(NetLinkTask* task);
}

u8 IsBelow500(u16 value); // the round trip is under 500 ms

// (Other units call these by their address names.)
#define NetInit ClientNetInit
#define NetTerm ClientNetTerm
#define NetStart ClientNetStart
#define NetIsBusy ClientNetIsBusy
#define NetIsUp IsNetworkUp
#define NetLinkStart ClientNetLinkStart
#define NetLinkStop ClientNetLinkStop
#define NetUpdate ClientNetUpdate
#define NetDrawStatus DrawNetStatusIcon
extern "C" {
void NetInit();
void NetTerm();
void NetStart(int a, int b, int c);
bool NetIsBusy();
bool NetIsUp();
void NetLinkStart(void* ctx, void (*callback)(void* ctx, bool ok));
void NetLinkStop();
void NetUpdate();
void NetDrawStatus();
}

#define HANG() while (true) {}

static s8 sStarted;
// The sockets and the mps configurations are globals: the login, world and
// zone states, NetMsg, ManualMsgSender, CMyPlayer_2 and CSocket use them too.
CSocketPS gSocketPS; // the game socket
static NetConfig sNetConfig;
static CNetStartupTask sNetStartupTask;
static NetLinkTask sNetLinkTask;
static NetCallback sCallback;
CSocketMS gCSocketMS; // the master-server socket
static MpsConfig sMpsConfig;
MpsBufferConfig gMpsBufferConfigs[2]; // buffer sizes
MpsCipherConfig gMpsCipherConfigs[2]; // cipher setup
static void* sHeap;

static u8 NetSetup();
void NetShutdown();
static void LoadConfig();
static void LoadPPP(NetSettings* settings);
static void LoadDHCP(NetSettings* settings);
static void LoadStatic(NetSettings* settings);
static void OnLinkDone(void* ctx, bool ok);

void NetInit() {
    sStarted = NetSetup();
    if (sStarted) {
        gSocketPS.Init();
        gCSocketMS.Init();
    }
}

void NetTerm() {
    NetShutdown();
}

static u8 NetSetup() {
    sCallback.ctx = NULL;
    sCallback.fn = NULL;
    sHeap = NULL;
    memset(&sMpsConfig, 0, sizeof(sMpsConfig));
    MpsGetConfig(&sMpsConfig);
    sMpsConfig.mode = NetSettingsMpsMode(&gNetSettings);
    sMpsConfig.tcpWindowSize = kClientTcpWindowSize;
    sMpsConfig.buffers = gMpsBufferConfigs;
    sMpsConfig.cipher = gMpsCipherConfigs;
    sMpsConfig.configCount = 2;
    sMpsConfig.etherBufferCount = kEtherBufferCount;
    memset(gMpsBufferConfigs, 0, sizeof(gMpsBufferConfigs));
    memset(gMpsCipherConfigs, 0, sizeof(gMpsCipherConfigs));
    MpsBufferConfig* buffer = &gMpsBufferConfigs[0];
    MpsCipherConfig* cipher = &gMpsCipherConfigs[0];
    buffer->mSendSize = kClientSendBufferSize;
    buffer->mReceiveSize = kClientReceiveBufferSize;
    buffer->mMaxMessage = 0x200;
    cipher->mOn = kPlayerLinkCipherOn;
    cipher->mKey = kPlayerLinkCipherKey;
    cipher->mKeyLength = strlen(cipher->mKey);
    cipher->mClientKeyLength = 0x10;
    cipher->mSessionKeyLength = 0x10;
    cipher->mBlockLength = 0x200;
    cipher->mHeaderLength = 2;
    cipher->mPlainIds = gPlainMessageIds;
    cipher->mPlainIdCount = 0x1E6;
    buffer = &gMpsBufferConfigs[1];
    cipher = &gMpsCipherConfigs[1];
    buffer->mSendSize = kClientMasterSendBufferSize;
    buffer->mReceiveSize = kClientMasterReceiveBufferSize;
    buffer->mMaxMessage = 0x400;
    cipher->mOn = kMasterLinkCipherOn;
    cipher->mKey = kMasterLinkCipherKey;
    cipher->mKeyLength = strlen(cipher->mKey);
    cipher->mClientKeyLength = 0x10;
    cipher->mSessionKeyLength = 0x10;
    cipher->mBlockLength = 0x400;
    cipher->mHeaderLength = 0;
    cipher->mPlainIds = 0;
    cipher->mPlainIdCount = 0;
    if (!MpsSetupLibrary(&sMpsConfig)) {
        return 0;
    }
    SetPingListenerPort(0x32);
    void* p = MpsLibraryHeapSize();
    if (p == NULL) {
        return 0;
    }
    sHeap = GameHeapAlloc(2, p);
    if (sHeap == NULL) {
        HANG();
    }
    if (!MpsSetLibraryHeap(sHeap, p)) {
        HANG();
    }
    if (!MpsCreateSessions()) {
        HANG();
    }
    if (!OpenPingListener()) {
        HANG();
    }
    return 1;
}

void NetShutdown() {
    if (sStarted) {
        sNetStartupTask.Abort();
        ClosePingListener();
        MpsTerminateLibrary();
        sStarted = 0;
    }
    for (int i = 0; i < 100; i++) {
        OSYieldThread();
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
    if (!sStarted) {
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
    memset(&sNetConfig, 0, sizeof(sNetConfig));
    sNetConfig.callback = 0;
    NetSettings* settings = &gNetSettings;
    sNetConfig.context = 0;
    sNetConfig.mtu = settings->mtu;
    sNetConfig.dns1 = settings->dns1;
    sNetConfig.dns2 = settings->dns2;
    switch (sMpsConfig.mode) {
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

void NetLinkStart(void* ctx, void (*callback)(void* ctx, bool ok)) {
    sCallback.ctx = ctx;
    sCallback.fn = callback;
    NetErrorWatchStart(&sNetLinkTask, ctx, OnLinkDone);
}

void NetLinkStop() {
    NetErrorWatchStop(&sNetLinkTask);
    sCallback.ctx = NULL;
    sCallback.fn = NULL;
}

static void OnLinkDone(void* ctx, bool ok) {
    if (ok) {
        gSocketPS.OnError(0);
        gCSocketMS.OnError(0);
        sNetStartupTask.Abort();
    }
    sCallback.fn(sCallback.ctx, ok);
}

void NetUpdate() {
    NetErrorWatchUpdate(&sNetLinkTask);
    sNetStartupTask.Update();
    gSocketPS.Update();
    gCSocketMS.Update();
}

// The colours are the plain struct: with Color (a declared default constructor) the
// socket state is loaded before the copy.
void NetDrawStatus() {
    ColorBytes color;
    color = kOnlineLabelColorSlow;
    if (gSocketPS.mState == 5 && IsBelow500((u32)gSocketPS.mRtt)) {
        color = kOnlineLabelColor;
    }
    Setup2DTexturedTinted();
    BeginTexQuadsColored(1, 3, color);
    EmitTexQuadS16(kRectOnlineLabel, kOnlineLabelLeft, kOnlineLabelTop, kOnlineLabelRight, kOnlineLabelBottom, 0);
    EndPrims2D();
}

int CNetStartupTask::Unk08() {
    return MpsStartLink(&sNetConfig);
}

void CNetStartupTask::Unk0C() {
    MpsStartLinkBlocking(&sNetConfig);
}

void CNetStartupTask::Unk10() {
    MpsStopLink();
}

void CNetStartupTask::Unk14() {
    MpsAbortLink();
}

int CNetStartupTask::Unk18() {
    return MpsPollLinkStart();
}

int CNetStartupTask::Unk1C() {
    return MpsIsLinkUp();
}

int CNetStartupTask::Unk20() {
    return 0;
}

void CNetStartupTask::Unk24() {}
