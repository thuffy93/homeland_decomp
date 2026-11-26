// The client's mps layer (client): the messages' read/write cursor
// (NetMessage), the session API over the session table (each handle is an
// index + 1; a session may have a cipher wrapper that takes the calls), and
// the cipher manager. The sessions themselves are in mtStreamOutputBuffer.cpp.
// Placeholder names.
// NONMATCHING: draft.
#include "types.h"
#include "game/NetMessage.h"

extern "C" {
void* memcpy(void* dst, const void* src, u32 n);
void* memset(void* dst, int c, u32 n);
}

// ---- NetMessage ----------------------------------------------------------

u8 NetMessage::ReadString(char* out) {
    for (int n = mSize - (mCur - mBegin); n > 0; n--) {
        char c = *mCur++;
        *out++ = c;
        if (c == 0) {
            return 1;
        }
    }
    *out = 0;
    return 0;
}

u8 NetMessage::WriteString(const char* str) {
    u32 len = 0;
    u32 room = mSize - (mCur - mBegin);
    const char* p = str;
    for (u32 n = room; n > 0; n--) {
        if (*p == 0) {
            break;
        }
        len++;
        p++;
    }
    if (room < len + 1) {
        return 0;
    }
    memcpy(mCur, str, len + 1);
    mCur += len + 1;
    return 1;
}

u8 NetMessage::ReadData(void* out, u16 size) {
    memcpy(out, mCur, size);
    mCur += size;
    return 1;
}

u8 NetMessage::WriteData(void* data, u16 size) {
    memcpy(mCur, data, size);
    mCur += size;
    return 1;
}

f32* NetMessage::ReadF32(f32* out) {
    *(u32*)out = *(u32*)mCur;
    mCur += 4;
    return out;
}

u32* NetMessage::ReadU32(u32* out) {
    *out = *(u32*)mCur;
    mCur += 4;
    return out;
}

u16* NetMessage::ReadU16(u16* out) {
    *out = *(u16*)mCur;
    mCur += 2;
    return out;
}

u8* NetMessage::ReadU8(u8* out) {
    *out = *mCur;
    mCur += 1;
    return out;
}

s32* NetMessage::ReadS32(s32* out) {
    *out = *(s32*)mCur;
    mCur += 4;
    return out;
}

s16* NetMessage::ReadS16(s16* out) {
    *out = *(s16*)mCur;
    mCur += 2;
    return out;
}

s8* NetMessage::ReadS8(s8* out) {
    *out = *(s8*)mCur;
    mCur += 1;
    return out;
}

u8 NetMessage::WriteFloat(f32 value) {
    *(u32*)mCur = *(u32*)&value;
    mCur += 4;
    return 1;
}

u8 NetMessage::WriteU32(u32 value) {
    *(u32*)mCur = value;
    mCur += 4;
    return 1;
}

u8 NetMessage::WriteU16(u16 value) {
    *(u16*)mCur = value;
    mCur += 2;
    return 1;
}

u8 NetMessage::WriteU8(u8 value) {
    *mCur = value;
    mCur += 1;
    return 1;
}

u8 NetMessage::WriteS32(s32 value) {
    *(s32*)mCur = value;
    mCur += 4;
    return 1;
}

u8 NetMessage::WriteS16(s16 value) {
    *(s16*)mCur = value;
    mCur += 2;
    return 1;
}

u8 NetMessage::WriteS8(s8 value) {
    *(s8*)mCur = value;
    mCur += 1;
    return 1;
}

// ---- the sessions --------------------------------------------------------

extern "C" {
void fn_3_A1BD8(void* p);   // the library heap
void* fn_3_A1C04(u32 size);
void fn_3_A1CE0(u32 size);  // (counts an allocation, for the heap size)
void fn_3_A7D44(void* in);
NetMessage* fn_3_A7DCC(void* in);
u8 fn_3_A81F4(void* out);
NetMessage* fn_3_A83F4(void* out, u16 port);
int __ptmf_cmpr(const void* a, const void* b);
extern u8 lbl_3_data_1F730[]; // the sending state's member pointer
extern u8 lbl_3_data_1F740[];
int rand();
void srand(u32 seed);
s64 OSGetTime();
}

class MpsSession;
extern "C" {
void fn_3_A7724(MpsSession* s);
void fn_3_A7244(MpsSession* s);
}

// The network byte order is the host's.
inline u16 MpsNetToHost(u16 x) {
    return x;
}

// A session (mtStreamOutputBuffer.cpp).
class MpsSession {
public:
    typedef void (MpsSession::*State)();
    MpsSession();

    virtual ~MpsSession();
    /* 0x04 */ State mState;
    /* 0x10 */ u8 unk10[0x10];
    /* 0x20 */ u8 mOut[4];    // the output stream (fn_3_A81F4, fn_3_A83F4)
    /* 0x24 */ u32 mBuffer;
    /* 0x28 */ u8 unk28[0x30];
    /* 0x58 */ u8 mIn[4];     // the input queue (fn_3_A7DCC, fn_3_A7D44)
    /* 0x5C */ u32 mCipher;
    /* 0x60 */ u8 unk60[0x10];
    /* 0x70 */ u8* mInHead;
    /* 0x74 */ u8* mInTail;
    /* 0x78 */ u8 unk78[8];
    /* 0x80 */ u8 mClosed;
    /* 0x81 */ u8 unk81[0xF];
    /* 0x90 */ u16 mPort;
    /* 0x92 */ u8 unk92[2];
    /* 0x94 */ int mStatus; // 0 none, 1 connecting, 2 connected
    /* 0x98 */ s16 mError;
    /* 0x9A */ u8 unk9A[0x10];
    /* 0xAA */ u8 mAA;
    /* 0xAB */ u8 unkAB[9];
    /* 0xB4 */ u8 mB4;
    /* 0xB5 */ u8 unkB5[0x33];

