// The network library's bring-up: DHCP or PPPoE over the main.dol stack,
// reported through the configuration's callback; the socket callback tables.
// NONMATCHING: draft.
#define MPSCOMM_STATES_DECL_ONLY
#include "types.h"
#include "game/mtStream.h"
#include "game/NetMessage.h"

extern "C" {
void* memcpy(void* dst, const void* src, u32 n);
void* memset(void* dst, int c, u32 n);
void* memmove(void* dst, const void* src, u32 n);
u32 strlen(const char* s);
struct mtFILE {
    u8 unk0[0x50];
};
extern mtFILE __files[];
int fprintf(mtFILE* f, const char* format, ...);
void abort();
}
#define stderr (&__files[2])
#define OS_TIMER_CLOCK (*(u32*)0x800000F8 / 4)
extern "C" {
s64 OSGetTime();
void OSYieldThread();
s16 tcp_create();
s16 tcp_connect(s16 socket, void* address, u16 port, int flags);
s16 tcp_send(s16 socket, void* callback, int count, void* buffers);
s16 tcp_receive(s16 socket, void* callback, s16 size, void* buffer);
s16 tcp_cancel(s16 socket, int which);
s16 tcp_abort(s16 socket);
s16 tcp_delete(s16 socket);
s16 fn_8009E4F0(s16 socket, int option, void* value);   // set an option
s16 fn_8009E628(s16 socket, s16* state, int, int, int); // the state
s16 fn_8009E6CC(s16 socket, void* local, u16* localPort, void* remote, u16* remotePort);
}
static const u32 npos = (u32)-1;
static inline u32 max_size() { return (u32)-2; }

#pragma readonly_strings on

struct OSMutex;

extern "C" {
int printf(const char* format, ...);
int fn_800A0998();                                   // the DHCP state
int fn_800A0FD4(int, u32 address, int);              // DHCP release
int DHCP_get_gateway(int, u32* out);
int DHCP_get_dns(int, int, u32* dns1, u32* dns2);
void DHCP_terminate();
s16 GetEtherLinkState();
s16 ppp_init();
s16 ppp_start(void* config);
s16 ppp_stop(void* how);
void ppp_term();
void fn_80075BB4(void* options, int);               // PPP options
void fn_80075C40(void* state);                      // the PPP state
int fn_800A0990();                                   // the DHCP lease state
s16 some_if_init(s16 handle, int, u16 mtu);
s16 if_config(s16 handle, void* config);
s16 route4_add(int, int, u32 gateway);
s16 dns_init();
s16 dns_set_server(void* server);
void OSLockMutex(OSMutex* m);
void OSUnlockMutex(OSMutex* m);
int sscanf(const char* s, const char* format, ...);
u32 strlen(const char* s);
int dns_open_addr(const char* host, u32 length, int type);
int dns_get_addr(int handle, void* out, s16* count, int, u32* ttl, int timeout);
void dns_close(int handle);
s16 fn_80082234();                                   // Ethernet init
void fn_800821D4();                                  // Ethernet term
void fn_800836E4();                                  // Ethernet down
void dns_term();
void OSInitMutex(OSMutex* m);
void avetcp_term();
int avetcp_init();
int fn_80072EFC(void* heap, u32 size);               // the stack's heap
int EXIGetType(int channel, int device, u32* type);
void fn_800730F4(void* settings);                    // the stack's defaults
int fn_80073010(void* settings);                     // the heap the stack needs
s16 if_down(s16 handle, int);
s16 fn_80083704();                                   // the Ethernet interface
int DHCP_init(s16 handle);
int DHCP_hostname(u32 name);
int DHCP_request_nb(int, int, u32 lease, int, u32* address, u32* netmask, u32* broadcast, int retries);
}

// The library's network settings (mpsClientCipherManager.cpp's
// MpsNetSettings).
struct mpsNetSettings {
    /* 0x00 */ u32 mMode;
    /* 0x04 */ u8 (*mCallback)(int status, void* ctx);
    /* 0x08 */ void* mContext;
    /* 0x0C */ u16 mC;
    /* 0x10 */ u32 mServiceName;
    /* 0x14 */ u8 mUseAuth;
    /* 0x15 */ u8 mUseChap;
    /* 0x18 */ u32 m18;
    /* 0x1C */ u16 mMtu;
    /* 0x20 */ u32 mUser;
    /* 0x24 */ u32 mPassword;
    /* 0x28 */ u8 mNoAccomp;
    /* 0x29 */ u8 mNoPcomp;
    /* 0x2A */ u8 mNoMagic;
    /* 0x2C */ u32 mHostName;
    /* 0x30 */ u32 mAddress;
    /* 0x34 */ u32 mNetmask;
    /* 0x38 */ u32 mBroadcast;
    /* 0x3C */ u32 mGateway;
    /* 0x40 */ u32 mDns1;
    /* 0x44 */ u32 mDns2;
};

// The stack's settings (fn_800730F4's).
struct mpsNetDefaults {
    /* 0x00 */ u8 mOnline;
    /* 0x01 */ u8 mLocal;
    /* 0x02 */ u16 m2;
    /* 0x04 */ u16 mSocketMax;
    /* 0x08 */ u32 m8;
    /* 0x0C */ u32 mC;
    /* 0x10 */ u32 m10;
    /* 0x14 */ u16 m14;
    /* 0x18 */ int mTableMode; // 0: by socket, 1: through mSockets
    /* 0x1C */ u16 mTable2Size;
};

struct mpsNetState {
    /* 0x000 */ mpsNetDefaults mDefaults;
    /* 0x020 */ u8 mDefaultsSet;
    /* 0x021 */ u8 mReady;
    /* 0x022 */ u8 mInitialized;
    /* 0x024 */ u32 mHeapSize;
    /* 0x028 */ void* mHeap;
    /* 0x02C */ mpsNetSettings mSettings;
    /* 0x074 */ u32 mDevice;
    /* 0x078 */ u32 mAddress;
    /* 0x07C */ u32 mNetmask;
    /* 0x080 */ u32 mBroadcast;
    /* 0x084 */ u32 mGateway;
    /* 0x088 */ u32 mDns1;
    /* 0x08C */ u32 mDns2;
    /* 0x090 */ s16* mSockets;
    /* 0x094 */ u16 mSocketCount;
    /* 0x098 */ void** mSendCallbacks;
    /* 0x09C */ void** mSendContexts;
    /* 0x0A0 */ OSMutex mSendMutex;
    /* 0x0B8 */ void** mReceiveCallbacks;
    /* 0x0BC */ void** mReceiveContexts;
    /* 0x0C0 */ OSMutex mReceiveMutex;
    /* 0x0D8 */ s16* mTable2;
    /* 0x0DC */ u16 mTable2Count;
    /* 0x0E0 */ void** mTable2Callbacks;
    /* 0x0E4 */ void** mTable2Contexts;
    /* 0x0E8 */ OSMutex mTable2Mutex;
    /* 0x100 */ s64 mDeadline; // (static addressing: link-up deadline)
    /* 0x108 */ int mStatus;
};

