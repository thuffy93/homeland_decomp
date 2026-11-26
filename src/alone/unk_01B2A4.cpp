// The local link (alone): in one-player play the client and the host talk
// through two message queues (game/MsgQueue.h) instead of a socket. Once
// a frame the host's GameObject receives the queued messages; messages to
// the client are queued the other way. Placeholder names.
// NONMATCHING: draft.
#include "game/MsgQueue.h"
#include "game/main/mpsStream.h"
#include "game/common.h"

extern "C" {
u32 MsgWriterRemaining(MsgWriter* writer);
extern int lbl_2_bss_2C88;    // connected (unk_01B72C.cpp)
extern int lbl_2_bss_2CE8;    // the link state (unk_01B8AC.cpp)
extern MsgQueue lbl_2_bss_69B0; // to the host (unk_01BD74.cpp)
extern MsgQueue lbl_2_bss_69F4; // to the client
}
int GetModeFrameCount();

// Two countdowns (unk_01BD74.cpp).
struct Countdowns {
    /* 0x0 */ s16 mStartA;
    /* 0x2 */ s16 mA;
    /* 0x4 */ s16 mStartB;
    /* 0x6 */ s16 mB;
};
extern "C" Countdowns lbl_2_bss_2CF0; // the receive interval (unk_01B8AC.cpp)

// The message streams (mtNetStreamInputBuffer.cpp).
class mtNetStreamOutputBuffer : public MsgWriter {
public:
    mtNetStreamOutputBuffer(void* buf, u32 size) : MsgWriter(buf, size) {}
    virtual ~mtNetStreamOutputBuffer() {}
};

class mtNetStreamInputBuffer : public MemReader {
public:
    mtNetStreamInputBuffer(void* buf, int size) : MemReader(buf, size) {}
    virtual ~mtNetStreamInputBuffer() {}
};

// A message of the local link (alone GameObject.cpp's LocalMessage).
class LocalMessage {
public:
    LocalMessage();                              // fn_2_1AF7C
    LocalMessage(MemReader* reader, u32 size);   // fn_2_1B0C0: reads one from the queue

    /* 0x000 */ u16 mId;
    /* 0x002 */ u16 mClient;
    /* 0x004 */ u8 unk4[4];
    /* 0x008 */ u8 mData[0x300];
    /* 0x308 */ u32 mSize;
    /* 0x30C */ mtNetStreamOutputBuffer mOut;
    /* 0x31C */ mtNetStreamInputBuffer mIn;
};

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

static LocalLink sLink;
static GameObject sHost;
static LocalMessage sMessage;
static int sLastState;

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
extern "C" void fn_2_1B2F0(LocalLink* link) {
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
extern "C" void fn_2_1B4F8(void* user, u16* clients, u16 count, LocalMessage* msg) {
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
