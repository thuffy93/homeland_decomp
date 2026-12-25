// The session API over the session table: each handle is an index + 1, and a
// session may have a cipher manager that takes the calls. Also the library's
// setup and the network link. Placeholder names.
// NONMATCHING: MpsOpenSession (the compare of the two send sizes has its registers
// swapped; own first in the compare gives the original's loads but not its cmplw;
// so does buf's size read through an inline; compare helpers and other locals are worse.
// 2026-12-24, no better: const or non-const parameters, int, long and u32 sizes, the
// session read again for each size, own filled or compared through pointers, inlines or
// references, nested tests and other loop shapes; 2026-12-25: own filled in any order
// with each compare written !=, !(==), either way round or through a bool), .data.
// 2026-12-25: exact only if the send size is read as volatile when own is filled (as in
// mvit/homeland at 7f53389), so that the load isn't moved into the compare; not kept, the
// size isn't hardware or shared. Also no better: typed getters for the size, signed or
// unsigned int fields, a constructor, a setter, an initializer list, an operator!=.
// 2026-12-25: one instruction off with opt_propagation off (own's size gets li r31,0 in the original,
// a shift here), whatever the loop, constructors or an inline destructor on the config; not kept.
// The link and library settings are not const in the original: with a const pointer
// GC/1.3.2 moves all of the copy's loads above its stores.
#define MPSCOMM_STOP_DECL_ONLY
#include "game/mpsClientCipherManager.h"

extern "C" {
void* memset(void* dst, int c, u32 n);
}

// The library's configuration (CNetStartupTask.cpp's MpsConfig).
struct MpsSessionConfig {
    /* 0x0 */ u32 mBuffer;
    /* 0x4 */ u32 mCipher;
    /* 0x8 */ u16 mPort;
};
struct MpsConfig {
    /* 0x00 */ u32 mMode;
    /* 0x04 */ u32 mHeapSize;
    /* 0x08 */ u16 m8;
    /* 0x0C */ MpsSessionConfig* mConfigs;
    /* 0x10 */ MpsCipherConfig* mCipherConfigs;
    /* 0x14 */ u8 mConfigCount;
};

// The session table (separate statics, as in the original).
static MpsConfig sMgr; // the configuration
static u8 sConfigSet;
static u8 sInitialized;
static void* sHeapMemory;
static u8 sStarted;
static u16 sCount;
static MpsSession** sSessions;
static MpsCipherSession** sCiphers; // (null: no ciphers)
static u8* sUsed;
// (Each call checks the handle the same way.)
#define BAD(i) ((i) < 0 || sCount <= (i) || !sUsed[i])

struct MpsBufferConfig {
    u32 mBuffer;
    u32 mCipher;
    u16 mPort;
};

// ---- the library -----------------------------------------------------------

// The caller's network settings (CNetStartupTask.cpp's NetConfig).
struct NetConfig {
    /* 0x00 */ u32 m0;
    /* 0x04 */ u32 m4;
    /* 0x08 */ u16 m8;
    /* 0x0C */ u32 mC;
    /* 0x10 */ u8 m10;
    /* 0x11 */ u8 m11;
    /* 0x14 */ u32 m14;
    /* 0x18 */ u32 m18;
    /* 0x1C */ u32 m1C;
    /* 0x20 */ u8 m20;
    /* 0x21 */ u8 m21;
    /* 0x22 */ u8 m22;
    /* 0x24 */ u16 m24;
    /* 0x28 */ u32 m28[7];
};

// The same, as the network library wants it.
struct MpsNetSettings {
    /* 0x00 */ u32 mMode;
    /* 0x04 */ u32 m4;
    /* 0x08 */ u32 m8;
    /* 0x0C */ u16 mC;
    /* 0x10 */ u32 m10;
    /* 0x14 */ u8 m14;
    /* 0x15 */ u8 m15;
    /* 0x18 */ u32 m18;
    /* 0x1C */ u16 m1C;
    /* 0x20 */ u32 m20;
    /* 0x24 */ u32 m24;
    /* 0x28 */ u8 m28;
    /* 0x29 */ u8 m29;
    /* 0x2A */ u8 m2A;
    /* 0x2C */ u32 m2C[7];
};