static mpsNetState sNet;
static s16 sIfHandle = -1;
static s16 sPppHandle = -1;
static s16 sEtherHandle = -1;

// The PPP state (fn_80075C40).
struct mpsPppState {
    /* 0x00 */ s16 mResult;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 mState;
    /* 0x06 */ s16 mError;
    /* 0x08 */ u8 unk8[8];
    /* 0x10 */ u32 mAddress;
    /* 0x14 */ u32 unk14;
    /* 0x18 */ u32 mDns1;
    /* 0x1C */ u32 mDns2;
    /* 0x20 */ u8 unk20[0x18];
};

static inline int Report() {
    mpsNetSettings* s = &sNet.mSettings;
    if (s->mCallback && !s->mCallback(sNet.mStatus, s->mContext)) {
        return 1;
    }
    return 0;
}

// Gives the DHCP lease back (1 when done).
static inline u8 ReleaseDhcpInline(mpsNetState* n) {
    if (n->mAddress) {
        if (fn_800A0FD4(0, n->mAddress, 1) != 0) {
            return 0;
        }
        int state;
        do {
            OSYieldThread();
            state = fn_800A0998();
            switch (state) {
            case 1:
            case 2:
                return 0;
            case 4:
            case 5:
                return 0;
            case -1:
                printf("DHCP_release_nb timeout\n\n");
                return 0;
            case -2:
                printf("DHCP_release_nb failed\n\n");
                return 0;
            case 0:
            case 3:
            case 6:
                break;
            }
        } while (state != 0);
    }
    DHCP_terminate();
    n->mAddress = 0;
    n->mNetmask = 0;
    n->mBroadcast = 0;
    return 1;
}
#define ReleaseDhcp ReleaseDhcpInline

// Stops PPP and waits for it.
static inline void StopPpp() {
    s16 how;
    memset(&how, 0, 2);
    how = 0;
    ppp_stop(&how);
    mpsPppState q;
    memset(&q, 0, 0x38);
    u8 waiting = 1;
    do {
        OSYieldThread();
        fn_80075C40(&q);
        switch (q.mState) {
        case 0:
        case 5:
            waiting = 0;
            break;
        }
    } while (waiting);
    ppp_term();
    sPppHandle = -1;
}

static inline void StopEther() {
    fn_800836E4();
    sEtherHandle = -1;
    fn_800821D4();
}

// Waits on DHCP.
static inline int WaitDhcp() {
    mpsNetState* n = &sNet;
    OSYieldThread();
    int state = fn_800A0998();
    switch (state) {
    case 0:
        n->mStatus = 1;
        break;
    case 1:
    case 2:
        n->mStatus = 4;
        break;
    case 3:
        if (DHCP_get_gateway(0, &n->mGateway) != 0) {
            return 0x14;
        }
        if (DHCP_get_dns(0, 0, &n->mDns1, &n->mDns2) != 0) {
            return 0x14;
        }
        n->mStatus = 6;
        break;
    case 4:
    case 5:
    case 6:
        return 0x14;
    case -1:
        if (GetEtherLinkState() == 1) {
            printf("DHCP_request_nb timeout\n\n");
            return 0x13;
        }
        return 0xC;
    case -2:
        printf("DHCP_request_nb wait failed. error state (state:%d)\n\n", state);
        return 0x13;
    }
    mpsNetSettings* s = &n->mSettings;
    if (s->mCallback && !s->mCallback(n->mStatus, s->mContext)) {
        ReleaseDhcp(n);
        return 4;
    }
    return 0;
}

static int PollDhcp();

static inline void TakePppAddress(mpsPppState* p) {
    mpsNetSettings* s = &sNet.mSettings;
    sNet.mNetmask = 0;
    sNet.mAddress = p->mAddress;
    sNet.mBroadcast = 0;
    u32 dns1 = s->mDns1;
    if (!dns1) {
        dns1 = p->mDns1;
    }
    sNet.mDns1 = dns1;
    if (!sNet.mSettings.mDns2) {
        sNet.mDns2 = p->mDns2;
    } else {
        sNet.mDns2 = sNet.mSettings.mDns2;
    }
}

static int PollPpp();

// Starts PPPoE with the settings.
static inline int StartPppWith(mpsNetSettings* settings) {
    mpsNetState* n = &sNet;
    s16 handle = ppp_init();
    if (handle < 0) {
        return 0x14;
    }
    sPppHandle = handle;
    struct {
        s16 mFlags;
        s16 m2;
        s16 m4;
        u32 mUser;
        u32 mPassword;
        u32 mServiceName;
        u32 m14;
        u8 unk18[0xC];
        s16 mNoAuth;
        s16 mChap;
        s16 mMtu;
        u8 unk2A[0xA];
        s16 m34;
        s16 m36;
        u8 unk38[4];
        s16 mAccomp;
        s16 mPcomp;
        s16 mMagic;
        u8 unk42[0x2A];
    } config;
    struct {
        s16 m0;
        s16 m2;
        s16 m4;
        s16 m6;
        u8 unk8[0x40];
        u32 m48;
        u32 m4C;
        u32 m50;
        u32 m54;
        u8 unk58[8];
    } options;
    memset(&options, 0, 0x60);
    options.m0 = 1;
    options.m2 = 1;
    options.m4 = 1;
    options.m6 = 0;
    options.m48 = 0;
    options.m4C = 0;
    options.m50 = 0;
    options.m54 = 0;
    fn_80075BB4(&options, 1);
    memset(&config, 0, 0x6C);
    u32 device = n->mDevice;
    config.mFlags = 1;
    if (device - 0x04020000 == 0x200) {
        config.mFlags |= 4;
    }
    mpsNetSettings* s = settings;
    config.m2 = 4;
    config.m4 = 0;
    config.m14 = 0;
    config.mUser = s->mUser;
    config.mPassword = s->mPassword;
    if (device - 0x02020000 == 0) {
        config.mServiceName = s->mServiceName;
    }
    s = settings;
    config.m34 = 4;
    config.mMtu = s->mMtu;
    config.mNoAuth = !s->mUseAuth;
    config.mChap = s->mUseChap != 0;
    if (device - 0x02020000 == 0) {
        config.m36 = 0x5DC;
    }
    s = settings;
    config.mAccomp = !s->mNoAccomp;
    config.mPcomp = !s->mNoPcomp;
    config.mMagic = !s->mNoMagic;
    if (ppp_start(&config) < 0) {
        return 0x14;
    }
    mpsPppState p;
    memset(&p, 0, 0x38);
    n->mStatus = 0;
    return 0;
}

