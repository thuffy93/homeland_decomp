#ifndef GAME_MPSCLIENTCIPHERMANAGER_H
#define GAME_MPSCLIENTCIPHERMANAGER_H

// The client's cipher manager (client/mpsClientCipherManager.cpp; the class name is
// the game's own string), used by the session table (client/mpsSession.cpp).
#include "types.h"
#include "game/NetMessage.h"
#include "game/mtStream.h"

extern "C" {
void MpsHeapFree(void* p);   // the library heap (mpsHeap.cpp)
void* MpsHeapAlloc(u32 size);
void MpsHeapReserve(u32 size);  // (counts an allocation, for the heap size)
}

// The network byte order is the host's.
inline u16 MpsNetToHost(u16 x) {
    return x;
}

// A session (mtStreamOutputBuffer.cpp).
typedef mpsCommunicationModule MpsSession;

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

// A cipher session: wraps a session, encrypting what it sends and decrypting
// what it receives (message 0x30), with a key exchange (0x34-0x36) and
// rekeying (0x31). The configuration's plain IDs go unencrypted.
// (Whether the message ID goes unencrypted.)
#define IS_PLAIN(id) (mPlain && (id) >= mMinId && mMaxId >= (id) && mPlain[(id) - mMinId])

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
        u16 id = *(u16*)mPending->mBegin;
        if (mPlain && mMinId <= id && id <= mMaxId && mPlain[id - mMinId]) {
            mPending = 0;
            mSession->Send();
            return 1;
        }
        u8* cur = mPending->mCur;
        int size = mBufSize;
        if (!mCipher.Encrypt(mPending->mBegin, mPending->mCur - mPending->mBegin, mBuf, (u32*)&size)) {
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

    /* 0x04 */ mpsCipherManager mCipher;
    /* 0x34 */ mtBlowfishCipherModule mKey;
    /* 0x48 */ mtBlowfishCipherModule mClientKey;
    /* 0x5C */ mtBlowfishCipherModule mSessionKey;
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

#endif
