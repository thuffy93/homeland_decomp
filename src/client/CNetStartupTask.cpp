// 27 of 28 functions match (including the compiler-generated destructors of
// the three global objects); see the NONMATCHING notes below.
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
extern const Color lbl_804D9948;
extern const Color lbl_804D994C;
extern const char lbl_800E2E10[]; // "abcdefgh"
extern const char lbl_800E2E1C[]; // "abcdefgh"
extern u8 lbl_800F4BE8[];
extern const u16 lbl_3_rodata_4A7A0[];

void* memset(void* p, int c, u32 n);
u32 strlen(const char* s);
int fn_80021388(NetSettings* settings);
void* fn_800182A8(int heap, void* p);
void fn_80018378(void* p);
void OSYieldThread(void);
void fn_8002D210(int);
void Setup2DTexturedTinted(void);
void fn_8002FAA4(int, int, Color);
void EndPrims2D(void);
void EmitTexQuadS16(u8* p, s16 x, s16 y, s16 w, s16 h, int);
u8 fn_3_8BCD0(u16);

void MpsGetConfig(MpsConfig* config);
u8 MpsSetupLibrary(MpsConfig* config);
void fn_3_A1B8C(int);
void* MpsLibraryHeapSize(void);
u8 MpsSetLibraryHeap(void* heap, void* p);
u8 MpsCreateSessions(void);
u8 fn_3_A1B04(void);
void fn_3_A1AA0(void);
void MpsTerminateLibrary(void);
int MpsStartLink(NetConfig* config);
void MpsStartLinkBlocking(NetConfig* config);
void MpsStopLink(void);
void fn_3_9FD34(void);
int MpsPollLinkStart(void);
int fn_3_9FD14(void);
}

// (Other units call these by their address names.)
#define NetInit fn_3_74310
#define NetTerm fn_3_74360
#define NetStart fn_3_74644
#define NetIsBusy fn_3_746C8
#define NetIsUp fn_3_746E0
#define NetLinkStart fn_3_74820
#define NetLinkStop fn_3_74868
#define NetUpdate fn_3_74918
#define NetDrawStatus fn_3_74964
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
    sMpsConfig.mode = fn_80021388(&lbl_8017C848);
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
    fn_3_A1B8C(0x32);
    void* p = MpsLibraryHeapSize();
    if (p == NULL) {
        return 0;
    }
    sHeap = fn_800182A8(2, p);
    if (sHeap == NULL) {
        HANG();
    }
    if (!MpsSetLibraryHeap(sHeap, p)) {
        HANG();
    }
    if (!MpsCreateSessions()) {
        HANG();
    }
    if (!fn_3_A1B04()) {
        HANG();
    }
    return 1;
}

void NetShutdown() {
    if (sStarted) {
        sNetStartupTask.Abort();
        fn_3_A1AA0();
        MpsTerminateLibrary();
        sStarted = 0;
    }
    for (int i = 0; i < 100; i++) {
        OSYieldThread();
    }
    if (sHeap != NULL) {
        fn_80018378(sHeap);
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
    fn_8002D210(2);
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
    sNetLinkTask.Start(ctx, OnLinkDone);
}

void NetLinkStop() {
    sNetLinkTask.Stop();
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
    sNetLinkTask.Update();
    sNetStartupTask.Update();
    lbl_3_bss_54BE0.Update();
    lbl_3_bss_55E28.Update();
}

// NONMATCHING: one load (lbl_3_bss_54BE0.mState) is scheduled before the color copy
// in ours, after its first byte in the original. No effect (2026-12-24): the state or
// the whole test in an inline, a socket pointer or reference, the color built by
// initialiser, copy function, bytes, ?: or if/else, non-const color externs; nor
// (2026-12-25) nested ifs, a switch, a bool local or the casts of mState and mRtt.
void NetDrawStatus() {
    Color color;
    color = lbl_804D994C;
    if (lbl_3_bss_54BE0.mState == 5 && fn_3_8BCD0((u32)lbl_3_bss_54BE0.mRtt)) {
        color = lbl_804D9948;
    }
    Setup2DTexturedTinted();
    fn_8002FAA4(1, 3, color);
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
    fn_3_9FD34();
}

int CNetStartupTask::Unk18() {
    return MpsPollLinkStart();
}

int CNetStartupTask::Unk1C() {
    return fn_3_9FD14();
}

int CNetStartupTask::Unk20() {
    return 0;
}

void CNetStartupTask::Unk24() {}