static int StartPpp();

// Whether the link is up.
static inline int LinkUpInline(mpsNetState* n) {
    if (sIfHandle == -1) {
        return 0;
    }
    switch (n->mSettings.mMode) {
    case 0:
    case 1: {
        mpsPppState p;
        memset(&p, 0, 0x38);
        fn_80075C40(&p);
        if (p.mState == 4) {
            return 1;
        }
        return 0;
    }
    case 2:
        if (GetEtherLinkState() != 1) {
            return 0;
        }
        if (fn_800A0990() == 3) {
            return 1;
        }
        return 0;
    case 3:
        if (GetEtherLinkState() == 1) {
            return 1;
        }
        return 0;
    }
    return 0;
}

// Waits for the link with a static address.
static inline int PollStatic(mpsNetState* n) {
    OSYieldThread();
    if (!LinkUpInline(n)) {
        if (OSGetTime() >= n->mDeadline) {
            return 0xC;
        }
        mpsNetSettings* s = &n->mSettings;
        if (s->mCallback && !s->mCallback(5, s->mContext)) {
            return 4;
        }
        return 0;
    }
    if (LinkUpInline(n) != 1) {
        return 0x14;
    }
    mpsNetSettings* s = &n->mSettings;
    n->mStatus = 6;
    if (s->mCallback && !s->mCallback(6, s->mContext)) {
        return 4;
    }
    return 0;
}

static inline int ConfigureInterface(mpsNetState* n) {
    if (sIfHandle == -1) {
        return 0x14;
    }
    struct {
        u32 mLength;
        u32 mAddress;
        u32 mNetmask;
        u32 mBroadcast;
        u8 unk10[0xC];
    } config;
    memset(&config, 0, 0x1C);
    config.mLength = 4;
    config.mAddress = n->mAddress;
    config.mNetmask = n->mNetmask;
    config.mBroadcast = n->mBroadcast;
    if (if_config(sIfHandle, &config)) {
        return 6;
    }
    if (n->mGateway && route4_add(0, 0, n->mGateway)) {
        return 6;
    }
    return 0;
}

static inline int ConfigureDns(mpsNetState* n) {
    if (dns_init()) {
        return 0x14;
    }
    struct {
        u32 mLength;
        u32 mAddress;
    } dns;
    dns.mLength = 4;
    dns.mAddress = n->mDns1;
    if (dns_set_server(&dns)) {
        return 7;
    }
    if (n->mDns1 != n->mDns2 && n->mDns2) {
        struct {
            u32 mLength;
            u32 mAddress;
        } dns2;
        dns2.mLength = 4;
        dns2.mAddress = n->mDns2;
        dns_set_server(&dns2);
    }
    return 0;
}

int mpsNetPoll();

#define OS_TICKS_PER_MS (OS_TIMER_CLOCK / 1000)

// Waits a moment for the interface.
static inline void WaitMs(u32 ms) {
    s64 deadline = (OSGetTime() / OS_TICKS_PER_MS + ms) * OS_TICKS_PER_MS;
    do {
        OSYieldThread();
    } while (OSGetTime() < deadline);
}

static inline int StartEther() {
    if (fn_80082234() < 0) {
        return 0x14;
    }
    s16 handle = fn_80083704();
    if (handle < 0) {
        return 0x14;
    }
    sEtherHandle = handle;
    return 0;
}

static inline int StartDhcp(mpsNetState* n, mpsNetSettings* s) {
    if (DHCP_init(sEtherHandle)) {
        return 0x14;
    }
    if (s->mHostName && DHCP_hostname(s->mHostName)) {
        return 0x14;
    }
    if (DHCP_request_nb(0, 0, 86400, 0, &n->mAddress, &n->mNetmask, &n->mBroadcast, 10)) {
        return 0x14;
    }
    n->mStatus = 0;
    return 0;
}

int mpsNetStart(const mpsNetSettings* settings);

#ifdef MODULE_SERVER
u8 mpsRemoveListenCallback(s16 socket);

u8 mpsSetListenCallback(s16 socket, void* cb, void* ctx);
#endif

// ---- the sockets' completion callbacks -----------------------------------

static inline int FindSocket(mpsNetState* n, s16 socket) {
    u16 i;
    for (i = 0; i < n->mSocketCount; i++) {
        if (socket == n->mSockets[i]) {
            break;
        }
    }
    return i;
}

u8 mpsRemoveReceiveCallback(s16 socket);

u8 mpsSetReceiveCallback(s16 socket, void* cb, void* ctx);

u8 mpsRemoveSendCallback(s16 socket);

u8 mpsSetSendCallback(s16 socket, void* cb, void* ctx);

u8 mpsResolve(const char* host, void* out);

u8 mpsReleaseDhcp();

int mpsConnectDhcp(mpsNetSettings* s);

int mpsConnectPpp(mpsNetSettings* s);

#ifdef MODULE_SERVER
extern "C" int sprintf(char* out, const char* format, ...);

void mpsGetAddressString(char* out);

void mpsGetAddress(u32* out);
#endif

int mpsIsLinkUp();

u8 mpsNetStop();

int mpsNetStartBlocking(const mpsNetSettings* settings);

#ifdef MODULE_SERVER
typedef void (*mpsListenCallback)(int result, s16 socket, int a, int b, void* ctx);
void mpsListenDispatch(int result, s16 socket, int a, int b);

void* mpsGetListenDispatcher();

void mpsListenDispatch(int result, s16 socket, int a, int b);
#endif

// ---- the completion dispatchers -------------------------------------------

typedef void (*mpsSocketCallback)(int result, s16 socket, void* ctx);

