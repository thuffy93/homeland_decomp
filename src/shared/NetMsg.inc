// Outgoing message API over the client connection. Shared by alone and
// client; each src/<module>/NetMsg.cpp includes this file.
#include "game/NetMsg.h"
#include "game/SocketBase.h"
#include "game/CManualMsgSender.h"
#include "game/NetMessage.h"

// The client socket (CSocketPS.cpp); only the fields used here.
class CSocketPS : public SocketBase {
public:
    virtual bool Unk10();
    virtual bool IsConnected();
    virtual void Connect(int a, int b, const char* host, int d);
    virtual void OnError(int code);
    virtual void SetDisconnectCallback(void* ctx, void* cb);
    virtual void ClearDisconnectCallback();
    virtual void Init();

    /* 0x018 */ u8 unk18[4];
    /* 0x01C */ u32 mSession; // mps session handle, 0 if none
    /* 0x020 */ u8 unk20[0x106];
    /* 0x126 */ s8 mClosing;
};

extern "C" {
#if defined(MODULE_ALONE)
extern CSocketPS lbl_2_bss_46A00;
#define gSocketPS lbl_2_bss_46A00
#elif defined(MODULE_CLIENT)
extern CSocketPS lbl_3_bss_54BE0;
#define gSocketPS lbl_3_bss_54BE0
#endif
}

static s16 sMsgId = -1;
static NetMessage* sMsg;
CManualMsgSender gManualMsgSender;
static u8 sNetMsgFlag;

u8 NetMsgBegin(u16 id) {
    CSocketPS* sock = &gSocketPS;
    u32 session = sock->mSession;
    if (session == 0 || sock->mClosing || !sock->IsConnected()) {
        return 0;
    }
    sMsg = mpsBeginSend(session);
    sMsgId = id;
    sMsg->WriteU16(id);
    return 1;
}

void NetMsgEnd() {
    if (gSocketPS.mSession == 0) {
        while (true) {}
    }
    mpsEndSend(gSocketPS.mSession);
    sMsg = NULL;
}

void NetMsgWriteS8(s8 value) {
    sMsg->WriteS8(value);
}

void NetMsgWriteU8(u8 value) {
    sMsg->WriteU8(value);
}

void NetMsgWriteS16(s16 value) {
    sMsg->WriteS16(value);
}

void NetMsgWriteU16(u16 value) {
    sMsg->WriteU16(value);
}

void NetMsgWriteS32(s32 value) {
    sMsg->WriteS32(value);
}

void NetMsgWriteU32(u32 value) {
    sMsg->WriteU32(value);
}

void NetMsgWriteFloat(f32 value) {
    sMsg->WriteFloat(value);
}

void NetMsgWriteVec2(const Vec2* value) {
    sMsg->WriteFloat(value->x);
    sMsg->WriteFloat(value->y);
}

void NetMsgWriteFloatPtr(const f32* value) {
    sMsg->WriteFloat(*value);
}

void NetMsgWriteData(void* data, u32 size) {
    sMsg->WriteData(data, size);
}

void NetMsgWriteU16Array(u16* data, u32 count) {
    sMsg->WriteData(data, count * 2);
}

void NetMsgSetFlag() {
    sNetMsgFlag = 1;
}

void NetMsgClearFlag() {
    sNetMsgFlag = 0;
}