    NetMessage* Receive() {
        mClosed = 0;
        NetMessage* msg = mInHead == mInTail ? 0 : fn_3_A7DCC(mIn);
        if (mClosed) {
            fn_3_A7724(this);
        }
        return msg;
    }
    void Release() { fn_3_A7D44(mIn); }
    NetMessage* BeginSend() { return fn_3_A83F4(mOut, mPort); }
    u8 Send() {
        if (fn_3_A81F4(mOut)) {
            if (__ptmf_cmpr(&mState, lbl_3_data_1F740) == 0) {
                if (!mAA || !mB4) {
                    return 1;
                }
                fn_3_A7244(this);
            }
            return 1;
        }
        return 0;
    }
};

// The cipher configuration (CNetStartupTask.cpp's MpsCipherConfig).
struct MpsCipherConfig {
    /* 0x00 */ u8 mOn;
    /* 0x04 */ const u8* mKey;
    /* 0x08 */ u16 mKeyLength;
    /* 0x0A */ u16 mClientKeyLength;
    /* 0x0C */ u16 mSessionKeyLength;
    /* 0x0E */ u16 mBlockLength;
    /* 0x10 */ u16 mHeaderLength;
    /* 0x14 */ const u16* mPlainIds; // the message IDs sent unencrypted
    /* 0x18 */ u16 mPlainIdCount;
};

// A key (mtStreamOutputBuffer.cpp).
class MpsKey {
public:
    MpsKey();
    virtual ~MpsKey();
    virtual u8 Init(u16 size);
    virtual void Set(const u8* data, u16 size);
    /* 0x04 */ u8 unk4[0x10];
};

// A key stream (mtStreamOutputBuffer.cpp).
class MpsKeyStream {
public:
    virtual ~MpsKeyStream();
    virtual void unkC();
    virtual u8 Reset(const u8* data, u16 size);
};

// The cipher (mtStreamOutputBuffer.cpp).
class MpsCipher {
public:
    MpsCipher();
    virtual ~MpsCipher();
    virtual u8 MakeHello(u8* out, int* outSize);
    virtual void vf10();
    virtual u8 Respond(const u8* in, u32 size, u8* out, int* outSize);
    virtual void vf18();
    virtual u8 Encrypt(const u8* in, u32 size, u8* out, int* outSize);
    virtual u8 Decrypt(const u8* in, u32 size, u8* out, int* outSize);

    u8 SetRecvKey(const u8* data, u16 size) {
        if (mRecvKey->Reset(data, size)) {
            mRecvKeyed = 0;
            return 1;
        }
        return 0;
    }

    /* 0x04 */ u8 unk4[4];
    /* 0x08 */ MpsKeyStream* mSendKey;
    /* 0x0C */ MpsKeyStream* mRecvKey;
    /* 0x10 */ u8 unk10[0x14];
    /* 0x24 */ int mSendKeyed;
    /* 0x28 */ u8 mRekeyPending;
    /* 0x2C */ int mRecvKeyed;
};

extern "C" {
u8 fn_3_A6B14(MpsCipher* c, MpsKey* a, MpsKey* c2, MpsKey* b, u16 sessionKey, u16 clientKey, u16 block);
void fn_3_A4A78(u16 size);
void fn_3_A6C20(u16 sessionKey, u16 clientKey, u16 block);
}

class mtObject_static {
public:
    static void* operator new(u32 size) { return fn_3_A1C04(size); }
    static void operator delete(void* p) { fn_3_A1BD8(p); }
    virtual ~mtObject_static() {}
};

// A cipher session: wraps a session, encrypting what it sends and decrypting
// what it receives (message 0x30), with a key exchange (0x34-0x36) and
// rekeying (0x31). The configuration's plain IDs go unencrypted.
// (Whether the message ID goes unencrypted.)
#define IS_PLAIN(id) (mPlain && (id) >= mMinId && (id) <= mMaxId && mPlain[(id) - mMinId])

class mpsClientCipherManager : public mtObject_static {
public:
    mpsClientCipherManager();
    virtual ~mpsClientCipherManager();

    static void CountHeap(const MpsCipherConfig* config);
    u8 Init(const MpsCipherConfig* config);
    u8 Matches(const MpsCipherConfig* config);
    void ReleaseMessage();
    NetMessage* Receive();
    u8 EndSend();
    NetMessage* BeginSend();
    u8 Answer();
    u8 Hello();

    u8 Flush() {
        NetMessage* msg = mPending;
        u16 id = *(u16*)msg->mBegin;
        if (IS_PLAIN(id)) {
            mPending = 0;
            mSession->Send();
            return 1;
        }
        u8* cur = msg->mCur;
        int size = mBufSize;
        if (!mCipher.Encrypt(mPending->mBegin, mPending->mCur - mPending->mBegin, mBuf, &size)) {
            return 0;
        }
        mPending->mCur = mPending->mBegin;
        if (!mPending->WriteU16(0x30) || !mPending->WriteData(mBuf, size)) {
            mPending->mCur = cur;
            return 0;
        }
        u8 ok = mSession->Send();
        if (ok) {
            mPending = 0;
        }
        return ok;
    }

