#ifndef GAME_NETSTARTUPTASK_H
#define GAME_NETSTARTUPTASK_H

#include "types.h"

// Brings the network interface up (DHCP, PPP or static IP) and keeps it
// running. The base class is in TakeBackBalloon_2.cpp (misnamed split); each
// module derives from it. Data is declared before the virtuals, so the vptr
// lands at 0x1C.
class NetStartupTask {
public:
    /* 0x00 */ int mState; // 0: idle, 2: up
    /* 0x04 */ u8 unk4[0x18];
    /* 0x1C */ // vtable

    NetStartupTask();
    ~NetStartupTask();
    void Stop();
    void Start(int a, int b, int c);
    void Update();

    virtual void Unk08() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk10() = 0;
    virtual void Unk14() = 0;
    virtual void Unk18() = 0;
    virtual void Unk1C() = 0;
    virtual int Unk20() = 0;
    virtual void Unk24() = 0;
};

// Link-up helper used by the startup sequence (unk_088DC8.cpp; placeholder
// name).
class NetLinkTask {
public:
    NetLinkTask();
    void Start(void* ctx, void (*callback)(void* ctx, bool ok));
    void Stop();
    void Update();

    u8 unk0[0x10];
};

#endif