#define CONVERT(dst, src) \
    do { \
    memset(dst, 0, sizeof(*dst)); \
    dst->mMode = sMgr.mMode; \
    dst->m4 = src->m0; \
    dst->m8 = src->m4; \
    dst->mC = src->m8; \
    dst->m10 = src->mC; \
    dst->m14 = src->m10; \
    dst->m15 = src->m11; \
    dst->m18 = src->m14; \
    dst->m1C = src->m24; \
    dst->m20 = src->m18; \
    dst->m24 = src->m1C; \
    dst->m28 = src->m20; \
    dst->m29 = src->m21; \
    dst->m2A = src->m22; \
    dst->m2C[0] = src->m28[0]; \
    dst->m2C[1] = src->m28[1]; \
    dst->m2C[2] = src->m28[2]; \
    dst->m2C[3] = src->m28[3]; \
    dst->m2C[4] = src->m28[4]; \
    dst->m2C[5] = src->m28[5]; \
    dst->m2C[6] = src->m28[6]; \
} while (0)

int mpsNetPoll();
u8 mpsNetTerm();
u8 mpsNetInit();
struct mpsNetDefaults;
void mpsNetGetDefaults(mpsNetDefaults* out);
u8 mpsNetConfigure(mpsNetDefaults* d);
u8 mpsNetStop();
int mpsIsLinkUp();
struct mpsNetSettings;
int mpsNetStart(mpsNetSettings* s);
int mpsNetStartBlocking(mpsNetSettings* s);

extern "C" {
void MpsHeapRelease();
u32 MpsHeapInit(void* mem, u32 size);
u32 MpsHeapSize();
}

// The network library's defaults.
struct MpsNetDefaults {
    /* 0x00 */ u8 mOnline;
    /* 0x01 */ u8 mLocal;
    /* 0x02 */ u16 m2;
    /* 0x04 */ u16 mSessions;
    /* 0x08 */ u32 mHeapSize;
    /* 0x0C */ u8 unkC[8];
    /* 0x14 */ u16 m14;
    /* 0x18 */ int m18;
    /* 0x1C */ u8 unk1C[4];
};

// The sessions' empty state.
void mpsCommunicationModule::Idle() {}

// The configuration (the network library's defaults until one is set).
extern "C" void MpsGetConfig(MpsConfig* out) {
    if (!out) {
        return;
    }
    if (!sConfigSet) {
        memset(&sMgr, 0, sizeof(sMgr));
        MpsNetDefaults d;
        mpsNetGetDefaults((mpsNetDefaults*)&d);
        if (d.mOnline) {
            if (d.mLocal) {
                sMgr.mMode = 1;
            } else {
                sMgr.mMode = 3;
            }
        } else {
            sMgr.mMode = 0;
        }
        sMgr.mHeapSize = d.mHeapSize;
        sMgr.m8 = d.m14;
        sMgr.mConfigs = 0;
        sMgr.mCipherConfigs = 0;
        sMgr.mConfigCount = 0;
        sConfigSet = 1;
    }
    out->mMode = sMgr.mMode;
    out->mHeapSize = sMgr.mHeapSize;
    out->m8 = sMgr.m8;
    out->mConfigs = sMgr.mConfigs;
    out->mCipherConfigs = sMgr.mCipherConfigs;
    out->mConfigCount = sMgr.mConfigCount;
}