    /* 0x04 */ MpsCipher mCipher;
    /* 0x34 */ MpsKey mKey;
    /* 0x48 */ MpsKey mClientKey;
    /* 0x5C */ MpsKey mSessionKey;
    /* 0x70 */ u8* mKeyData;
    /* 0x74 */ u16 mKeyLength;
    /* 0x76 */ u16 mClientKeyLength;
    /* 0x78 */ u8* mRandom;
    /* 0x7C */ u16 mRandomLength;
    /* 0x7E */ u16 mBlockLength;
    /* 0x80 */ u16 mHeaderLength;
    /* 0x82 */ u16 mMinId;
    /* 0x84 */ u16 mMaxId;
    /* 0x88 */ u8* mPlain;
    /* 0x8C */ u8* mBuf;
    /* 0x90 */ u16 mBufSize;
    /* 0x94 */ NetMessage* mPending;
    /* 0x98 */ NetMessage mHeld;
    /* 0xA4 */ u8 mHolding;
    /* 0xA8 */ MpsSession* mSession;
};
typedef mpsClientCipherManager MpsCipherSession;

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

// The port listener (mtStreamOutputBuffer.cpp).
class MpsListener : public mtObject_static {
public:
    virtual ~MpsListener();
};

// The session table.
struct MpsManager {
    /* 0x00 */ MpsConfig mConfig;
    /* 0x18 */ u8 m18;
    /* 0x19 */ u8 mInitialized;
    /* 0x1A */ u8 unk1A[2];
    /* 0x1C */ void* mHeapMemory;
    /* 0x20 */ u8 mStarted;
    /* 0x21 */ u8 unk21;
    /* 0x22 */ u16 mCount;
    /* 0x24 */ MpsSession** mSessions;
    /* 0x28 */ MpsCipherSession** mCiphers; // (null: no ciphers)
    /* 0x2C */ u8* mUsed;
    /* 0x30 */ u8 mPortSet;
    /* 0x32 */ s16 mPortValue;
    /* 0x34 */ MpsListener* mListener;
};

extern "C" {
}
static MpsManager sMgr;
extern "C" {
void fn_3_A6EA8(MpsSession* s, int key);
void fn_3_A7578(MpsSession* s, int kind, void* cb, void* ctx);
u8 fn_3_A78B0(MpsSession* s, const char* host, u16 port, u8 a, u8 b);
}




// (Each call checks the handle the same way.)
#define BAD(m, i) ((i) < 0 || (m)->mCount <= (i) || !(m)->mUsed[i])

// Sets the session's key.
extern "C" void fn_3_9F378(u32 session, int key) {
    int i = session - 1;
    MpsManager* m = &sMgr;
    if (BAD(m, i)) {
        return;
    }
    fn_3_A6EA8(m->mSessions[i], key);
}

// Sets one of its callbacks.
extern "C" void fn_3_9F3D4(u32 session, void* cb, void* ctx, int kind) {
    int i = session - 1;
    MpsManager* m = &sMgr;
    if (BAD(m, i)) {
        return;
    }
    fn_3_A7578(m->mSessions[i], kind, cb, ctx);
}

// Releases the received message.
extern "C" void fn_3_9F444(u32 session) {
    int i = session - 1;
    MpsManager* m = &sMgr;
    if (BAD(m, i)) {
        return;
    }
    if (m->mCiphers && m->mCiphers[i]) {
        m->mCiphers[i]->ReleaseMessage();
    } else {
        fn_3_A7D44(m->mSessions[i]->mIn);
    }
}

// The next received message, or null.
extern "C" NetMessage* fn_3_9F4C8(u32 session) {
    int i = session - 1;
    MpsManager* m = &sMgr;
    if (BAD(m, i)) {
        return 0;
    }
    if (m->mCiphers && m->mCiphers[i]) {
        return m->mCiphers[i]->Receive();
    }
    return m->mSessions[i]->Receive();
}

u8 mpsEndSend(u32 session) {
    int i = session - 1;
    MpsManager* m = &sMgr;
    if (BAD(m, i)) {
        return 0;
    }
    if (m->mCiphers && m->mCiphers[i]) {
        return m->mCiphers[i]->EndSend();
    }
    MpsSession* s = m->mSessions[i];
    if (fn_3_A81F4(s->mOut)) {
        if (__ptmf_cmpr(&s->mState, lbl_3_data_1F730) == 0) {
            if (!s->mAA || !s->mB4) {
                return 1;
            }
            fn_3_A7244(s);
        }
        return 1;
    }
    return 0;
}

NetMessage* mpsBeginSend(u32 session) {
    int i = session - 1;
    MpsManager* m = &sMgr;
    if (BAD(m, i)) {
        return 0;
    }
    if (m->mCiphers && m->mCiphers[i]) {
        return m->mCiphers[i]->BeginSend();
    }
    MpsSession* s = m->mSessions[i];
    return fn_3_A83F4(s->mOut, s->mPort);
}

