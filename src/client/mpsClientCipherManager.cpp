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

// A session (mtStreamOutputBuffer.cpp).
class MpsSession {
public:
    typedef void (MpsSession::*State)();

    /* 0x00 */ u8 unk0[4];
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
};

class MpsCipherSession;

// The session table.
struct MpsManager {
    /* 0x00 */ u32 m0;
    /* 0x04 */ u8 unk4[0x15];
    /* 0x19 */ u8 mInitialized;
    /* 0x1A */ u8 unk1A[6];
    /* 0x20 */ u8 mStarted;
    /* 0x21 */ u8 unk21;
    /* 0x22 */ u16 mCount;
    /* 0x24 */ MpsSession** mSessions;
    /* 0x28 */ MpsCipherSession** mCiphers; // (null: no ciphers)
    /* 0x2C */ u8* mUsed;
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
