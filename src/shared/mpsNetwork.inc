// The network bring-up (mtStreamOutputBuffer.cpp): DHCP or PPPoE over the
// main.dol stack, reported through the configuration's callback.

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

struct OSMutex {
    u8 unk0[0x18];
};

struct mpsNetState {
    /* 0x000 */ u8 unk0[0x18];
    /* 0x018 */ int mTableMode; // 0: by socket, 1: through mSockets
    /* 0x01C */ u8 unk1C[6];
    /* 0x022 */ u8 mInitialized;
    /* 0x023 */ u8 unk23[9];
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
    /* 0x0D8 */ u8 unkD8[0x28];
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
            case -1:
                printf("DHCP_release_nb timeout\n\n");
                return 0;
            case -2:
                printf("DHCP_release_nb failed\n\n");
                return 0;
            case 1:
            case 2:
            case 4:
            case 5:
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

// (Kept out of line, unused.)
static int PollDhcp() {
    return WaitDhcp();
}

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

// Starts PPPoE with the settings.
static inline int StartPppWith(mpsNetSettings* settings) {
    mpsNetState* n = &sNet;
    s16 handle = ppp_init();
    if (handle < 0) {
        return 0x14;
    }
    sPppHandle = handle;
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
    memset(&config, 0, 0x6C);
    u32 device = n->mDevice;
    config.mFlags = 1;
    if (device - 0x04020000 == 0x200) {
        config.mFlags = 1 | 4;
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
    config.mNoAuth = s->mUseAuth == 0;
    config.mChap = s->mUseChap != 0;
    if (device - 0x02020000 == 0) {
        config.m36 = 0x5DC;
    }
    s = settings;
    config.mAccomp = s->mNoAccomp == 0;
    config.mPcomp = s->mNoPcomp == 0;
    config.mMagic = s->mNoMagic == 0;
    if (ppp_start(&config) < 0) {
        return 0x14;
    }
    mpsPppState p;
    memset(&p, 0, 0x38);
    n->mStatus = 0;
    return 0;
}

static int StartPpp() {
    return StartPppWith(&sNet.mSettings);
}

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

u8 mpsRemoveReceiveCallback(s16 socket) {
    mpsNetState* n = &sNet;
    OSLockMutex(&n->mReceiveMutex);
    switch (n->mTableMode) {
    case 0:
        n->mReceiveCallbacks[socket] = 0;
        n->mReceiveContexts[socket] = 0;
        break;
    case 1: {
        u16 i;
        for (i = 0; i < n->mSocketCount; i++) {
            if (socket == n->mSockets[i]) {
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
            n->mSockets[i] = -1;
        }
        break;
    }
    }
    OSUnlockMutex(&n->mReceiveMutex);
    return 1;
}

u8 mpsSetReceiveCallback(s16 socket, void* cb, void* ctx) {
    mpsNetState* n = &sNet;
    OSLockMutex(&n->mReceiveMutex);
    switch (n->mTableMode) {
    case 0:
        n->mReceiveCallbacks[socket] = cb;
        n->mReceiveContexts[socket] = ctx;
        break;
    case 1: {
        u16 i;
        for (i = 0; i < n->mSocketCount; i++) {
            if (socket == n->mSockets[i]) {
                break;
            }
        }
        if (i == n->mSocketCount) {
            for (i = 0; i < n->mSocketCount; i++) {
                if (n->mSockets[i] == -1) {
                    break;
                }
            }
            if (i == n->mSocketCount) {
                OSUnlockMutex(&n->mReceiveMutex);
                return 0;
            }
            n->mSockets[i] = socket;
        }
        n->mReceiveCallbacks[i] = cb;
        n->mReceiveContexts[i] = ctx;
        break;
    }
    }
    OSUnlockMutex(&n->mReceiveMutex);
    return 1;
}

u8 mpsRemoveSendCallback(s16 socket) {
    mpsNetState* n = &sNet;
    OSLockMutex(&n->mSendMutex);
    switch (n->mTableMode) {
    case 0:
        n->mSendCallbacks[socket] = 0;
        n->mSendContexts[socket] = 0;
        break;
    case 1: {
        u16 i;
        for (i = 0; i < n->mSocketCount; i++) {
            if (socket == n->mSockets[i]) {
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
            n->mSockets[i] = -1;
        }
        break;
    }
    }
    OSUnlockMutex(&n->mSendMutex);
    return 1;
}

u8 mpsSetSendCallback(s16 socket, void* cb, void* ctx) {
    mpsNetState* n = &sNet;
    OSLockMutex(&n->mSendMutex);
    switch (n->mTableMode) {
    case 0:
        n->mSendCallbacks[socket] = cb;
        n->mSendContexts[socket] = ctx;
        break;
    case 1: {
        u16 i;
        for (i = 0; i < n->mSocketCount; i++) {
            if (socket == n->mSockets[i]) {
                break;
            }
        }
        if (i == n->mSocketCount) {
            for (i = 0; i < n->mSocketCount; i++) {
                if (n->mSockets[i] == -1) {
                    break;
                }
            }
            if (i == n->mSocketCount) {
                OSUnlockMutex(&n->mSendMutex);
                return 0;
            }
            n->mSockets[i] = socket;
        }
        n->mSendCallbacks[i] = cb;
        n->mSendContexts[i] = ctx;
        break;
    }
    }
    OSUnlockMutex(&n->mSendMutex);
    return 1;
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

// (Kept out of line.)
u8 mpsReleaseDhcp() {
    return ReleaseDhcpInline(&sNet);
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

// Whether the link is up.
int mpsIsLinkUp() {
    return LinkUpInline(&sNet);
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