// Authenticates (cipher sessions only).
extern "C" u8 fn_3_9F708(u32 session) {
    int i = session - 1;
    MpsManager* m = &sMgr;
    if (BAD(m, i)) {
        return 0;
    }
    if (m->mCiphers && m->mCiphers[i]) {
        return m->mCiphers[i]->Answer();
    }
    return 0;
}

extern "C" u8 fn_3_9F780(u32 session) {
    int i = session - 1;
    MpsManager* m = &sMgr;
    if (BAD(m, i)) {
        return 0;
    }
    if (m->mCiphers && m->mCiphers[i]) {
        return m->mCiphers[i]->Hello();
    }
    return 0;
}

// The session's error.
extern "C" int fn_3_9F7F8(u32 session) {
    int i = session - 1;
    MpsManager* m = &sMgr;
    if (BAD(m, i)) {
        return 0;
    }
    return m->mSessions[i]->mError;
}

// The session's status.
extern "C" int fn_3_9F840(u32 session) {
    int i = session - 1;
    MpsManager* m = &sMgr;
    if (BAD(m, i)) {
        return 0;
    }
    return m->mSessions[i]->mStatus;
}

// Disconnects.
extern "C" void fn_3_9F888(u32 session) {
    int i = session - 1;
    MpsManager* m = &sMgr;
    if (BAD(m, i)) {
        return;
    }
    fn_3_A7724(m->mSessions[i]);
}

// Connects.
extern "C" u8 fn_3_9F8E4(u32 session, const char* host, u16 port, u8 a, u8 b) {
    int i = session - 1;
    MpsManager* m = &sMgr;
    if (BAD(m, i)) {
        return 0;
    }
    return fn_3_A78B0(m->mSessions[i], host, port, a, b);
}

// Closes the session (its slot is free again).
extern "C" void fn_3_9F944(u32 session) {
    int i = session - 1;
    MpsManager* m = &sMgr;
    if (BAD(m, i)) {
        return;
    }
    fn_3_A7724(m->mSessions[i]);
    m->mUsed[i] = 0;
}

struct MpsBufferConfig {
    u32 mBuffer;
    u32 mCipher;
    u16 mPort;
};

// Opens a free session made for the buffer (and cipher) configuration.
extern "C" u32 fn_3_9F9BC(const MpsBufferConfig* buf, const MpsCipherConfig* cipher) {
    if (!buf) {
        return 0;
    }
    MpsManager* m = &sMgr;
    int i;
    for (i = 0; i < m->mCount; i++) {
        if (m->mUsed[i]) {
            continue;
        }
        MpsSession* s = m->mSessions[i];
        if (buf->mBuffer != s->mBuffer || buf->mCipher != s->mCipher || buf->mPort != s->mPort) {
            continue;
        }
        if (cipher && cipher->mOn) {
            if (!(m->mCiphers && m->mCiphers[i]) || !m->mCiphers[i]->Matches(cipher)) {
                continue;
            }
        } else if (m->mCiphers && m->mCiphers[i]) {
            continue;
        }
        break;
    }
    if (i == m->mCount) {
        return 0;
    }
    m->mUsed[i] = 1;
    return i + 1;
}

// Runs the session's state.
extern "C" void fn_3_9FAE0(u32 session) {
    int i = session - 1;
    MpsManager* m = &sMgr;
    if (i >= 0 && i < m->mCount && m->mUsed[i]) {
        MpsSession* s = m->mSessions[i];
        (s->*s->mState)();
    }
}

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
    dst->mMode = sMgr.mConfig.mMode; \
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

extern "C" {
void fn_3_AA588();
int fn_3_AA4AC();
int fn_3_A8D40();
int fn_3_A931C(MpsNetSettings* s);
int fn_3_AA7F0(MpsNetSettings* s);
void fn_3_AB1D0();
u8 fn_3_AB304(MpsManager* m);
u8 fn_3_A7A2C(MpsSession* s, u32 buffer, u32 cipher, u16 port);
void fn_3_A1C30();
u32 fn_3_A1C58(void* mem, u32 size);
u32 fn_3_A1C8C();
}

// Stops the network link.
extern "C" void fn_3_9FB40() {
    fn_3_AA588();
    sMgr.mStarted = 0;
}

// Polls the link starting (0 fine, 1 no library, 2 already up, else its error).
extern "C" int fn_3_9FB6C() {
    if (!sMgr.mInitialized) {
        return 1;
    }
    if (sMgr.mStarted) {
        return 2;
    }
    int error = fn_3_A8D40();
    if (error != 0) {
        return error;
    }
    if (fn_3_AA4AC() == 1) {
        sMgr.mStarted = 1;
    }
    return 0;
}

// Starts bringing the link up with the settings.
extern "C" int fn_3_9FBE4(const NetConfig* config) {
    if (!sMgr.mInitialized) {
        return 1;
    }
    if (sMgr.mStarted) {
        return 2;
    }
    if (!config) {
        return 0x14;
    }
    MpsNetSettings s;
    CONVERT((&s), config);
    return fn_3_A931C(&s);
}

extern "C" int fn_3_9FD14() {
    return fn_3_AA4AC();
}

extern "C" void fn_3_9FD34() {
    fn_3_AA588();
    sMgr.mStarted = 0;
}

