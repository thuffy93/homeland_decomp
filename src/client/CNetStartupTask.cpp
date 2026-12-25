// All functions match.
//
// Client network root: owns the sockets and the startup task, configures the
// mps layer (buffer sizes, cipher key, message-ID table) and brings the
// network interface up from the saved network settings.
#include "game/CSocket.h"
#include "game/NetStartupTask.h"

// Saved network settings (main.dol, 0x428 bytes).
struct NetSettings {
    /* 0x000 */ u8 unk0[4];
    /* 0x004 */ int unk4;
    /* 0x008 */ int unk8;
    /* 0x00C */ int unkC;
    /* 0x010 */ char dhcpHostName[0x101];
    /* 0x111 */ char pppUser[0x101];
    /* 0x212 */ char pppPassword[0x206];
    /* 0x418 */ u32 ipAddress;
    /* 0x41C */ u32 netmask;
    /* 0x420 */ u32 gateway;
    /* 0x424 */ u8 unk424[4];
};

// Interface configuration handed to the mps library.
struct NetConfig {
    /* 0x00 */ int unk0;
    /* 0x04 */ int unk4;
    /* 0x08 */ u16 unk8;
    /* 0x0C */ u8 unkC[0xC];
    /* 0x18 */ const char* pppUser;
    /* 0x1C */ const char* pppPassword;
    /* 0x20 */ u8 unk20;
    /* 0x21 */ u8 unk21;
    /* 0x22 */ u8 unk22;
    /* 0x24 */ u16 unk24;
    /* 0x28 */ const char* dhcpHostName;
    /* 0x2C */ u32 ipAddress;
    /* 0x30 */ u32 netmask;
    /* 0x34 */ u32 broadcast;
    /* 0x38 */ u32 gateway;
    /* 0x3C */ int unk3C;
    /* 0x40 */ int unk40;
};

// A session's buffer sizes (two sessions: the game socket's and the master server's).
struct MpsBufferConfig {
    /* 0x0 */ int mSendSize;
    /* 0x4 */ int mReceiveSize;
    /* 0x8 */ u16 mMaxMessage;
};

// A session's cipher setup (see docs/NETWORK.md): handshake key, key and buffer sizes,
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
    /* 0x04 */ int unk4;
    /* 0x08 */ u16 unk8;
    /* 0x0C */ MpsBufferConfig* buffers;
    /* 0x10 */ MpsCipherConfig* cipher;
    /* 0x14 */ u8 unk14;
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
extern NetSettings lbl_8017C848;
extern int lbl_804D9550;
extern int lbl_804D9554;
extern int lbl_804D9558;
extern int lbl_804D955C;
extern int lbl_804D9560;
extern u8 lbl_804D9564;
extern u8 lbl_804D956C;
extern u16 lbl_804D9586;
extern int lbl_804D9588;
extern int lbl_804D958C;
extern int lbl_804D9590;
extern int lbl_804D9594;
extern int lbl_804D9598;
extern const ColorBytes lbl_804D9948;
extern const ColorBytes lbl_804D994C;
extern const char lbl_800E2E10[]; // "abcdefgh"
extern const char lbl_800E2E1C[]; // "abcdefgh"
extern u8 lbl_800F4BE8[];
extern const u16 lbl_3_rodata_4A7A0[];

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
CSocketPS lbl_3_bss_54BE0; // the game socket
static NetConfig sNetConfig;
static CNetStartupTask sNetStartupTask;
static NetLinkTask sNetLinkTask;
static NetCallback sCallback;
CSocketMS lbl_3_bss_55E28; // the master-server socket
static MpsConfig sMpsConfig;
MpsBufferConfig lbl_3_bss_57F40[2]; // buffer sizes
MpsCipherConfig lbl_3_bss_57F58[2]; // cipher setup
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
        lbl_3_bss_54BE0.Init();
        lbl_3_bss_55E28.Init();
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
    sMpsConfig.mode = NetSettingsMpsMode(&lbl_8017C848);
    sMpsConfig.unk4 = lbl_804D9558;
    sMpsConfig.buffers = lbl_3_bss_57F40;
    sMpsConfig.cipher = lbl_3_bss_57F58;
    sMpsConfig.unk14 = 2;
    sMpsConfig.unk8 = lbl_804D9586;
    memset(lbl_3_bss_57F40, 0, sizeof(lbl_3_bss_57F40));
    memset(lbl_3_bss_57F58, 0, sizeof(lbl_3_bss_57F58));
    MpsBufferConfig* buffer = &lbl_3_bss_57F40[0];
    MpsCipherConfig* cipher = &lbl_3_bss_57F58[0];
    buffer->mSendSize = lbl_804D9550;
    buffer->mReceiveSize = lbl_804D9554;
    buffer->mMaxMessage = 0x200;
    cipher->mOn = lbl_804D9564;
    cipher->mKey = lbl_800E2E10;
    cipher->mKeyLength = strlen(cipher->mKey);
    cipher->mClientKeyLength = 0x10;
    cipher->mSessionKeyLength = 0x10;
    cipher->mBlockLength = 0x200;
    cipher->mHeaderLength = 2;
    cipher->mPlainIds = lbl_3_rodata_4A7A0;
    cipher->mPlainIdCount = 0x1E6;
    buffer = &lbl_3_bss_57F40[1];
    cipher = &lbl_3_bss_57F58[1];
    buffer->mSendSize = lbl_804D955C;
    buffer->mReceiveSize = lbl_804D9560;
    buffer->mMaxMessage = 0x400;
    cipher->mOn = lbl_804D956C;
    cipher->mKey = lbl_800E2E1C;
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
    sNetConfig.unk0 = 0;
    NetSettings* settings = &lbl_8017C848;
    sNetConfig.unk4 = 0;
    sNetConfig.unk8 = settings->unkC;
    sNetConfig.unk3C = settings->unk4;
    sNetConfig.unk40 = settings->unk8;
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
    sNetConfig.unk20 = 1;
    sNetConfig.unk21 = 1;
    sNetConfig.unk22 = 1;
    sNetConfig.unk24 = lbl_804D9588;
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
        lbl_3_bss_54BE0.OnError(0);
        lbl_3_bss_55E28.OnError(0);
        sNetStartupTask.Abort();
    }
    sCallback.fn(sCallback.ctx, ok);
}

void NetUpdate() {
    NetErrorWatchUpdate(&sNetLinkTask);
    sNetStartupTask.Update();
    lbl_3_bss_54BE0.Update();
    lbl_3_bss_55E28.Update();
}

// The colours are the plain struct: with Color (a declared default constructor) the
// socket state is loaded before the copy.
void NetDrawStatus() {
    ColorBytes color;
    color = lbl_804D994C;
    if (lbl_3_bss_54BE0.mState == 5 && IsBelow500((u32)lbl_3_bss_54BE0.mRtt)) {
        color = lbl_804D9948;
    }
    Setup2DTexturedTinted();
    BeginTexQuadsColored(1, 3, color);
    EmitTexQuadS16(lbl_800F4BE8, lbl_804D958C, lbl_804D9590, lbl_804D9594, lbl_804D9598, 0);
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
