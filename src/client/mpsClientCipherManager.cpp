// The client's mps layer (client): the messages' read/write cursor
// (NetMessage), the session API over the session table (each handle is an
// index + 1; a session may have a cipher wrapper that takes the calls), and
// the cipher manager. The sessions themselves are in mtStreamOutputBuffer.cpp.
// Placeholder names.
// NONMATCHING: draft.
#include "types.h"
#include "game/NetMessage.h"
#include "game/common.h"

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
};

class MpsCipherSession {
public:
    static void* operator new(u32 size) { return fn_3_A1C04(size); }
    static void operator delete(void* p) { fn_3_A1BD8(p); }
    MpsCipherSession();
    virtual ~MpsCipherSession();
    /* 0x04 */ u8 unk4[0xA4];
    /* 0xA8 */ MpsSession* mSession;
};

// The library's configuration (CNetStartupTask.cpp's MpsConfig).
struct MpsSessionConfig {
    /* 0x0 */ u32 mBuffer;
    /* 0x4 */ u32 mCipher;
    /* 0x8 */ u16 mPort;
};
struct MpsCipherConfig {
    /* 0x00 */ u8 mOn;
    /* 0x01 */ u8 unk1[0x1B];
};

// The session table.
struct MpsManager {
    /* 0x00 */ u32 mMode;
    /* 0x04 */ int unk4;
    /* 0x08 */ u16 unk8;
    /* 0x0C */ MpsSessionConfig* mConfigs;
    /* 0x10 */ MpsCipherConfig* mCipherConfigs; // (null: no ciphers)
    /* 0x14 */ u8 mConfigCount;
    /* 0x15 */ u8 unk15[3];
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
};

extern "C" {
extern MpsManager lbl_3_bss_5F798;
extern u8 lbl_3_data_1F730[]; // the sending state's member pointer
void fn_3_A6EA8(MpsSession* s, int key);
void fn_3_A7578(MpsSession* s, int kind, void* cb, void* ctx);
void fn_3_A7D44(void* in);
NetMessage* fn_3_A7DCC(void* in);
void fn_3_A7724(MpsSession* s);
void fn_3_A7244(MpsSession* s);
u8 fn_3_A78B0(MpsSession* s, const char* host, u16 port, u8 a, u8 b);
u8 fn_3_A81F4(void* out);
NetMessage* fn_3_A83F4(void* out, u16 port);
int __ptmf_cmpr(const void* a, const void* b);
u8 fn_3_A12D0(u8* config, MpsCipherSession* c);
void fn_3_A06A8(MpsCipherSession* c);
NetMessage* fn_3_A06F4(MpsCipherSession* c);
u8 fn_3_A0B54(MpsCipherSession* c);
NetMessage* fn_3_A0F78(MpsCipherSession* c);
u8 fn_3_A0FBC(MpsCipherSession* c);
u8 fn_3_A1174(MpsCipherSession* c);
}

#define sMgr lbl_3_bss_5F798


// (Each call checks the handle the same way.)
#define BAD(m, i) ((i) < 0 || (m)->mCount <= (i) || !(m)->mUsed[i])

// Sets the session's key.
extern "C" void fn_3_9F378(u32 session, int key) {
    int i = session - 1;
    MpsManager* m = &sMgr;
    if (!BAD(m, i)) {
        fn_3_A6EA8(m->mSessions[i], key);
    }
}

// Sets one of its callbacks.
extern "C" void fn_3_9F3D4(u32 session, void* cb, void* ctx, int kind) {
    int i = session - 1;
    MpsManager* m = &sMgr;
    if (!BAD(m, i)) {
        fn_3_A7578(m->mSessions[i], kind, cb, ctx);
    }
}

// Releases the received message.
extern "C" void fn_3_9F444(u32 session) {
    int i = session - 1;
    MpsManager* m = &sMgr;
    if (!BAD(m, i)) {
        if (m->mCiphers && m->mCiphers[i]) {
            fn_3_A06A8(m->mCiphers[i]);
        } else {
            fn_3_A7D44(m->mSessions[i]->mIn);
        }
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
        return fn_3_A06F4(m->mCiphers[i]);
    }
    MpsSession* s = m->mSessions[i];
    NetMessage* msg = 0;
    s->mClosed = 0;
    if (s->mInHead != s->mInTail) {
        msg = fn_3_A7DCC(s->mIn);
    }
    if (s->mClosed) {
        fn_3_A7724(s);
    }
    return msg;
}

u8 mpsEndSend(u32 session) {
    int i = session - 1;
    MpsManager* m = &sMgr;
    if (BAD(m, i)) {
        return 0;
    }
    if (m->mCiphers && m->mCiphers[i]) {
        return fn_3_A0B54(m->mCiphers[i]);
    }
    MpsSession* s = m->mSessions[i];
    if (fn_3_A81F4(s->mOut)) {
        if (__ptmf_cmpr(&s->mState, lbl_3_data_1F730) == 0 && s->mAA && s->mB4) {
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
        return fn_3_A0F78(m->mCiphers[i]);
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
        return fn_3_A0FBC(m->mCiphers[i]);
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
        return fn_3_A1174(m->mCiphers[i]);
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
    if (i >= 0 && i < m->mCount) {
        if (!m->mUsed[i]) {
            return;
        }
        fn_3_A7724(m->mSessions[i]);
    }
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
    if (i >= 0 && i < m->mCount) {
        if (!m->mUsed[i]) {
            return;
        }
        fn_3_A7724(m->mSessions[i]);
        m->mUsed[i] = 0;
    }
}

struct MpsBufferConfig {
    u32 mBuffer;
    u32 mCipher;
    u16 mPort;
};

// Opens a free session made for the buffer (and cipher) configuration.
extern "C" u32 fn_3_9F9BC(const MpsBufferConfig* buf, u8* cipher) {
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
        if (cipher && *cipher) {
            if (!(m->mCiphers && m->mCiphers[i]) || !fn_3_A12D0(cipher, m->mCiphers[i])) {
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

extern "C" {
void fn_3_AA588();
int fn_3_AA4AC();
int fn_3_A8D40();
int fn_3_A931C(MpsNetSettings* s);
int fn_3_AA7F0(MpsNetSettings* s);
void fn_3_AB1D0();
u8 fn_3_AB304(MpsManager* m);
u8 fn_3_A7A2C(MpsSession* s, u32 buffer, u32 cipher, u16 port);
u8 fn_3_A148C(MpsCipherSession* c, MpsCipherConfig* config);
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
    if (m->mCipherConfigs) {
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
    for (int i = 0; i < m->mConfigCount; i++) {
        MpsSessionConfig* c = &m->mConfigs[i];
        if (!fn_3_A7A2C(m->mSessions[i], c->mBuffer, c->mCipher, c->mPort)) {
            return 0;
        }
    }
    if (m->mCipherConfigs) {
        for (int i = 0; i < m->mCount; i++) {
            if (m->mCipherConfigs[i].mOn) {
                m->mCiphers[i] = new MpsCipherSession;
                if (!m->mCiphers[i]) {
                    return 0;
                }
                if (!fn_3_A148C(m->mCiphers[i], &m->mCipherConfigs[i])) {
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