// Brings the link up with the settings at once.
extern "C" int fn_3_9FD60(const NetConfig* config) {
    if (!sMgr.mInitialized) {
        return 1;
    }
    if (sMgr.mStarted) {
        return 2;
    }
    if (!config) {
        return 0x14;
    }
    MpsNetSettings s;
    CONVERT((&s), config);
    int error = fn_3_AA7F0(&s);
    if (error != 0) {
        return error;
    }
    sMgr.mStarted = 1;
    return 0;
}

// Tears the library down.
extern "C" void fn_3_9FEA8() {
    MpsManager* m = &sMgr;
    if (m->mCount != 0) {
        if (m->mCiphers) {
            for (int i = 0; i < m->mCount; i++) {
                if (m->mCiphers[i]) {
                    delete m->mCiphers[i];
                    m->mCiphers[i] = 0;
                }
            }
        }
        if (m->mSessions) {
            for (int i = 0; i < m->mCount; i++) {
                if (m->mSessions[i]) {
                    delete m->mSessions[i];
                    m->mSessions[i] = 0;
                }
            }
        }
        m->mCount = 0;
        if (m->mCiphers) {
            fn_3_A1BD8(m->mCiphers);
            m->mCiphers = 0;
        }
        if (m->mSessions) {
            fn_3_A1BD8(m->mSessions);
            m->mSessions = 0;
        }
        if (m->mUsed) {
            fn_3_A1BD8(m->mUsed);
            m->mUsed = 0;
        }
    }
    fn_3_AB1D0();
    if (m->mHeapMemory) {
        fn_3_A1C30();
        m->mHeapMemory = 0;
    }
    m->m18 = 0;
    m->mInitialized = 0;
}

// Makes the sessions (and their cipher wrappers).
extern "C" u8 fn_3_A0030() {
    MpsManager* m = &sMgr;
    if (!fn_3_AB304(m)) {
        return 0;
    }
    m->mSessions = (MpsSession**)fn_3_A1C04(m->mCount * 4);
    if (!m->mSessions) {
        return 0;
    }
    for (int i = 0; i < m->mCount; i++) {
        m->mSessions[i] = 0;
    }
    m->mUsed = (u8*)fn_3_A1C04(m->mCount);
    if (!m->mUsed) {
        return 0;
    }
    for (int i = 0; i < m->mCount; i++) {
        m->mUsed[i] = 0;
    }
    if (m->mConfig.mCipherConfigs) {
        m->mCiphers = (MpsCipherSession**)fn_3_A1C04(m->mCount * 4);
        if (!m->mCiphers) {
            return 0;
        }
        for (int i = 0; i < m->mCount; i++) {
            m->mCiphers[i] = 0;
        }
    }
    for (int i = 0; i < m->mCount; i++) {
        m->mSessions[i] = new MpsSession;
        if (!m->mSessions[i]) {
            return 0;
        }
    }
    for (int i = 0; i < m->mConfig.mConfigCount; i++) {
        MpsSessionConfig* c = &m->mConfig.mConfigs[i];
        if (!fn_3_A7A2C(m->mSessions[i], c->mBuffer, c->mCipher, c->mPort)) {
            return 0;
        }
    }
    if (m->mConfig.mCipherConfigs) {
        for (int i = 0; i < m->mCount; i++) {
            if (m->mConfig.mCipherConfigs[i].mOn) {
                m->mCiphers[i] = new MpsCipherSession;
                if (!m->mCiphers[i]) {
                    return 0;
                }
                if (!m->mCiphers[i]->Init(&m->mConfig.mCipherConfigs[i])) {
                    return 0;
                }
                m->mCiphers[i]->mSession = m->mSessions[i];
            }
        }
    }
    return 1;
}

// Gives the library its heap.
extern "C" u8 fn_3_A02B4(void* mem, u32 size) {
    if (!mem || !size) {
        return 0;
    }
    if (sMgr.mHeapMemory) {
        return 0;
    }
    if (size < fn_3_A1C8C()) {
        return 0;
    }
    sMgr.mHeapMemory = mem;
    return fn_3_A1C58(mem, size) != 0;
}

extern "C" u32 fn_3_A034C() {
    return fn_3_A1C8C();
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
    /* 0x1C */ u8 unk1C[8];
};

extern "C" {
void fn_3_AB994(MpsNetDefaults* d);
u8 fn_3_AB6C0(MpsNetDefaults* d, u16 a, u32 heapSize);
void fn_3_A7B10(u32 buffer, u32 cipher, u16 port);
}

