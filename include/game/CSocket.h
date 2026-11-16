#ifndef GAME_CSOCKET_H
#define GAME_CSOCKET_H

#include "game/SocketBase.h"
#include "game/CManualMsgRecver.h"

// Client socket over an mps session (CSocket.cpp).
class CSocket : public SocketBase {
public:
    /* 0x018 */ int mState;
    /* 0x01C */ u32 mSession; // mps session handle, 0 if none
    /* 0x020 */ u8 unk20[4];
    /* 0x024 */ char mHost[0x100];
    /* 0x124 */ u16 mPort;
    /* 0x126 */ s8 mClosing;
    /* 0x127 */ u8 unk127[0x29];

    virtual void Update();
    virtual void Unk10();
    virtual u8 IsConnected();
    virtual void Connect(int a, int b, const char* host, int d);
    virtual void OnError(int code);
    virtual void Unk20();
    virtual void Unk24();
    virtual void Init();
    virtual void Unk2C();
    virtual void Unk30();
    virtual void OnMessage() = 0;
    virtual void Unk38();
    virtual void Unk3C();
};

// Connection to the world host (CSocketPS.cpp). Also reassembles large
// messages through its CManualMsgRecver member.
class CSocketPS : public CSocket {
public:
    CSocketPS();
    virtual void Update();
    virtual void OnError(int code);
    virtual void Init();
    virtual void Unk2C();
    virtual void Unk30();
    virtual void OnMessage();
    virtual void Unk38();

    /* 0x0150 */ CManualMsgRecver mRecver;
    /* 0x1168 */ u8 unk1168[0x14];
    /* 0x117C */ u32 unk117C;
    /* 0x1180 */ u8 unk1180[0x30];
};

// Master-server request interface (implemented by CSocketMS).
class ISocketMS {
public:
    /* 0x00 */ u16 mPendingId; // request awaiting a reply, 0xFFFF if none
    /* 0x08 */ s64 mSentTime;  // OSGetTime() when it was sent
    /* 0x10 */ // vtable

    virtual void Unk08() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk10() = 0;
    virtual void Unk14() = 0;
    virtual void Unk18() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk20() = 0;
    virtual void Unk24() = 0;
};

// Connection to the master server (CSocketMS.cpp).
class CSocketMS : public CSocket, public ISocketMS {
public:
    CSocketMS();
    virtual void Update();
    virtual void OnError(int code);
    virtual void Init();
    virtual void OnMessage();
    virtual void Unk38();
    virtual void Unk08();
    virtual void Unk0C();
    virtual void Unk10();
    virtual void Unk14();
    virtual void Unk18();
    virtual void Unk1C();
    virtual void Unk20();
    virtual void Unk24();

    /* 0x0168 */ u8 unk168[0x2100 - 0x168];
};

extern CSocketPS gSocketPS;
extern CSocketMS gSocketMS;

#endif