// Sets the library up with the configuration (counting the heap it needs).
extern "C" u8 MpsSetupLibrary(MpsConfig* config) {
    if (!config) {
        return 0;
    }
    if (sInitialized) {
        return 0;
    }
    if (!config->mConfigs || !config->mConfigCount) {
        return 0;
    }
    MpsConfig* c = &sMgr;
    *c = *config;
    sCount = c->mConfigCount;
    for (int i = 0; i < c->mConfigCount; i++) {
        MpsSessionConfig* sc = &c->mConfigs[i];
        if (sc->mPort == 0) {
            return 0;
        }
        if (sc->mBuffer < sc->mPort || sc->mCipher < sc->mPort) {
            return 0;
        }
        mpsCommunicationModule::Reserve(sc->mBuffer, sc->mCipher, sc->mPort);
        if (c->mCipherConfigs && c->mCipherConfigs[i].mOn) {
            mpsClientCipherManager::CountHeap(&c->mCipherConfigs[i]);
        }
    }
    MpsNetDefaults d;
    mpsNetGetDefaults((mpsNetDefaults*)&d);
    d.mOnline = sMgr.mMode != 0;
    d.mLocal = sMgr.mMode == 0 || sMgr.mMode == 1;
    d.m2 = 1;
    d.mSessions = sCount >= 2 ? sCount : 2;
    d.mHeapSize = c->mHeapSize;
    d.m14 = c->m8;
    d.m18 = 1;
    if (!mpsNetConfigure((mpsNetDefaults*)&d)) {
        return 0;
    }
    MpsHeapReserve(sCount * 4);
    MpsHeapReserve(sCount);
    for (int i = 0; i < sCount; i++) {
        MpsHeapReserve(sizeof(MpsSession));
    }
    if (c->mCipherConfigs) {
        MpsHeapReserve(sCount * sizeof(mpsClientCipherManager));
        for (int i = 0; i < sCount; i++) {
            MpsHeapReserve(sizeof(mpsClientCipherManager));
        }
    }
    sInitialized = 1;
    sConfigSet = 1;
    return 1;
}

extern "C" u32 MpsLibraryHeapSize() {
    return MpsHeapSize();
}

// Gives the library its heap.
extern "C" u8 MpsSetLibraryHeap(void* mem, u32 size) {
    if (!mem || !size) {
        return 0;
    }
    if (sHeapMemory) {
        return 0;
    }
    if (size < MpsHeapSize()) {
        return 0;
    }
    sHeapMemory = mem;
    return MpsHeapInit(mem, size) != 0;
}

// Makes the sessions (and their cipher wrappers).
extern "C" u8 MpsCreateSessions() {
    int i;
    if (!mpsNetInit()) {
        return 0;
    }
    MpsSession** sessions = (MpsSession**)MpsHeapAlloc(sCount * 4);
    sSessions = sessions;
    if (!sessions) {
        return 0;
    }
    for (i = 0; i < sCount; i++) {
        sSessions[i] = 0;
    }
    u8* used = (u8*)MpsHeapAlloc(sCount);
    sUsed = used;
    if (!used) {
        return 0;
    }
    for (i = 0; i < sCount; i++) {
        sUsed[i] = 0;
    }
    if (sMgr.mCipherConfigs) {
        MpsCipherSession** ciphers = (MpsCipherSession**)MpsHeapAlloc(sCount * 4);
        sCiphers = ciphers;
        if (!ciphers) {
            return 0;
        }
        for (i = 0; i < sCount; i++) {
            sCiphers[i] = 0;
        }
    }
    for (i = 0; i < sCount; i++) {
        sSessions[i] = new MpsSession;
        if (!sSessions[i]) {
            return 0;
        }
    }
    for (i = 0; i < sMgr.mConfigCount; i++) {
        MpsSessionConfig* c = &sMgr.mConfigs[i];
        if (!sSessions[i]->Create(c->mBuffer, c->mCipher, c->mPort)) {
            return 0;
        }
    }
    if (sMgr.mCipherConfigs) {
        for (i = 0; i < sCount; i++) {
            if (sMgr.mCipherConfigs[i].mOn) {
                sCiphers[i] = new MpsCipherSession;
                if (!sCiphers[i]) {
                    return 0;
                }
                if (!sCiphers[i]->Init(&sMgr.mCipherConfigs[i])) {
                    return 0;
                }
                sCiphers[i]->mSession = sSessions[i];
            }
        }
    }
    return 1;
}

