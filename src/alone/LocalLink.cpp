// The local link (alone): in one-player play the client and the host talk
// through two message queues (game/MsgQueue.h) instead of a socket. Once
// a frame the host's GameObject receives the queued messages; messages to
// the client are queued the other way. Placeholder names.
#include "game/LocalLink.h"
#include "game/main/mpsStream.h"
#include "game/common.h"

u32 MsgWriterRemaining(MsgWriter* writer);
extern "C" {
extern int gLocalHostUp;    // connected (below)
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
#define sLink gLocalLink
#define sMessage gLocalHostMessage
LocalLink sLink;
static GameObject sHost;
LocalMessage sMessage;
static int sLastState;
extern "C" {
int gLocalHostUp __attribute__((aligned(8))); // the host is connected (8-aligned in the original's .bss)
}

extern "C" {
int LocalLinkHostStart(LocalLink* link) {
    gLocalHostUp = 1;
    return 0;
}

int LocalLinkHostStartBlocking(LocalLink* link) {
    gLocalHostUp = 1;
    return 0;
}

void LocalLinkHostStop(LocalLink* link) {
    gLocalHostUp = 0;
}

int LocalLinkHostPoll(LocalLink* link) {
    return 0;
}

static int sFrame = -1;

// Once a frame: the host receives the queued messages and follows the
// link's state.
void UpdateLocalLink(LocalLink* link) {
    int frame = GetModeFrameCount();
    if (sFrame == frame) {
        return;
    }
    sFrame = frame;
    Countdowns* c = &gLocalLinkCountdowns;
    if (c->mHostDelay <= 0) {
        MsgQueue* q = &gLocalToHostQueue;
        MemReader* reader;
        u32 size;
        while (q->BeginRead(&reader, &size)) {
            LocalMessage msg(reader, size);
            sHost.OnReceive(&msg);
            q->EndRead();
        }
        c->mHostDelay = gLocalLinkCountdowns.mStartA;
    }
    int state = gLocalSessionState;
    if (state == 1) {
        sHost.Unk1C(0);
        gLocalSessionState = 2;
    } else if (sLastState == 2 && state == 0) {
        sHost.Unk20(0);
        gLocalToClientQueue.Reset();
    }
    sLastState = state;
    sHost.Unk10();
}

// Queues a message to the client (when the first listed client is 0).
void LocalLinkQueueToClient(void* user, u16* clients, u16 count, LocalMessage* msg) {
    MsgQueue* q = &gLocalToClientQueue;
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

u32 LocalLinkBufferSize(void* user, int a, int toHost) {
    if (toHost == 0) {
        return gLocalToClientQueue.mSize;
    }
    return gLocalToHostQueue.mSize;
}

u32 LocalLinkBufferRoom(void* user, u16 client, int toHost) {
    if (client != 0) {
        while (true) {
        }
    }
    if (toHost == 0) {
        return MsgWriterRemaining(&gLocalToClientQueue.mWriter);
    }
    return MsgWriterRemaining(&gLocalToHostQueue.mWriter);
}
}