// Sets the library up with the configuration (counting the heap it needs).
extern "C" u8 fn_3_A036C(const MpsConfig* config) {
    MpsManager* m = &sMgr;
    if (!config) {
        return 0;
    }
    if (m->mInitialized) {
        return 0;
    }
    if (!config->mConfigs || !config->mConfigCount) {
        return 0;
    }
    MpsConfig* c = &m->mConfig;
    c->mMode = config->mMode;
    c->mHeapSize = config->mHeapSize;
    c->m8 = config->m8;
    c->mConfigs = config->mConfigs;
    c->mCipherConfigs = config->mCipherConfigs;
    m->mCount = c->mConfigCount = config->mConfigCount;
    for (int i = 0; i < c->mConfigCount; i++) {
        MpsSessionConfig* sc = &c->mConfigs[i];
        if (sc->mPort == 0) {
            return 0;
        }
        if (sc->mBuffer < sc->mPort || sc->mCipher < sc->mPort) {
            return 0;
        }
        fn_3_A7B10(sc->mBuffer, sc->mCipher, sc->mPort);
        if (c->mCipherConfigs && c->mCipherConfigs[i].mOn) {
            mpsClientCipherManager::CountHeap(&c->mCipherConfigs[i]);
        }
    }
    MpsNetDefaults d;
    fn_3_AB994(&d);
    d.mOnline = m->mConfig.mMode != 0;
    d.mLocal = m->mConfig.mMode <= 1;
    d.m2 = 1;
    d.mSessions = m->mCount >= 2 ? m->mCount : 2;
    d.mHeapSize = c->mHeapSize;
    d.m14 = c->m8;
    d.m18 = 1;
    if (!fn_3_AB6C0(&d, c->m8, c->mHeapSize)) {
        return 0;
    }
    fn_3_A1CE0(m->mCount * 4);
    fn_3_A1CE0(m->mCount);
    for (int i = 0; i < m->mCount; i++) {
        fn_3_A1CE0(sizeof(MpsSession));
    }
    if (c->mCipherConfigs) {
        fn_3_A1CE0(m->mCount * sizeof(mpsClientCipherManager));
        for (int i = 0; i < m->mCount; i++) {
            fn_3_A1CE0(sizeof(mpsClientCipherManager));
        }
    }
    m->mInitialized = 1;
    m->m18 = 1;
    return 1;
}

// The configuration (the network library's defaults until one is set).
extern "C" void fn_3_A05A0(MpsConfig* out) {
    if (!out) {
        return;
    }
    MpsManager* m = &sMgr;
    if (!m->m18) {
        memset(&m->mConfig, 0, sizeof(m->mConfig));
        MpsNetDefaults d;
        fn_3_AB994(&d);
        if (d.mOnline) {
            if (d.mLocal) {
                m->mConfig.mMode = 1;
            } else {
                m->mConfig.mMode = 3;
            }
        } else {
            m->mConfig.mMode = 0;
        }
        m->mConfig.mHeapSize = d.mHeapSize;
        m->mConfig.m8 = d.m14;
        m->mConfig.mConfigs = 0;
        m->mConfig.mCipherConfigs = 0;
        m->mConfig.mConfigCount = 0;
        m->m18 = 1;
    }
    out->mMode = m->mConfig.mMode;
    out->mHeapSize = m->mConfig.mHeapSize;
    out->m8 = m->mConfig.m8;
    out->mConfigs = m->mConfig.mConfigs;
    out->mCipherConfigs = m->mConfig.mCipherConfigs;
    out->mConfigCount = m->mConfig.mConfigCount;
}

extern "C" void fn_3_A06A4() {}

// ---- the cipher session ----------------------------------------------------

void mpsClientCipherManager::ReleaseMessage() {
    if (mHolding) {
        mHolding = 0;
        mHeld.mCur = 0;
        mHeld.mBegin = 0;
        mHeld.mSize = 0;
        return;
    }
    mSession->Release();
}

// The next message, decrypted (rekeying as the peer asks).
inline NetMessage* mpsClientCipherManager::Receive() {
    NetMessage* msg = mSession->Receive();
    if (!msg) {
        return 0;
    }
    msg->mCur += mHeaderLength;
    u16 id;
    msg->ReadU16(&id);
    if (id != 0x30) {
        msg->mCur = msg->mBegin;
        if (!IS_PLAIN(id)) {
            mSession->Release();
            fn_3_A7724(mSession);
            return 0;
        }
        return msg;
    }
    int size = mBufSize;
    if (!mCipher.Decrypt(msg->mCur, msg->mSize - mHeaderLength - 2, mBuf, &size)) {
        mSession->Release();
        fn_3_A7724(mSession);
        return 0;
    }
    mSession->Release();
    id = MpsNetToHost(*(u16*)(mBuf + mHeaderLength));
    if (id == 0x31) {
        mCipher.SetRecvKey(mBuf + mHeaderLength + 2, size - mHeaderLength - 2);
        return Receive();
    }
    mHolding = 1;
    mHeld.mCur = mBuf;
    mHeld.mBegin = mBuf;
    mHeld.mSize = size;
    return &mHeld;
}

// Sends the message begun (then the new key, when it is time to rekey).
u8 mpsClientCipherManager::EndSend() {
    if (!Flush()) {
        return 0;
    }
    if (mCipher.mRekeyPending) {
        for (int i = 0; i < mRandomLength; i++) {
            mRandom[i] = rand() % 256;
        }
        NetMessage* msg = mSession->BeginSend();
        if (msg) {
            mPending = msg;
        }
        msg->WriteU16(0x31);
        msg->WriteData(mRandom, mRandomLength);
        Flush();
        if (mCipher.mSendKey->Reset(mRandom, mRandomLength)) {
            mCipher.mSendKeyed = 1;
        }
        mCipher.mRekeyPending = 0;
    }
    return 1;
}

NetMessage* mpsClientCipherManager::BeginSend() {
    NetMessage* msg = mSession->BeginSend();
    if (msg) {
        mPending = msg;
    }
    return msg;
}

