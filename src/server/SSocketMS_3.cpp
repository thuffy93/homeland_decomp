// WorldPublisher (placeholder name): registers the host's world with the
// master server. Protocol notes: docs/game/network.md.
#include "types.h"
#include "game/SSocketMS.h"

extern "C" {
int MasterResultToNetError(int result);                     // result code -> error code
char* __copy(char* dst, const char* src, u32 n); // strncpy
}

WorldPublisher::WorldPublisher(SSocketMS* socket, ISocketMS* ms) {
    mSession.Init(socket, ms);
    mSocket = socket;
    mState = 0;
    mCtx = 0;
    mCb = 0;
}

void WorldPublisher::Publish(void* ctx, void (*cb)(void*, int), const MsWorldRecord* world, int resumed) {
    mState = 1;
    mCtx = ctx;
    mCb = cb;
    mWorld.location = world->location;
    __copy(mWorld.password, world->password, sizeof(mWorld.password));
    __copy(mWorld.comment, world->comment, sizeof(mWorld.comment));
    mWorld.startDelay = world->startDelay;
    mWorld.repeat = world->repeat;
    mResumed = resumed;
    mSession.Start(this, (void (*)(void*, int))OnSessionReady, 0);
    mSession.mKeepWaitFrame = 1;
}

void WorldPublisher::Update() {
    switch (mState) {
    case 1:
        mSession.Update();
        break;
    case 2:
        break;
    }
}

void WorldPublisher::OnSessionReady(WorldPublisher* self, int result) {
    if (result == 0) {
        self->mSocket->SetDisconnectCallback(self, (void*)OnDisconnected);
        self->mSocket->RegisterWorld(self, (MsResultCallback)OnRegistered, &self->mWorld, self->mResumed);
        self->mState = 2;
    } else {
        self->OnFailed();
    }
}

void WorldPublisher::OnRegistered(WorldPublisher* self, int result) {
    if (result == 0) {
        self->OnPublished();
    } else {
        self->mSocket->OnError(MasterResultToNetError(result));
    }
}

void WorldPublisher::OnDisconnected(WorldPublisher* self, int code, u8 flag) {
    if (flag) {
        self->mState = 3;
    } else {
        self->OnFailed();
    }
}

void WorldPublisher::OnPublished() {
    mSocket->CloseWaitFrame();
    mSocket->ClearDisconnectCallback();
    mCb(mCtx, 0);
    mState = 0;
}

void WorldPublisher::OnFailed() {
    mSocket->CloseWaitFrame();
    mCb(mCtx, 1);
    mState = 0;
}