void mpsReceiveByTable(int result, s16 socket);
void mpsReceiveDirect(int result, s16 socket);
void mpsSendByTable(int result, s16 socket);
void mpsSendDirect(int result, s16 socket);

void* mpsGetReceiveDispatcher();

void* mpsGetSendDispatcher();

void mpsReceiveByTable(int result, s16 socket);

void mpsReceiveDirect(int result, s16 socket);

void mpsSendByTable(int result, s16 socket);

void mpsSendDirect(int result, s16 socket);

// ---- the library's setup ---------------------------------------------------

void mpsNetTerm();

u8 mpsNetInit();

u8 mpsNetConfigure(const mpsNetDefaults* d);

void mpsNetGetDefaults(mpsNetDefaults* out);

#ifdef MODULE_SERVER
u8 mpsWriteData(NetMessage* msg, const void* data, u16 size);
#endif

u8 mpsWriteKind(NetMessage* msg, u16 kind);

// Writes a message's kind.
u8 mpsWriteKind(NetMessage* msg, u16 kind) {
    *(u16*)msg->mCur = kind;
    msg->mCur += 2;
    return 1;
}

#if defined(MODULE_SERVER)
// Writes raw data into a message.
u8 mpsWriteData(NetMessage* msg, const void* data, u16 size) {
    memcpy(msg->mCur, data, size);
    msg->mCur += size;
    return 1;
}
#endif

// The stack's settings (its defaults until set).
void mpsNetGetDefaults(mpsNetDefaults* out) {
    if (!sNet.mDefaultsSet) {
        memset(&sNet, 0, 0x20);
        sNet.mDefaultsSet = 1;
        sNet.mDefaults.mTableMode = 0;
        sNet.mDefaults.mTable2Size = 0;
    }
    struct {
        s16 mOnline;
        s16 mLocal;
        u16 m4;
        u16 m6;
        u32 m8;
        u32 mC;
        u32 m10;
        u8 unk14[8];
        u16 m1C;
        u8 unk1E[2];
    } settings;
    fn_800730F4(&settings);
    sNet.mDefaults.mOnline = settings.mOnline != 0;
    sNet.mDefaults.mLocal = settings.mLocal != 0;
    sNet.mDefaults.m2 = settings.m4;
    sNet.mDefaults.mSocketMax = settings.m6;
    sNet.mDefaults.m8 = settings.m8;
    sNet.mDefaults.mC = settings.mC;
    sNet.mDefaults.m10 = settings.m10;
    sNet.mDefaults.m14 = settings.m1C;
    out->mOnline = sNet.mDefaults.mOnline;
    out->mLocal = sNet.mDefaults.mLocal;
    out->m2 = sNet.mDefaults.m2;
    out->mSocketMax = sNet.mDefaults.mSocketMax;
    out->m8 = sNet.mDefaults.m8;
    out->mC = sNet.mDefaults.mC;
    out->m10 = sNet.mDefaults.m10;
    out->m14 = sNet.mDefaults.m14;
    out->mTableMode = sNet.mDefaults.mTableMode;
    out->mTable2Size = sNet.mDefaults.mTable2Size;
}

// Sets the stack's settings (counting the heap they need).
u8 mpsNetConfigure(const mpsNetDefaults* d) {
    mpsNetState* n = &sNet;
    n->mDefaults.mOnline = d->mOnline;
    n->mDefaults.mLocal = d->mLocal;
    n->mDefaults.m2 = d->m2;
    n->mDefaults.mSocketMax = d->mSocketMax;
    n->mDefaults.m8 = d->m8;
    n->mDefaults.mC = d->mC;
    n->mDefaults.m10 = d->m10;
    n->mDefaults.m14 = d->m14;
    n->mDefaults.mTableMode = d->mTableMode;
    n->mDefaults.mTable2Size = d->mTable2Size;
    if (n->mReady) {
        mtHeapUnreserve(n->mHeapSize);
        u32 count;
        switch (n->mDefaults.mTableMode) {
        case 0:
            count = 0x8000;
            break;
        case 1:
            count = n->mDefaults.mSocketMax;
            if (count) {
                mtHeapUnreserve(count * 2);
            }
            break;
        default:
            return 0;
        }
        if (count) {
            u32 bytes = count * 4;
            mtHeapUnreserve(bytes);
            mtHeapUnreserve(bytes);
            mtHeapUnreserve(bytes);
            mtHeapUnreserve(bytes);
        }
        u16 count2 = n->mDefaults.mTable2Size;
        if (count2) {
            mtHeapUnreserve(count2 * 2);
            mtHeapUnreserve(count2 * 4);
            mtHeapUnreserve(count2 * 4);
        }
    }
    if (!n->mDefaults.mOnline && !n->mDefaults.mLocal) {
        return 0;
    }
    if (n->mDefaults.m2 > 0x200) {
        return 0;
    }
    if (n->mDefaults.mSocketMax > 0x2000) {
        return 0;
    }
    if ((int)n->mDefaults.m8 >= 0xFFFF) {
        return 0;
    }
    if ((int)n->mDefaults.mC < 0x1000) {
        return 0;
    }
    struct {
        s16 mOnline;
        s16 mLocal;
        u16 m4;
        u16 m6;
        u32 m8;
        u32 mC;
        u32 m10;
        u8 unk14[8];
        u16 m1C;
        u8 unk1E[2];
    } settings;
    memset(&settings, 0, 0x20);
    settings.mOnline = n->mDefaults.mOnline;
    settings.mLocal = n->mDefaults.mLocal;
    settings.m4 = n->mDefaults.m2;
    settings.m6 = n->mDefaults.mSocketMax;
    settings.m8 = n->mDefaults.m8;
    settings.mC = n->mDefaults.mC;
    settings.m10 = n->mDefaults.m10;
    settings.m1C = n->mDefaults.m14;
    int size = fn_80073010(&settings);
    if (size < 0) {
        return 0;
    }
    n->mHeapSize = size;
    mtHeapReserve(size);
    u32 count;
    switch (n->mDefaults.mTableMode) {
    case 0:
        count = 0x8000;
        break;
    case 1:
        count = n->mDefaults.mSocketMax;
        if (count) {
            mtHeapReserve(count * 2);
        }
        break;
    default:
        return 0;
    }
    if (count) {
        u32 bytes = count * 4;
        mtHeapReserve(bytes);
        mtHeapReserve(bytes);
        mtHeapReserve(bytes);
        mtHeapReserve(bytes);
    }
    u16 count2 = n->mDefaults.mTable2Size;
    if (count2) {
        mtHeapReserve(count2 * 2);
        mtHeapReserve(count2 * 4);
        mtHeapReserve(count2 * 4);
    }
    n->mReady = 1;
    n->mDefaultsSet = 1;
    return 1;
}

