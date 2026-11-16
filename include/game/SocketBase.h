#ifndef GAME_SOCKETBASE_H
#define GAME_SOCKETBASE_H

#include "types.h"

// "Please wait" frame shown while a network operation is pending.
class FrameNetWait {
public:
    /* 0x0 */ u8 unk0[2];
    /* 0x2 */ u8 mFlags; // 0x20: error shown, 0x40: closed
};

// Base of the UI frames, allocated from the frame heap (main.dol).
class Frame {
public:
    static void* operator new(u32 size);
};

// Network error dialog; calls back into its socket when dismissed.
class NetErrorFrame : public Frame {
public:
    NetErrorFrame(void* owner, void (*onClose)(void*), int code);
    void SetCode(int code); // main.dol

    u8 unk0[0x12C];
};

// Base of the client/server sockets. Data is declared before the virtuals, so
// the vptr lands at 0x14.
class SocketBase {
public:
    /* 0x00 */ u8 mConnectFlag;
    /* 0x04 */ NetErrorFrame* mErrorFrame;
    /* 0x08 */ s16 mErrorDelay; // frames until mErrorCode is shown
    /* 0x0C */ int mErrorCode;
    /* 0x10 */ FrameNetWait* mWaitFrame;
    /* 0x14 */ // vtable

    SocketBase(int errorCode);
    virtual ~SocketBase();
    virtual void Update();
    virtual void Unk10() = 0;
    virtual void Unk14() = 0;
    virtual void Connect(int a, int b, const char* host, int d) = 0;
    virtual void OnError(int code) = 0;
    virtual void Unk20() = 0;
    virtual void Unk24() = 0;
    virtual void Unk28() = 0;

    void ConnectTo(int a, int b, u32 ip, int d);
    void ConnectToAlt(int a, int b, u32 ip, int d);
    void Unk3744();
    void ShowError(int code);
    static void OnErrorClosed(SocketBase* self);
    void Unk3818();
    void CloseWaitFrame();
};

#endif
