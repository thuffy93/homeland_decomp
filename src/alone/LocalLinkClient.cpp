// The client end of the local link (alone; see LocalLink.cpp): the
// client's connection calls and its NetMessage, whose messages go to the
// host's queue and come from the client's. Placeholder names.

#include "game/LocalLink.h"
#include "game/NetMessage.h"
#include "game/main/mpsStream.h"
#include "game/common.h"

extern "C" {
void TickLocalLinkReceive();          // the host's frame (LocalLinkState.cpp)
}
int GetModeFrameCount();

class LocalClient;

static NetMessage sMessage;
static mpsStream* sOut;
static mpsStream* sIn;

extern "C" int StartLocalLink(LocalClient* c) {
    lbl_2_bss_2CE4 = 1;
    return 0;
}

extern "C" int StartLocalLinkBlocking(LocalClient* c) {
    lbl_2_bss_2CE4 = 1;
    return 0;
}

extern "C" void CancelLocalLinkStart(LocalClient* c) {}

extern "C" void StopLocalLink(LocalClient* c) {
    lbl_2_bss_2CE4 = 0;
}

extern "C" int PollLocalLinkStart(LocalClient* c) {
    return 0;
}

extern "C" int IsLocalLinkUp(LocalClient* c) {
    return lbl_2_bss_2CE4;
}

static int sFrame = -1;

// Runs the host once a frame.
extern "C" void RunLocalHostFrame(LocalClient* c) {
    int frame = GetModeFrameCount();
    if (sFrame != frame) {
        sFrame = frame;
        TickLocalLinkReceive();
    }
}

extern "C" void UpdateLocalSession(LocalClient* c) {
    RunLocalHostFrame(c);
}

extern "C" int OpenLocalSession(LocalClient* c) {
    return 1;
}

extern "C" void CloseLocalSession(LocalClient* c) {}

extern "C" int ConnectLocalSession(LocalClient* c) {
    lbl_2_bss_2CE8 = 1;
    return 1;
}

extern "C" void DisconnectLocalSession(LocalClient* c) {
    lbl_2_bss_2CE8 = 0;
}

extern "C" int LocalSessionStatus(LocalClient* c) {
    return lbl_2_bss_2CE8;
}

extern "C" int LocalSessionError(LocalClient* c) {
    return 0;
}

NetMessage* mpsBeginSend(u32 session) {
    sOut = (mpsStream*)lbl_2_bss_69B0.BeginWrite();
    return &sMessage;
}

u8 mpsEndSend(u32 session) {
    lbl_2_bss_69B0.EndWrite();
    sOut = 0;
    return 1;
}

// The next message from the host, or null.
extern "C" NetMessage* NextLocalHostMessage(LocalClient* c) {
    u32 size;
    lbl_2_bss_69F4.BeginRead((MemReader**)&sIn, &size);
    if (sIn) {
        return &sMessage;
    }
    return 0;
}

extern "C" void ReleaseLocalSessionMessage(LocalClient* c) {
    lbl_2_bss_69F4.EndRead();
    sIn = 0;
}

extern "C" void SetLocalSessionCallback(LocalClient* c) {}

extern "C" void SetLocalSessionKeepAlive(LocalClient* c, int a) {
    lbl_2_bss_2CEC = a;
}

u8 NetMessage::WriteS8(s8 value) {
    int v = value;
    sOut->WriteS8(v);
    return 1;
}

u8 NetMessage::WriteS16(s16 value) {
    sOut->WriteS16(value);
    return 1;
}

u8 NetMessage::WriteS32(s32 value) {
    sOut->WriteU32(value);
    return 1;
}

u8 NetMessage::WriteU8(u8 value) {
    sOut->WriteU8(value);
    return 1;
}

u8 NetMessage::WriteU16(u16 value) {
    sOut->WriteS16(value);
    return 1;
}

u8 NetMessage::WriteU32(u32 value) {
    sOut->WriteU32(value);
    return 1;
}

u8 NetMessage::WriteFloat(f32 value) {
    sOut->WriteFloat(value);
    return 1;
}

s8* NetMessage::ReadS8(s8* out) {
    sIn->ReadS8(out);
    return out;
}

s16* NetMessage::ReadS16(s16* out) {
    sIn->ReadU16((u16*)out);
    return out;
}

s32* NetMessage::ReadS32(s32* out) {
    sIn->ReadU32((u32*)out);
    return out;
}

u8* NetMessage::ReadU8(u8* out) {
    sIn->ReadU8(out);
    return out;
}

u16* NetMessage::ReadU16(u16* out) {
    sIn->ReadU16(out);
    return out;
}

u32* NetMessage::ReadU32(u32* out) {
    sIn->ReadU32(out);
    return out;
}

f32* NetMessage::ReadF32(f32* out) {
    sIn->ReadU32((u32*)out);
    return out;
}

u8 NetMessage::WriteData(void* data, u16 size) {
    sOut->WriteData(data, size);
    return 1;
}