u8 mpsNetInit() {
    mpsNetState* n = &sNet;
    if (!n->mReady) {
        return 0;
    }
    if (n->mInitialized) {
        return 0;
    }
    u32 count;
    switch (n->mDefaults.mTableMode) {
    case 0:
        count = 0x8000;
        break;
    case 1:
        count = n->mDefaults.mSocketMax;
        if (count) {
            n->mSockets = (s16*)mtHeapAlloc((u16)(count * 2));
            if (!n->mSockets) {
                return 0;
            }
            for (int i = 0; i < (int)count; i++) {
                n->mSockets[i] = -1;
            }
            n->mSocketCount = count;
        }
        break;
    default:
        return 0;
    }
    if (count) {
        u32 bytes = count * 4;
        n->mSendCallbacks = (void**)mtHeapAlloc(bytes);
        n->mSendContexts = (void**)mtHeapAlloc(bytes);
        OSInitMutex(&n->mSendMutex);
        n->mReceiveCallbacks = (void**)mtHeapAlloc(bytes);
        n->mReceiveContexts = (void**)mtHeapAlloc(bytes);
        OSInitMutex(&n->mReceiveMutex);
        if (!n->mSendCallbacks || !n->mSendContexts || !n->mReceiveCallbacks || !n->mReceiveContexts) {
            return 0;
        }
    }
    u16 count2 = n->mDefaults.mTable2Size;
    if (count2) {
        n->mTable2 = (s16*)mtHeapAlloc(count2 * 2);
        if (!n->mTable2) {
            return 0;
        }
        for (int i = 0; i < count2; i++) {
            n->mTable2[i] = -1;
        }
        n->mTable2Count = count2;
        n->mTable2Callbacks = (void**)mtHeapAlloc(count2 * 4);
        n->mTable2Contexts = (void**)mtHeapAlloc(count2 * 4);
        OSInitMutex(&n->mTable2Mutex);
        if (!n->mTable2Callbacks || !n->mTable2Contexts) {
            return 0;
        }
    }
    n->mHeap = mtHeapAlloc(n->mHeapSize);
    if (!n->mHeap) {
        return 0;
    }
    if (fn_80072EFC(n->mHeap, n->mHeapSize)) {
        return 0;
    }
    if (EXIGetType(0, 2, &n->mDevice) == 0) {
        return 0;
    }
    if (avetcp_init()) {
        return 0;
    }
    n->mInitialized = 1;
    return 1;
}

void mpsNetTerm() {
    mpsNetState* n = &sNet;
    if (n->mInitialized) {
        avetcp_term();
        n->mInitialized = 0;
    }
    if (n->mHeap) {
        mtHeapFree(n->mHeap);
        n->mHeap = 0;
    }
    if (n->mSockets) {
        mtHeapFree(n->mSockets);
        n->mSockets = 0;
        n->mSocketCount = 0;
    }
    if (n->mSendCallbacks) {
        mtHeapFree(n->mSendCallbacks);
        n->mSendCallbacks = 0;
    }
    if (n->mSendContexts) {
        mtHeapFree(n->mSendContexts);
        n->mSendContexts = 0;
    }
    if (n->mReceiveCallbacks) {
        mtHeapFree(n->mReceiveCallbacks);
        n->mReceiveCallbacks = 0;
    }
    if (n->mReceiveContexts) {
        mtHeapFree(n->mReceiveContexts);
        n->mReceiveContexts = 0;
    }
    if (n->mTable2) {
        mtHeapFree(n->mTable2);
        n->mTable2 = 0;
        n->mTable2Count = 0;
    }
    if (n->mTable2Callbacks) {
        mtHeapFree(n->mTable2Callbacks);
        n->mTable2Callbacks = 0;
    }
    if (n->mTable2Contexts) {
        mtHeapFree(n->mTable2Contexts);
        n->mTable2Contexts = 0;
    }
    n->mDefaultsSet = 0;
    n->mReady = 0;
}

void mpsSendDirect(int result, s16 socket) {
    mpsNetState* n = &sNet;
    OSLockMutex(&n->mSendMutex);
    mpsSocketCallback cb = (mpsSocketCallback)n->mSendCallbacks[socket];
    if (cb) {
        cb(result, socket, n->mSendContexts[socket]);
    }
    OSUnlockMutex(&n->mSendMutex);
}

void mpsSendByTable(int result, s16 socket) {
    mpsNetState* n = &sNet;
    OSLockMutex(&n->mSendMutex);
    for (u16 i = 0; i < n->mSocketCount; i++) {
        if (socket == n->mSockets[i]) {
            ((mpsSocketCallback)n->mSendCallbacks[i])(result, socket, n->mSendContexts[i]);
            break;
        }
    }
    OSUnlockMutex(&n->mSendMutex);
}

void mpsReceiveDirect(int result, s16 socket) {
    mpsNetState* n = &sNet;
    OSLockMutex(&n->mReceiveMutex);
    mpsSocketCallback cb = (mpsSocketCallback)n->mReceiveCallbacks[socket];
    if (cb) {
        cb(result, socket, n->mReceiveContexts[socket]);
    }
    OSUnlockMutex(&n->mReceiveMutex);
}

void mpsReceiveByTable(int result, s16 socket) {
    mpsNetState* n = &sNet;
    OSLockMutex(&n->mReceiveMutex);
    for (u16 i = 0; i < n->mSocketCount; i++) {
        if (socket == n->mSockets[i]) {
            ((mpsSocketCallback)n->mReceiveCallbacks[i])(result, socket, n->mReceiveContexts[i]);
            break;
        }
    }
    OSUnlockMutex(&n->mReceiveMutex);
}

void* mpsGetSendDispatcher() {
    switch (sNet.mDefaults.mTableMode) {
    case 0:
        return (void*)mpsSendDirect;
    case 1:
        return (void*)mpsSendByTable;
    }
    return 0;
}

void* mpsGetReceiveDispatcher() {
    switch (sNet.mDefaults.mTableMode) {
    case 0:
        return (void*)mpsReceiveDirect;
    case 1:
        return (void*)mpsReceiveByTable;
    }
    return 0;
}