// Answers the server's key (0x35) with ours (0x36).
u8 mpsClientCipherManager::Answer() {
    (mSession->*mSession->mState)();
    NetMessage* msg = mSession->Receive();
    if (!msg) {
        return 0;
    }
    u16 id;
    msg->ReadU16(&id);
    if (id != 0x35) {
        mSession->Release();
        fn_3_A7724(mSession);
        return 0;
    }
    int size = mBufSize;
    if (!mCipher.Respond(msg->mCur, msg->mSize - (msg->mCur - msg->mBegin), mBuf, &size)) {
        fn_3_A7724(mSession);
        return 0;
    }
    mSession->Release();
    NetMessage* out = mSession->BeginSend();
    out->WriteU16(0x36);
    out->WriteData(mBuf, size);
    return mSession->Send();
}

// Starts the key exchange (0x34) with a new random send key.
u8 mpsClientCipherManager::Hello() {
    for (int i = 0; i < mRandomLength; i++) {
        mRandom[i] = rand() % 256;
    }
    if (mCipher.mSendKey->Reset(mRandom, mRandomLength)) {
        mCipher.mSendKeyed = 1;
    }
    int size = mBufSize;
    if (!mCipher.MakeHello(mBuf, &size)) {
        fn_3_A7724(mSession);
        return 0;
    }
    NetMessage* out = mSession->BeginSend();
    out->WriteU16(0x34);
    out->WriteData(mBuf, size);
    return mSession->Send();
}

// Whether the session was made with this configuration.
u8 mpsClientCipherManager::Matches(const MpsCipherConfig* config) {
    if (config->mKeyLength != mKeyLength) {
        return 0;
    }
    for (int i = 0; i < mKeyLength; i++) {
        if (mKeyData[i] != config->mKey[i]) {
            return 0;
        }
    }
    if (config->mClientKeyLength != mClientKeyLength) {
        return 0;
    }
    if (config->mSessionKeyLength != mRandomLength) {
        return 0;
    }
    if (config->mBlockLength != mBlockLength) {
        return 0;
    }
    if (config->mHeaderLength != mHeaderLength) {
        return 0;
    }
    const u16* ids = config->mPlainIds;
    if (ids) {
        int count = config->mPlainIdCount;
        if (count) {
            if (!mPlain) {
                return 0;
            }
            for (int id = mMinId; id <= mMaxId; id++) {
                if (mPlain[id - mMinId]) {
                    int j;
                    for (j = 0; j < count; j++) {
                        if (id == ids[j]) {
                            break;
                        }
                    }
                    if (j == count) {
                        return 0;
                    }
                }
            }
            for (int j = 0; j < count; j++) {
                u16 id = ids[j];
                if (id < mMinId || mMaxId < id) {
                    return 0;
                }
                if (!mPlain[id - mMinId]) {
                    return 0;
                }
            }
            return 1;
        }
    }
    if (mPlain) {
        return 0;
    }
    return 1;
}

// The buffer a message needs: the larger of a block-padded payload and the
// padded key exchange.
static inline u16 BufferSize(const MpsCipherConfig* config) {
    u32 block = config->mBlockLength + 8;
    if (block & 7) {
        block = ((block >> 3) + 1) * 8;
    }
    u16 size = block + 2;
    u32 keys = (u32)(config->mClientKeyLength + config->mSessionKeyLength) + 0xA;
    if (keys & 7) {
        keys = ((keys >> 3) + 1) * 8;
    }
    u16 size2 = keys + 2;
    if (size < size2) {
        size = size2;
    }
    return size;
}

u8 mpsClientCipherManager::Init(const MpsCipherConfig* config) {
    if (!config->mKey || !config->mKeyLength || !config->mClientKeyLength || !config->mSessionKeyLength || !config->mBlockLength) {
        return 0;
    }
    u16 bufSize = BufferSize(config);
    if (mKey.Init(config->mKeyLength)) {
        mKey.Set(config->mKey, config->mKeyLength);
        mKeyLength = config->mKeyLength;
        mKeyData = (u8*)fn_3_A1C04(mKeyLength);
        if (mKeyData) {
            memcpy(mKeyData, config->mKey, mKeyLength);
            if (mClientKey.Init(config->mClientKeyLength)) {
                mClientKeyLength = config->mClientKeyLength;
                if (mSessionKey.Init(config->mSessionKeyLength)) {
                    mRandom = (u8*)fn_3_A1C04(config->mSessionKeyLength);
                    mRandomLength = config->mSessionKeyLength;
                    if (mRandom) {
                        if (fn_3_A6B14(&mCipher, &mKey, &mSessionKey, &mClientKey, config->mSessionKeyLength, config->mClientKeyLength, config->mBlockLength)) {
                            mBlockLength = config->mBlockLength;
                            mHeaderLength = config->mHeaderLength;
                            if (config->mPlainIds && config->mPlainIdCount) {
                                mMinId = 0xFFFF;
                                mMaxId = 0;
                                for (int i = 0; i < config->mPlainIdCount; i++) {
                                    u16 id = config->mPlainIds[i];
                                    if (id < mMinId) {
                                        mMinId = id;
                                    }
                                    if (mMaxId < id) {
                                        mMaxId = id;
                                    }
                                }
                                mPlain = (u8*)fn_3_A1C04(mMaxId - mMinId + 1);
                                if (!mPlain) {
                                    return 0;
                                }
                                for (int id = mMinId; id <= mMaxId; id++) {
                                    mPlain[id - mMinId] = 0;
                                }
                                for (int i = 0; i < config->mPlainIdCount; i++) {
                                    mPlain[config->mPlainIds[i] - mMinId] = 1;
                                }
                            } else {
                                mMinId = 0;
                                mMaxId = 0;
                                mPlain = 0;
                            }
                            mBuf = (u8*)fn_3_A1C04(bufSize);
                            if (mBuf) {
                                mBufSize = bufSize;
                                mPending = 0;
                                mHeld.mCur = 0;
                                mHeld.mBegin = 0;
                                mHeld.mSize = 0;
                                mHolding = 0;
                                srand((u32)this * (u32)OSGetTime());
                                return 1;
                            }
                            return 0;
                        }
                        return 0;
                    }
                    return 0;
                }
            }
            return 0;
        }
        return 0;
    }
    return 0;
}

