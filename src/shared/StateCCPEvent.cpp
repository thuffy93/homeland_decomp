// The local player is in an event (alone and client): the event's message
// shows in the player's balloon; cancel asks the host to skip (message
// 0x159). Placeholder names for the main.dol message calls.
#include "game/StateCCP.h"
#include "game/Camera.h"

// A message being shown (main.dol). Placeholder.
struct EventMessage {
    /* 0x000 */ u8 unk0[0x204];
    /* 0x204 */ int mId; // -1: none
    /* 0x208 */ u8 unk208[0x14];
};

extern "C" {
void fn_8001BFF0(EventMessage* msg);
void fn_8001C018(EventMessage* msg);
void fn_8001BF20(EventMessage* msg);
void fn_8001BFB8();
const char* fn_8001C28C();
void* MenuStackForPlayer(int a);
void CloseAllMenus(void* menu);
}

static EventMessage sMessage;

class StateCCPEvent : public ActionStateCCP {
public:
    virtual void Update(CControllablePlayer* owner);
    virtual void Enter(CControllablePlayer* owner);
    virtual void Exit(CControllablePlayer* owner);
    virtual int GetId();
    void SetSkippable(u8 a);

    /* 0x4 */ u16 mEvent;
    /* 0x6 */ u8 mSkippable;
    /* 0x7 */ u8 unk7;
    /* 0x8 */ u8 mKeepCamera;
    /* 0xC */ u32 mMessage;
};

void StateCCPEvent::Enter(CControllablePlayer* owner) {
    fn_8001BFF0(&sMessage);
    if (owner->mType == 0x4011) {
        if (mMessage != 100000) {
            fn_8001C018(&sMessage);
            Balloon* balloon = owner->GetBalloon();
            balloon->Set("");
            balloon->unk104 = 0;
            u16 id = owner->mId;
            if (NetMsgBegin(0x142)) {
                NetMsgWriteU16(id);
                NetMsgEnd();
            }
        } else {
            fn_8001BFB8();
        }
        CloseAllMenus(MenuStackForPlayer(3));
    }
    mKeepCamera = 0;
}

void StateCCPEvent::Update(CControllablePlayer* owner) {
    if (!mSkippable) {
        return;
    }
    PlayerPad pad = owner->mPad;
    if (PadCancelHeld(&pad)) {
        u16 event;
        u16 id;
        id = owner->mId;
        event = mEvent;
        if (NetMsgBegin(0x159)) {
            NetMsgWriteU16(event);
            NetMsgWriteU16(id);
            NetMsgEnd();
        }
    }
}

void StateCCPEvent::SetSkippable(u8 a) {
    mSkippable = 0;
    unk7 = a;
}

void StateCCPEvent::Exit(CControllablePlayer* owner) {
    if (owner->mType == 0x4011 && !mKeepCamera) {
        gCamera.mFollow.Reset();
    }
    if (sMessage.mId != -1) {
        fn_8001BF20(&sMessage);
        Balloon* balloon = owner->GetBalloon();
        balloon->Set(fn_8001C28C());
        balloon->unk104 = 1;
        balloon->unk100 = 0;
    }
}

int StateCCPEvent::GetId() {
    return 7;
}
