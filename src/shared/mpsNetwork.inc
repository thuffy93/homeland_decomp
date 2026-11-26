// The network bring-up (mtStreamOutputBuffer.cpp): DHCP or PPPoE over the
// main.dol stack, reported through the configuration's callback.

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

struct mpsNetState {
    /* 0x000 */ u8 unk0[0x2C];
    /* 0x02C */ mpsNetSettings mSettings;
    /* 0x074 */ u32 mDevice;
    /* 0x078 */ u32 mAddress;
    /* 0x07C */ u32 mNetmask;
    /* 0x080 */ u32 mBroadcast;
    /* 0x084 */ u32 mGateway;
    /* 0x088 */ u32 mDns1;
    /* 0x08C */ u32 mDns2;
    /* 0x090 */ u8 unk90[0x78];
    /* 0x108 */ int mStatus;
};

static mpsNetState sNet;
static s16 sPppHandle = -1;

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

// Waits on DHCP.
static int PollDhcp() {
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
        if (n->mAddress) {
            if (fn_800A0FD4(0, n->mAddress, 1) != 0) {
                return 4;
            }
            do {
                OSYieldThread();
                state = fn_800A0998();
                switch (state) {
                case -1:
                    printf("DHCP_release_nb timeout\n\n");
                    return 4;
                case -2:
                    printf("DHCP_release_nb failed\n\n");
                    return 4;
                case 1:
                case 2:
                case 4:
                case 5:
                    return 4;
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
        return 4;
    }
    return 0;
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
        return 4;
    }
    if (n->mStatus == 6) {
        TakePppAddress(&p);
    }
    return 0;
}

// Starts PPPoE with the settings.
static int StartPpp() {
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
    mpsNetSettings* s = &n->mSettings;
    config.m2 = 4;
    config.m4 = 0;
    config.m14 = 0;
    config.mUser = s->mUser;
    config.mPassword = s->mPassword;
    if (device - 0x02020000 == 0) {
        config.mServiceName = s->mServiceName;
    }
    s = &n->mSettings;
    config.m34 = 4;
    config.mMtu = s->mMtu;
    config.mNoAuth = s->mUseAuth == 0;
    config.mChap = s->mUseChap != 0;
    if (device - 0x02020000 == 0) {
        config.m36 = 0x5DC;
    }
    s = &n->mSettings;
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