// Counts the allocations Init makes.
void mpsClientCipherManager::CountHeap(const MpsCipherConfig* config) {
    u16 bufSize = BufferSize(config);
    fn_3_A4A78(config->mKeyLength);
    fn_3_A1CE0(config->mKeyLength);
    fn_3_A4A78(config->mClientKeyLength);
    fn_3_A4A78(config->mSessionKeyLength);
    fn_3_A1CE0(config->mSessionKeyLength);
    fn_3_A6C20(config->mSessionKeyLength, config->mClientKeyLength, config->mBlockLength);
    const u16* ids = config->mPlainIds;
    if (ids) {
        int count = config->mPlainIdCount;
        if (count) {
            u16 max = 0;
            u16 min = 0xFFFF;
            for (int i = 0; i < count; i++) {
                u16 id = ids[i];
                if (id < min) {
                    min = id;
                }
                if (max < id) {
                    max = id;
                }
            }
            fn_3_A1CE0(max - min + 1);
        }
    }
    fn_3_A1CE0(bufSize);
}

mpsClientCipherManager::~mpsClientCipherManager() {
    fn_3_A1BD8(mBuf);
    fn_3_A1BD8(mPlain);
    fn_3_A1BD8(mRandom);
}

mpsClientCipherManager::mpsClientCipherManager() {
    mRandom = 0;
    mRandomLength = 0;
    mBlockLength = 0;
    mHeaderLength = 0;
    mMinId = 0;
    mMaxId = 0;
    mPlain = 0;
    mBuf = 0;
    mBufSize = 0;
    mPending = 0;
    mHolding = 0;
    mSession = 0;
}

// ---- the port listener -----------------------------------------------------

extern "C" {
MpsListener* fn_3_ABD28(void* p);
u8 fn_3_ABAD0(MpsListener* l, s16 port);
void fn_3_ABC48(s16 port);
}

extern "C" void fn_3_A1AA0() {
    MpsManager* m = &sMgr;
    if (m->mListener) {
        delete m->mListener;
        m->mListener = 0;
    }
    m->mPortValue = 0;
    m->mPortSet = 0;
}

extern "C" u8 fn_3_A1B04() {
    MpsManager* m = &sMgr;
    if (!m->mPortSet) {
        return 0;
    }
    void* p = fn_3_A1C04(0x30);
    MpsListener* l = 0;
    if (p) {
        l = fn_3_ABD28(p);
    }
    m->mListener = l;
    if (!l) {
        return 0;
    }
    return fn_3_ABAD0(l, m->mPortValue) != 0;
}

extern "C" void fn_3_A1B8C(s16 port) {
    fn_3_A1CE0(0x30);
    fn_3_ABC48(port);
    sMgr.mPortValue = port;
    sMgr.mPortSet = 1;
}

// ---- the library heap ------------------------------------------------------

// The library's heap (a fixed block) and the dynamic one
// (mtStreamOutputBuffer.cpp).
class mtStaticMemoryManager {
public:
    mtStaticMemoryManager();
    virtual ~mtStaticMemoryManager();
    /* 0x04 */ u8 unk4[0x14];
};
class mtDynamicMemoryManager {
public:
    mtDynamicMemoryManager();
    virtual ~mtDynamicMemoryManager();
    /* 0x04 */ u8 unk4;
};

static mtStaticMemoryManager sStaticHeap;
static mtDynamicMemoryManager sDynamicHeap;

extern "C" {
void fn_3_A1DC8(void* heap, void* p);
void* fn_3_A1DCC(void* heap, u32 size);
void fn_3_A1E3C(void* heap);
u32 fn_3_A1E58(void* heap, void* mem, u32 size);
u32 fn_3_A1EAC(void* heap);
void fn_3_A1EB4(void* heap, u32 size);
void fn_3_A1EF8(void* heap, u32 size);
}

extern "C" void fn_3_A1BD8(void* p) {
    fn_3_A1DC8(&sStaticHeap, p);
}

extern "C" void* fn_3_A1C04(u32 size) {
    return fn_3_A1DCC(&sStaticHeap, size);
}

extern "C" void fn_3_A1C30() {
    fn_3_A1E3C(&sStaticHeap);
}

extern "C" u32 fn_3_A1C58(void* mem, u32 size) {
    return fn_3_A1E58(&sStaticHeap, mem, size);
}

extern "C" u32 fn_3_A1C8C() {
    return fn_3_A1EAC(&sStaticHeap);
}

extern "C" void fn_3_A1CB4(u32 size) {
    fn_3_A1EB4(&sStaticHeap, size);
}

extern "C" void fn_3_A1CE0(u32 size) {
    fn_3_A1EF8(&sStaticHeap, size);
}