// Tears the library down.
extern "C" void MpsTerminateLibrary() {
    if (sCount != 0) {
        int i;
        if (sCiphers) {
            for (i = 0; i < sCount; i++) {
                if (sCiphers[i]) {
                    delete sCiphers[i];
                    sCiphers[i] = 0;
                }
            }
        }
        if (sSessions) {
            for (i = 0; i < sCount; i++) {
                if (sSessions[i]) {
                    delete sSessions[i];
                    sSessions[i] = 0;
                }
            }
        }
        sCount = 0;
        if (sCiphers) {
            MpsHeapFree(sCiphers);
            sCiphers = 0;
        }
        if (sSessions) {
            MpsHeapFree(sSessions);
            sSessions = 0;
        }
        if (sUsed) {
            MpsHeapFree(sUsed);
            sUsed = 0;
        }
    }
    mpsNetTerm();
    if (sHeapMemory) {
        MpsHeapRelease();
        sHeapMemory = 0;
    }
    sConfigSet = 0;
    sInitialized = 0;
}

// Brings the link up with the settings at once.
extern "C" int MpsStartLinkBlocking(NetConfig* config) {
    if (!sInitialized) {
        return 1;
    }
    if (sStarted) {
        return 2;
    }
    if (!config) {
        return 0x14;
    }
    MpsNetSettings s;
    CONVERT((&s), config);
    int error = mpsNetStartBlocking((mpsNetSettings*)&s);
    if (error != 0) {
        return error;
    }
    sStarted = 1;
    return 0;
}

extern "C" void MpsAbortLink() {
    mpsNetStop();
    sStarted = 0;
}

extern "C" int MpsIsLinkUp() {
    return mpsIsLinkUp();
}

// Starts bringing the link up with the settings.
extern "C" int MpsStartLink(NetConfig* config) {
    if (!sInitialized) {
        return 1;
    }
    if (sStarted) {
        return 2;
    }
    if (!config) {
        return 0x14;
    }
    MpsNetSettings s;
    CONVERT((&s), config);
    return mpsNetStart((mpsNetSettings*)&s);
}

// Polls the link starting (0 fine, 1 no library, 2 already up, else its error).
extern "C" int MpsPollLinkStart() {
    if (!sInitialized) {
        return 1;
    }
    if (sStarted) {
        return 2;
    }
    int error = mpsNetPoll();
    if (error != 0) {
        return error;
    }
    if (mpsIsLinkUp() == 1) {
        sStarted = 1;
    }
    return 0;
}

// Stops the network link.
extern "C" void MpsStopLink() {
    mpsNetStop();
    sStarted = 0;
}

// Runs the session's state.
extern "C" void MpsUpdateSession(u32 session) {
    int i = session - 1;
    if (i >= 0 && i < sCount && sUsed[i]) {
        MpsSession* s = sSessions[i];
        (s->*s->mState)();
    }
}

// Opens a free session made for the buffer (and cipher) configuration.
extern "C" u32 MpsOpenSession(const MpsBufferConfig* buf, const MpsCipherConfig* cipher) {
    if (!buf) {
        return 0;
    }
    int i;
    for (i = 0; i < sCount; i++) {
        if (sUsed[i]) {
            continue;
        }
        MpsSession* s = sSessions[i];
        MpsBufferConfig own; // the session's own configuration
        own.mBuffer = s->mOut.mSize;
        own.mCipher = s->mIn.mSize;
        own.mPort = s->mPort;
        if (buf->mBuffer != own.mBuffer || buf->mCipher != own.mCipher || buf->mPort != own.mPort) {
            continue;
        }
        if (cipher && cipher->mOn) {
            if (!(sCiphers && sCiphers[i]) || !sCiphers[i]->Matches(cipher)) {
                continue;
            }
        } else if (sCiphers && sCiphers[i]) {
            continue;
        }
        break;
    }
    if (i == sCount) {
        return 0;
    }
    sUsed[i] = 1;
    return i + 1;
}

