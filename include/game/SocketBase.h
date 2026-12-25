#ifndef GAME_SOCKETBASE_H
#define GAME_SOCKETBASE_H

#include "types.h"

// Base of the UI frames (main.dol): allocated from the frame heap, with a
// flags byte at +2 and a message code.
class Frame {
public:
    static void* operator new(u32 size);
    void SetCode(int code);

    /* 0x0 */ u8 unk0[2];
    /* 0x2 */ u8 mFlags; // 0x20: error shown, 0x40: closed
    /* 0x003 */ u8 unk3[0x126];
    /* 0x129 */ u8 mCanClose;
    /* 0x12A */ s16 mTimer; // frames since it was shown
};

// A network message window (FrameNetWait.cpp): "please wait" while an
// operation is pending, or, with a close callback, an error that cancel
// dismisses. `code` is really the message text.
class FrameNetWait : public Frame {
public:
    FrameNetWait(int code);
    FrameNetWait(void* owner, void (*onClose)(void*), int code);
};

// Base of the client/server sockets. Data is declared before the virtuals, so
// the vptr lands at 0x14. It has 8 virtual slots (0x08-0x24); the zero word
// after them in __vt__10SocketBase is padding (SSocketMS's vtable shows the
// slot count). Init is introduced by CSocket.
class SocketBase {
public:
    /* 0x00 */ u8 mConnectFlag;
    /* 0x04 */ FrameNetWait* mErrorFrame;
    /* 0x08 */ s16 mErrorDelay; // frames until mErrorCode is shown
    /* 0x0C */ int mErrorCode;
    /* 0x10 */ FrameNetWait* mWaitFrame;
    /* 0x14 */ // vtable

    SocketBase(int errorCode);
    virtual ~SocketBase();
    virtual void Update();
    virtual bool Unk10() = 0;
    virtual bool IsConnected() = 0;
    virtual void Connect(int a, int b, const char* host, int d) = 0;
    virtual void OnError(int code) = 0;
    // Called as cb(ctx, errorCode, flag) when the connection drops.
    virtual void SetDisconnectCallback(void* ctx, void* cb) = 0;
    virtual void ClearDisconnectCallback() = 0;

    void ConnectTo(int a, int b, u32 ip, int d);
    void ConnectToAlt(int a, int b, u32 ip, int d);
    void ScheduleError();
    void ClearError();
    void ShowError(int code);
    static void OnErrorClosed(SocketBase* self);
    void ShowWaitFrame(int code);
    void CloseWaitFrame();
};

#endif