#if defined(MODULE_SERVER)
void mpsListenDispatch(int result, s16 socket, int a, int b) {
    mpsNetState* n = &sNet;
    OSLockMutex(&n->mTable2Mutex);
    for (u16 i = 0; i < n->mTable2Count; i++) {
        if (socket == n->mTable2[i]) {
            ((mpsListenCallback)n->mTable2Callbacks[i])(result, socket, a, b, n->mTable2Contexts[i]);
            break;
        }
    }
    OSUnlockMutex(&n->mTable2Mutex);
}
#endif

#if defined(MODULE_SERVER)
void* mpsGetListenDispatcher() {
    return (void*)mpsListenDispatch;
}
#endif

// Brings the link up with the settings, waiting until it is done.
int mpsNetStartBlocking(const mpsNetSettings* settings) {
    mpsNetState* n = &sNet;
    if (!n->mInitialized) {
        return 1;
    }
    if (sIfHandle != -1) {
        return 2;
    }
    mpsNetSettings* s = &n->mSettings;
    *s = *settings;
    int error;
    if (n->mDevice == 0x02020000) {
        if (settings->mMode != 0) {
            return 3;
        }
        error = mpsConnectPpp(s);
        if (error != 0) {
            return error;
        }
        sIfHandle = sPppHandle;
    } else if (n->mDevice == 0x04020200) {
        switch (settings->mMode) {
        case 1:
            error = mpsConnectPpp(s);
            if (error != 0) {
                if (GetEtherLinkState() != 1) {
                    return 0xC;
                }
                return error;
            }
            sIfHandle = sPppHandle;
            break;
        case 2:
            error = StartEther();
            if (error != 0) {
                return error;
            }
            error = mpsConnectDhcp(s);
            if (error != 0) {
                if (GetEtherLinkState() != 1) {
                    return 0xC;
                }
                return error;
            }
            sIfHandle = sEtherHandle;
            break;
        case 3: {
            error = StartEther();
            if (error != 0) {
                return error;
            }
            WaitMs(10);
            n->mAddress = settings->mAddress;
            n->mNetmask = settings->mNetmask;
            n->mBroadcast = settings->mBroadcast;
            n->mGateway = settings->mGateway;
            n->mDns1 = settings->mDns1;
            n->mDns2 = settings->mDns2;
            sIfHandle = sEtherHandle;
            s64 deadline = (OSGetTime() / OS_TICKS_PER_MS + 5000) * OS_TICKS_PER_MS;
            do {
                OSYieldThread();
                if (s->mCallback && !s->mCallback(5, s->mContext)) {
                    return 4;
                }
                if (OSGetTime() >= deadline) {
                    return 0xC;
                }
            } while (!LinkUpInline(n));
            if (LinkUpInline(n) != 1) {
                return 0x14;
            }
            if (s->mCallback && !s->mCallback(6, s->mContext)) {
                return 4;
            }
            break;
        }
        default:
            return 3;
        }
    } else {
        return 0x14;
    }
    if (s->mC && some_if_init(sIfHandle, 1, s->mC)) {
        return 5;
    }
    error = ConfigureInterface(n);
    if (error != 0) {
        return error;
    }
    return ConfigureDns(n);
}

// Takes the link down.
u8 mpsNetStop() {
    mpsNetState* n = &sNet;
    dns_term();
    if (sIfHandle != -1 && if_down(sIfHandle, 4) == 0) {
        sIfHandle = -1;
    }
    if (n->mDevice == 0x02020000) {
        StopPpp();
    } else if (n->mDevice == 0x04020200) {
        switch (n->mSettings.mMode) {
        case 1:
            StopPpp();
            break;
        case 2:
            ReleaseDhcp(n);
            StopEther();
            break;
        case 3:
            StopEther();
            break;
        }
    }
    n->mStatus = 0;
    return 1;
}

// Whether the link is up.
// The same test as LinkUpInline, written with boolean results.
int mpsIsLinkUp() {
    if (sIfHandle == -1) {
        return 0;
    }
    switch (sNet.mSettings.mMode) {
    case 0:
    case 1: {
        mpsPppState p;
        memset(&p, 0, 0x38);
        fn_80075C40(&p);
        if (p.mState == 4) {
            return 1;
        }
        return 0;
    }
    case 2:
        if (GetEtherLinkState() != 1) {
            return 0;
        }
        return fn_800A0990() == 3;
    case 3:
        return GetEtherLinkState() == 1;
    }
    return 0;
}

#if defined(MODULE_SERVER)
void mpsGetAddress(u32* out) {
    *out = sNet.mAddress;
}
#endif

#if defined(MODULE_SERVER)
// Our address, dotted.
void mpsGetAddressString(char* out) {
    u32 a = sNet.mAddress;
    sprintf(out, "%d.%d.%d.%d", a >> 24, (u8)(a >> 16), (u8)(a >> 8), (u8)a);
}
#endif

// Connects with PPPoE, waiting until it is done.
int mpsConnectPpp(mpsNetSettings* s) {
    int error = StartPppWith(s);
    if (error != 0) {
        return error;
    }
    mpsNetState* n = &sNet;
    mpsPppState p;
    memset(&p, 0, 0x38);
    u8 waiting = 1;
    int status = 0;
    do {
        OSYieldThread();
        fn_80075C40(&p);
        switch (p.mState) {
        case 1:
            status = 1;
            break;
        case 2:
            status = 2;
            break;
        case 3:
            status = 3;
            break;
        case 4:
            status = 6;
            if (p.mResult != 1) {
                return 0x14;
            }
            waiting = 0;
            break;
        case 5:
        case 8:
            switch (p.mError) {
            case 0:
            case 1:
                return 0x14;
            case 2:
                return 0xB;
            case 3:
                return 0x9;
            case 4:
                return 0x14;
            case 5:
                return 0xD;
            case 6:
                return 0xF;
            case 7:
                return 0xE;
            case 8:
                return 0x8;
            case 9:
                return 0x14;
            case 10:
                return 0xA;
            case 11:
                return 0x14;
            case 12:
                return 0x10;
            case 13:
                return 0x14;
            case 14:
                return 0x11;
            case 15:
                return 0x12;
            default:
                return 0x14;
            }
        }
        if (s->mCallback && !s->mCallback(status, s->mContext)) {
            StopPpp();
            return 4;
        }
    } while (waiting);
    n->mNetmask = 0;
    n->mAddress = p.mAddress;
    n->mBroadcast = 0;
    u32 dns1 = s->mDns1;
    if (!dns1) {
        dns1 = p.mDns1;
    }
    n->mDns1 = dns1;
    u32 dns2 = s->mDns2;
    if (!dns2) {
        dns2 = p.mDns2;
    }
    n->mDns2 = dns2;
    return 0;
}