// Closes the session (its slot is free again).
extern "C" void MpsCloseSession(u32 session) {
    int i = session - 1;
    if (BAD(i)) {
        return;
    }
    sSessions[i]->Close();
    sUsed[i] = 0;
}

// Connects.
extern "C" u8 MpsConnectSession(u32 session, const char* host, u16 port, u8 a, u8 b) {
    int i = session - 1;
    if (BAD(i)) {
        return 0;
    }
    return sSessions[i]->Connect(host, port, a, b);
}

// Disconnects.
extern "C" void MpsDisconnectSession(u32 session) {
    int i = session - 1;
    if (BAD(i)) {
        return;
    }
    sSessions[i]->Close();
}

// The session's status.
extern "C" int MpsSessionStatus(u32 session) {
    int i = session - 1;
    if (BAD(i)) {
        return 0;
    }
    return sSessions[i]->mStatus;
}

// The session's error.
extern "C" int MpsSessionError(u32 session) {
    int i = session - 1;
    if (BAD(i)) {
        return 0;
    }
    return sSessions[i]->mError;
}

extern "C" u8 MpsStartKeyExchange(u32 session) {
    int i = session - 1;
    if (BAD(i)) {
        return 0;
    }
    if (sCiphers && sCiphers[i]) {
        return sCiphers[i]->Hello();
    }
    return 0;
}

// Authenticates (cipher sessions only).
extern "C" u8 MpsAuthenticateSession(u32 session) {
    int i = session - 1;
    if (BAD(i)) {
        return 0;
    }
    if (sCiphers && sCiphers[i]) {
        return sCiphers[i]->Answer();
    }
    return 0;
}

NetMessage* mpsBeginSend(u32 session) {
    int i = session - 1;
    if (BAD(i)) {
        return 0;
    }
    if (sCiphers && sCiphers[i]) {
        return sCiphers[i]->BeginSend();
    }
    MpsSession* s = sSessions[i];
    return s->mOut.Begin(s->mPort);
}

u8 mpsEndSend(u32 session) {
    int i = session - 1;
    if (BAD(i)) {
        return 0;
    }
    if (sCiphers && sCiphers[i]) {
        return sCiphers[i]->EndSend();
    }
    MpsSession* s = sSessions[i];
    if (s->mOut.Send()) {
        if (s->mState == &mpsCommunicationModule::Run) {
            if (!s->mSendIdle || !s->mB4) {
                return 1;
            }
            s->PollSend();
        }
        return 1;
    }
    return 0;
}

// The next received message, or null.
extern "C" NetMessage* MpsReceiveSessionMessage(u32 session) {
    int i = session - 1;
    if (BAD(i)) {
        return 0;
    }
    if (sCiphers && sCiphers[i]) {
        return sCiphers[i]->Receive();
    }
    return sSessions[i]->Receive();
}

// Releases the received message.
extern "C" void MpsReleaseSessionMessage(u32 session) {
    int i = session - 1;
    if (BAD(i)) {
        return;
    }
    if (sCiphers && sCiphers[i]) {
        sCiphers[i]->ReleaseMessage();
    } else {
        sSessions[i]->mIn.Release();
    }
}

// Sets one of its callbacks.
extern "C" void MpsSetSessionCallback(u32 session, void* cb, void* ctx, int kind) {
    int i = session - 1;
    if (BAD(i)) {
        return;
    }
    sSessions[i]->SetCallback(kind, cb, ctx);
}

// Sets the session's keep-alive time in seconds (0: off).
extern "C" void MpsSetSessionKeepAlive(u32 session, int key) {
    int i = session - 1;
    if (BAD(i)) {
        return;
    }
    sSessions[i]->SetKeepAlive(key);
}
