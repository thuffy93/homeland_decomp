// The local link (alone): in one-player play the client and the host talk
// through two message queues (game/MsgQueue.h) instead of a socket. Once
// a frame the host's GameObject receives the queued messages; messages to
// the client are queued the other way. Placeholder names.
// NONMATCHING: draft.
#include "game/LocalLink.h"
#include "game/main/mpsStream.h"
#include "game/common.h"

u32 MsgWriterRemaining(MsgWriter* writer);
extern "C" {
extern int lbl_2_bss_2C88;    // connected (below)
}
int GetModeFrameCount();

// The host's game object (alone GameObject.cpp).
class GameObject {
public:
    GameObject();
    virtual ~GameObject();
    void OnReceive(LocalMessage* msg);
    void Unk10();
    int Unk1C(void* a);
    int Unk20(void* a);
};

class LocalLink {
public:
    LocalLink();
};

LocalLink::LocalLink() {}

// SNetStartupTask.cpp and HostMsg0A3084.cpp reach these two by their labels,
// so they carry those names (one object each, as in the original).
#define sLink lbl_2_bss_2934
#define sMessage lbl_2_bss_2954
LocalLink sLink;
static GameObject sHost;
LocalMessage sMessage;
static int sLastState;
extern "C" {
int lbl_2_bss_2C88 __attribute__((aligned(8))); // the host is connected (8-aligned in the original's .bss)
}

extern "C" int fn_2_1B2A8(LocalLink* link) {
    lbl_2_bss_2C88 = 1;
    return 0;
}

extern "C" int fn_2_1B2C0(LocalLink* link) {
    lbl_2_bss_2C88 = 1;
    return 0;
}

extern "C" void fn_2_1B2D8(LocalLink* link) {
    lbl_2_bss_2C88 = 0;
}

extern "C" int fn_2_1B2E8(LocalLink* link) {
    return 0;
}

static int sFrame = -1;

// Once a frame: the host receives the queued messages and follows the
// link's state.
extern "C" void UpdateLocalLink(LocalLink* link) {
    int frame = GetModeFrameCount();
    if (sFrame == frame) {
        return;
    }
    sFrame = frame;
    Countdowns* c = &lbl_2_bss_2CF0;
    if (c->mA <= 0) {
        MemReader* reader;
        u32 size;
        while (lbl_2_bss_69B0.BeginRead(&reader, &size)) {
            LocalMessage msg(reader, size);
            sHost.OnReceive(&msg);
            lbl_2_bss_69B0.EndRead();
        }
        c->mA = lbl_2_bss_2CF0.mStartA;
    }
    int state = lbl_2_bss_2CE8;
    if (state == 1) {
        sHost.Unk1C(0);
        lbl_2_bss_2CE8 = 2;
    } else if (sLastState == 2 && state == 0) {
        sHost.Unk20(0);
        lbl_2_bss_69F4.Reset();
    }
    sLastState = state;
    sHost.Unk10();
}

// Queues a message to the client (when the first listed client is 0).
extern "C" void LocalLinkQueueToClient(void* user, u16* clients, u16 count, LocalMessage* msg) {
    MsgQueue* q = &lbl_2_bss_69F4;
    while (count-- != 0) {
        if (clients[count] == 0) {
            mpsStream* w = (mpsStream*)q->BeginWrite();
            w->WriteS16(msg->mClient);
            w->WriteS16(msg->mId);
            w->WriteData(msg->mData, msg->mSize);
            q->EndWrite();
            return;
        }
    }
}

extern "C" u32 fn_2_1B598(void* user, int a, int toHost) {
    if (toHost == 0) {
        return lbl_2_bss_69F4.mSize;
    }
    return lbl_2_bss_69B0.mSize;
}

extern "C" u32 fn_2_1B5C0(void* user, u16 client, int toHost) {
    if (client != 0) {
        while (true) {
        }
    }
    if (toHost == 0) {
        return MsgWriterRemaining(&lbl_2_bss_69F4.mWriter);
    }
    return MsgWriterRemaining(&lbl_2_bss_69B0.mWriter);
}