// Connects with DHCP, waiting until it is done.
int mpsConnectDhcp(mpsNetSettings* s) {
    mpsNetState* n = &sNet;
    if (DHCP_init(sEtherHandle)) {
        return 0x14;
    }
    if (s->mHostName && DHCP_hostname(s->mHostName)) {
        return 0x14;
    }
    if (DHCP_request_nb(0, 0, 86400, 0, &n->mAddress, &n->mNetmask, &n->mBroadcast, 10)) {
        return 0x14;
    }
    int status = 0;
    for (;;) {
        OSYieldThread();
        int state = fn_800A0998();
        switch (state) {
        case 0:
            status = 1;
            break;
        case 1:
        case 2:
            status = 4;
            break;
        case 3:
            if (DHCP_get_gateway(0, &n->mGateway) != 0) {
                return 0x14;
            }
            if (DHCP_get_dns(0, 0, &n->mDns1, &n->mDns2) != 0) {
                return 0x14;
            }
            status = 6;
            break;
        case 4:
        case 5:
        case 6:
            return 0x14;
        case -1:
            if (GetEtherLinkState() == 1) {
                printf("DHCP_request_nb timeout\n\n");
                return 0x13;
            }
            return 0xC;
        case -2:
            printf("DHCP_request_nb wait failed. error state (state:%d)\n\n", state);
            return 0x13;
        }
        if (s->mCallback && !s->mCallback(status, s->mContext)) {
            ReleaseDhcp(n);
            return 4;
        }
        if (status == 6) {
            return 0;
        }
    }
}

// (Kept out of line.)
u8 mpsReleaseDhcp() {
    return ReleaseDhcpInline(&sNet);
}

// Resolves a dotted address or a host name.
u8 mpsResolve(const char* host, void* out) {
    struct Address {
        u32 mLength;
        u32 mAddress;
    };
    if (!host) {
        return 0;
    }
    u32 length = strlen(host);
    int a, b, c, d;
    if (length >= 7 && length <= 15 && sscanf(host, "%d.%d.%d.%d", &a, &b, &c, &d) == 4 && a >= 0 && a <= 255 &&
        b >= 0 && b <= 255 && c >= 0 && c <= 255 && d >= 0 && d <= 255) {
        ((Address*)out)->mLength = 4;
        ((Address*)out)->mAddress = (a << 24) | (b << 16) | (c << 8) | d;
        return 1;
    }
    int handle = dns_open_addr(host, strlen(host), 4);
    if (handle < 0) {
        return 0;
    }
    s16 count = 1;
    u32 ttl = 0;
    int result;
    do {
        OSYieldThread();
        result = dns_get_addr(handle, out, &count, 0, &ttl, -1);
    } while (result == -1);
    if (result != 0) {
        dns_close(handle);
        return 0;
    }
    dns_close(handle);
    return 1;
}

u8 mpsSetSendCallback(s16 socket, void* cb, void* ctx) {
    mpsNetState* n = &sNet;
    OSLockMutex(&n->mSendMutex);
    switch (n->mDefaults.mTableMode) {
    case 0:
        n->mSendCallbacks[socket] = cb;
        n->mSendContexts[socket] = ctx;
        break;
    case 1: {
        s16* sockets = n->mSockets;
        u16 i;
        for (i = 0; i < n->mSocketCount; i++) {
            if (socket == sockets[i]) {
                break;
            }
        }
        if (i == n->mSocketCount) {
            for (i = 0; i < n->mSocketCount; i++) {
                if (sockets[i] == -1) {
                    break;
                }
            }
            if (i != n->mSocketCount) {
                sockets[i] = socket;
            } else {
                OSUnlockMutex(&n->mSendMutex);
                return 0;
            }
        }
        n->mSendCallbacks[i] = cb;
        n->mSendContexts[i] = ctx;
        break;
    }
    }
    OSUnlockMutex(&n->mSendMutex);
    return 1;
}

u8 mpsRemoveSendCallback(s16 socket) {
    mpsNetState* n = &sNet;
    OSLockMutex(&n->mSendMutex);
    switch (n->mDefaults.mTableMode) {
    case 0:
        n->mSendCallbacks[socket] = 0;
        n->mSendContexts[socket] = 0;
        break;
    case 1: {
        s16* sockets = n->mSockets;
        u16 i;
        for (i = 0; i < n->mSocketCount; i++) {
            if (socket == sockets[i]) {
                break;
            }
        }
        if (i == n->mSocketCount) {
            OSUnlockMutex(&n->mSendMutex);
            return 0;
        }
        n->mSendCallbacks[i] = 0;
        n->mSendContexts[i] = 0;
        if (!n->mReceiveCallbacks[i] && !n->mReceiveContexts[i]) {
            sockets[i] = -1;
        }
        break;
    }
    }
    OSUnlockMutex(&n->mSendMutex);
    return 1;
}

u8 mpsSetReceiveCallback(s16 socket, void* cb, void* ctx) {
    mpsNetState* n = &sNet;
    OSLockMutex(&n->mReceiveMutex);
    switch (n->mDefaults.mTableMode) {
    case 0:
        n->mReceiveCallbacks[socket] = cb;
        n->mReceiveContexts[socket] = ctx;
        break;
    case 1: {
        s16* sockets = n->mSockets;
        u16 i;
        for (i = 0; i < n->mSocketCount; i++) {
            if (socket == sockets[i]) {
                break;
            }
        }
        if (i == n->mSocketCount) {
            for (i = 0; i < n->mSocketCount; i++) {
                if (sockets[i] == -1) {
                    break;
                }
            }
            if (i != n->mSocketCount) {
                sockets[i] = socket;
            } else {
                OSUnlockMutex(&n->mReceiveMutex);
                return 0;
            }
        }
        n->mReceiveCallbacks[i] = cb;
        n->mReceiveContexts[i] = ctx;
        break;
    }
    }
    OSUnlockMutex(&n->mReceiveMutex);
    return 1;
}

