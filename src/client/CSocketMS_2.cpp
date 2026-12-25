// The world list query (client; CModeStateSelectWorld): connects to the
// master server and asks for the worlds matching a filter (0x2002). The
// reply goes to the caller; a failed connection hands it the empty list.
// Placeholder names.
#include "game/MsConnect.h"
#include "game/CSocket.h"
#include "game/common.h"

extern "C" void* memset(void* dst, int c, u32 n);

// The filter's conditions (MenuWorldFilterStrategy.cpp; laid out as the
// master server's MsWorldSearch).
struct WorldFilter {
    /* 0x00 */ int mRange;
    /* 0x04 */ int mPlayers;
    /* 0x08 */ int mElapsed;
    /* 0x0C */ int mPassword;
    /* 0x10 */ int mPriority;
    /* 0x14 */ int mRegion;
    /* 0x18 */ s16 mWorld;
    /* 0x1A */ char mName[13];
};

// The reply (CModeStateSelectWorld.cpp).
struct WorldList {
    /* 0x0000 */ int mResult;
    /* 0x0004 */ u8 m4[0x1F4C];
};

class WorldListQuery : public MsConnect {
public:
    typedef void (*Callback)(void* ctx, WorldList* list);

    WorldListQuery(SocketBase* socket, ISocketMS* ms);
    void Request(void* ctx, Callback cb, const WorldFilter* filter);
    void Update();
    static void OnConnected(WorldListQuery* self, int result);
    static void OnReply(WorldListQuery* self, void* reply);
    static void OnDisconnect(WorldListQuery* self, int code, u8 lost);
    void Deliver(void* reply);
    void Fail();

    /* 0x90 */ SocketBase* mSocket;
    /* 0x94 */ int mState; // 1 connecting, 2 waiting, 3 lost
    /* 0x98 */ void* mCtx;
    /* 0x9C */ Callback mCallback;
    /* 0xA0 */ WorldFilter mFilter;
};

static WorldList sEmpty;

WorldListQuery::WorldListQuery(SocketBase* socket, ISocketMS* ms) {
    Init(socket, ms);
    mSocket = socket;
    mState = 0;
    mCtx = 0;
    mCallback = 0;
    memset(&sEmpty, 0, sizeof(sEmpty));
    sEmpty.mResult = 1;
}

void WorldListQuery::Request(void* ctx, Callback cb, const WorldFilter* filter) {
    mState = 1;
    mCtx = ctx;
    mCallback = cb;
    mFilter = *filter;
    Start(this, (void (*)(void*, int))OnConnected, 0);
    mKeepWaitFrame = 1;
}

void WorldListQuery::Update() {
    switch (mState) {
    case 1:
        MsConnect::Update();
        break;
    case 2:
        break;
    }
}

void WorldListQuery::OnConnected(WorldListQuery* self, int result) {
    if (result == 0) {
        self->mSocket->SetDisconnectCallback(self, (void*)OnDisconnect);
        ((CSocketMS*)self->mSocket)->SearchWorlds(self, (MsReplyCallback)OnReply, (MsWorldSearch*)&self->mFilter);
        self->mState = 2;
    } else {
        self->Fail();
    }
}

void WorldListQuery::OnReply(WorldListQuery* self, void* reply) {
    self->Deliver(reply);
}

void WorldListQuery::OnDisconnect(WorldListQuery* self, int code, u8 lost) {
    if (lost) {
        self->mState = 3;
    } else {
        self->Fail();
    }
}

void WorldListQuery::Deliver(void* reply) {
    mSocket->CloseWaitFrame();
    mCallback(mCtx, (WorldList*)reply);
    mSocket->OnError(0);
    mState = 0;
}

void WorldListQuery::Fail() {
    mSocket->CloseWaitFrame();
    mCallback(mCtx, &sEmpty);
    mState = 0;
}
