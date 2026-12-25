// WorldWithdrawer (server WorldWithdrawer; see game/WorldWithdrawer.h): the
// counterpart of SSocketMS_3.cpp's WorldPublisher. Placeholder names.
#include "types.h"
#include "game/WorldWithdrawer.h"

extern "C" {
int MasterResultToNetError(int result); // result code -> error code
}

WorldWithdrawer::WorldWithdrawer(SSocketMS* socket, ISocketMS* ms) {
    mSession.Init(socket, ms);
    mSocket = socket;
    mState = 0;
    mCtx = 0;
    mCb = 0;
}

void WorldWithdrawer::Withdraw(void* ctx, void (*cb)(void*, int), int arg) {
    mState = 1;
    mCtx = ctx;
    mCb = cb;
    mArg = arg;
    mSession.StartNoAnnounce(this, (void (*)(void*, int))OnSessionReady, 0);
    mSession.mKeepWaitFrame = 1;
}

void WorldWithdrawer::Update() {
    switch (mState) {
    case 1:
        mSession.Update();
        break;
    case 2:
        break;
    }
}

void WorldWithdrawer::OnSessionReady(WorldWithdrawer* self, int result) {
    if (result == 0) {
        self->mSocket->SetDisconnectCallback(self, (void*)OnDisconnected);
        self->mSocket->Request2005(self, (MsResultCallback)OnWithdrawn, self->mArg);
        self->mState = 2;
    } else {
        self->OnFailed();
    }
}

void WorldWithdrawer::OnWithdrawn(WorldWithdrawer* self, int result) {
    if (result == 0) {
        self->OnDone();
    } else {
        self->mSocket->OnError(MasterResultToNetError(result));
    }
}

void WorldWithdrawer::OnDisconnected(WorldWithdrawer* self, int code, u8 flag) {
    if (flag) {
        self->mState = 3;
    } else {
        self->OnFailed();
    }
}

void WorldWithdrawer::OnDone() {
    mSocket->CloseWaitFrame();
    mCb(mCtx, 0);
    mSocket->OnError(0);
    mState = 0;
}

void WorldWithdrawer::OnFailed() {
    mSocket->CloseWaitFrame();
    mCb(mCtx, 1);
    mState = 0;
}