u8 mpsRemoveReceiveCallback(s16 socket) {
    mpsNetState* n = &sNet;
    OSLockMutex(&n->mReceiveMutex);
    switch (n->mDefaults.mTableMode) {
    case 0:
        n->mReceiveCallbacks[socket] = 0;
        n->mReceiveContexts[socket] = 0;
        break;
    case 1: {
        s16* sockets = n->mSockets;
        u16 i;
        for (i = 0; i < n->mSocketCount; i++) {
            if (socket == sockets[i]) {
                break;
            }
        }
        if (i == n->mSocketCount) {
            OSUnlockMutex(&n->mReceiveMutex);
            return 0;
        }
        n->mReceiveCallbacks[i] = 0;
        n->mReceiveContexts[i] = 0;
        if (!n->mSendCallbacks[i] && !n->mSendContexts[i]) {
            sockets[i] = -1;
        }
        break;
    }
    }
    OSUnlockMutex(&n->mReceiveMutex);
    return 1;
}

#if defined(MODULE_SERVER)
u8 mpsSetListenCallback(s16 socket, void* cb, void* ctx) {
    mpsNetState* n = &sNet;
    OSLockMutex(&n->mTable2Mutex);
    u16 i;
    for (i = 0; i < n->mTable2Count; i++) {
        if (socket == n->mTable2[i]) {
            break;
        }
    }
    if (i == n->mTable2Count) {
        for (i = 0; i < n->mTable2Count; i++) {
            if (n->mTable2[i] == -1) {
                break;
            }
        }
        if (i != n->mTable2Count) {
            n->mTable2[i] = socket;
        } else {
            OSUnlockMutex(&n->mTable2Mutex);
            return 0;
        }
    }
    n->mTable2Callbacks[i] = cb;
    n->mTable2Contexts[i] = ctx;
    OSUnlockMutex(&n->mTable2Mutex);
    return 1;
}
#endif

#if defined(MODULE_SERVER)
// The listening sockets' callbacks (the third table).
u8 mpsRemoveListenCallback(s16 socket) {
    mpsNetState* n = &sNet;
    OSLockMutex(&n->mTable2Mutex);
    u16 i;
    for (i = 0; i < n->mTable2Count; i++) {
        if (socket == n->mTable2[i]) {
            break;
        }
    }
    if (i == n->mTable2Count) {
        OSUnlockMutex(&n->mTable2Mutex);
        return 0;
    }
    n->mTable2Callbacks[i] = 0;
    n->mTable2Contexts[i] = 0;
    n->mTable2[i] = -1;
    OSUnlockMutex(&n->mTable2Mutex);
    return 1;
}
#endif

// Starts bringing the link up with the settings.
int mpsNetStart(const mpsNetSettings* settings) {
    mpsNetState* n = &sNet;
    if (!n->mInitialized) {
        return 1;
    }
    if (sIfHandle != -1) {
        return 2;
    }
    mpsNetSettings* s = &n->mSettings;
    *s = *settings;
    int error;
    if (n->mDevice == 0x02020000) {
        if (settings->mMode != 0) {
            return 3;
        }
        error = StartPpp();
        if (error != 0) {
            return error;
        }
        sIfHandle = sPppHandle;
        return 0;
    }
    if (n->mDevice != 0x04020200) {
        return 0x14;
    }
    switch (settings->mMode) {
    case 1:
        error = StartPpp();
        if (error != 0) {
            return error;
        }
        sIfHandle = sPppHandle;
        return 0;
    case 2:
        error = StartEther();
        if (error != 0) {
            return error;
        }
        WaitMs(10);
        error = StartDhcp(n, s);
        if (error != 0) {
            return error;
        }
        sIfHandle = sEtherHandle;
        return 0;
    case 3:
        error = StartEther();
        if (error != 0) {
            return error;
        }
        WaitMs(10);
        n->mAddress = settings->mAddress;
        n->mNetmask = settings->mNetmask;
        n->mBroadcast = settings->mBroadcast;
        n->mGateway = settings->mGateway;
        n->mDns1 = settings->mDns1;
        n->mDns2 = settings->mDns2;
        sIfHandle = sEtherHandle;
        n->mDeadline = (OSGetTime() / OS_TICKS_PER_MS + 5000) * OS_TICKS_PER_MS;
        return 0;
    }
    return 3;
}

// Polls the link coming up (0 fine so far, else the error).
int mpsNetPoll() {
    mpsNetState* n = &sNet;
    int error = 0;
    switch (n->mSettings.mMode) {
    case 0:
        error = PollPpp();
        break;
    case 1:
        error = PollPpp();
        break;
    case 2:
        error = WaitDhcp();
        break;
    case 3:
        error = PollStatic(n);
        break;
    }
    if (n->mStatus == 6) {
        mpsNetSettings* s = &n->mSettings;
        if (s->mC && some_if_init(sIfHandle, 1, s->mC)) {
            return 5;
        }
        error = ConfigureInterface(n);
        if (error != 0) {
            return error;
        }
        error = ConfigureDns(n);
    }
    return error;
}

static int StartPpp() {
    return StartPppWith(&sNet.mSettings);
}

// Waits on PPP.
static int PollPpp() {
    mpsNetState* n = &sNet;
    OSYieldThread();
    mpsPppState p;
    fn_80075C40(&p);
    switch (p.mState) {
    case 1:
        n->mStatus = 1;
        break;
    case 2:
        n->mStatus = 2;
        break;
    case 3:
        n->mStatus = 3;
        break;
    case 4:
        n->mStatus = 6;
        if (p.mResult != 1) {
            return 0x14;
        }
        TakePppAddress(&p);
        break;
    case 5:
        n->mStatus = 0;
        return 0x14;
    case 8:
        n->mStatus = 0;
        switch (p.mError) {
        case 0:
        case 1:
            return 0x14;
        case 2:
            return 0xB;
        case 3:
            return 0x9;
        case 4:
            return 0x14;
        case 5:
            return 0xD;
        case 6:
            return 0xF;
        case 7:
            return 0xE;
        case 8:
            return 0x8;
        case 9:
            return 0x14;
        case 10:
            return 0xA;
        case 11:
            return 0x14;
        case 12:
            return 0x10;
        case 13:
            return 0x14;
        case 14:
            return 0x11;
        case 15:
            return 0x12;
        default:
            return 0x14;
        }
    }
    mpsNetSettings* s = &n->mSettings;
    if (s->mCallback && !s->mCallback(n->mStatus, s->mContext)) {
        StopPpp();
        return 4;
    }
    if (n->mStatus == 6) {
        TakePppAddress(&p);
    }
    return 0;
}

// (Kept out of line, unused.)
static int PollDhcp() {
    return WaitDhcp();
}

