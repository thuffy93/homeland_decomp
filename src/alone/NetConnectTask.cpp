// The network connect sequence (alone; see src/shared/NetConnectTask.cpp
// for client and server): only the look-up, through the local link or the
// other alone connection, then the caller's callback. Names are
// placeholders.
// NONMATCHING: draft.
#include "types.h"
#include "game/common.h"
#include "game/NetConnectTask.h"
#include "game/TaskManager.h"

#define HANG() while (true) {}

typedef void (*FindCallback)(NetConnectTask* task, int result);

extern "C" {
void fn_800309F4(int i);
void AloneNetStart(NetConnectTask* task, FindCallback callback, int arg); // (CNetStartupTask.cpp)
void fn_2_A0E88(NetConnectTask* task, FindCallback callback, int arg);
}

static NetConnectTask* sTask;
static u32 sUnused[2];

void Connect(NetConnectTask* task);
void OnFound(NetConnectTask* task, int result);
void Finish(NetConnectTask* task, bool ok);
void SetTaskStates(int state);

NetConnectTask::NetConnectTask() {}

void NetConnectTask::Start(void* ctx, Callback callback, int a, int b) {
    sTask = this;
    mCtx = ctx;
    mCallback = callback;
    mC = a;
    m10 = b;
    fn_800309F4(0);
    mState = 5;
}

void NetConnectTask::Update() {
    switch (mState) {
    case 5:
        if (mC == 0) {
            AloneNetStart(this, OnFound, 0);
        } else {
            fn_2_A0E88(this, OnFound, 0);
        }
        SetTaskStates(1);
        mState = 6;
        break;
    case 6:
        break;
    case 7:
        Connect(this);
        break;
    }
}

void OnFound(NetConnectTask* task, int result) {
    if (result != 0) {
        HANG();
    }
    Finish(sTask, 1);
}

// (No master server in alone.)
void Connect(NetConnectTask* task) {
    HANG();
}

void Finish(NetConnectTask* task, bool ok) {
    task->mCallback(task->mCtx, ok);
    task->mCallback = 0;
    task->mCtx = 0;
}

void SetTaskStates(int state) {
    gTaskDrawManager.SetState(0x15, state);
    gTaskProcessManager.SetState(0x10, state);
}
