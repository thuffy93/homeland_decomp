// The network connect sequence (alone; see src/shared/net/NetConnectTask.cpp
// for client and server): only the look-up, through the local link or the
// other alone connection, then the caller's callback. Names are
// placeholders.
#include "types.h"
#include "game/common.h"
#include "game/NetConnectTask.h"
#include "game/TaskManager.h"

#define HANG() while (true) {}

// (As in src/shared/net/NetConnectTask.cpp; unused in alone, but its
// question text and position are still built.)
struct MenuPoint {
    MenuPoint(u16 ax, u16 ay) {
        x = ax;
        y = ay;
    }
    u16 x, y;
};

typedef void (*FindCallback)(NetConnectTask* task, int result);

extern "C" {
void ClearScreenLayer(int i);
void AloneNetStart(NetConnectTask* task, FindCallback callback, int arg); // (CNetStartupTask.cpp)
void AloneHostNetStart(NetConnectTask* task, FindCallback callback, int arg);
extern const char* gMsgAskConnectNetwork; // the connect question
}

static NetConnectTask* sTask;
static const char* sQuestion[1] = {gMsgAskConnectNetwork};
static MenuPoint sQuestionPos(100, 200);

void Connect(NetConnectTask* task);
void OnFound(NetConnectTask* task, int result);
void Finish(NetConnectTask* task, bool ok);
void SetTaskStates(int state);

NetConnectTask::NetConnectTask() {}

void NetConnectTask::Start(void* ctx, Callback callback, int a, int b) {
    sTask = this;
    mCtx = ctx;
    mCallback = callback;
    mHostLink = a;
    mLookUpOnly = b;
    ClearScreenLayer(0);
    mState = 5;
}

void NetConnectTask::Update() {
    switch (mState) {
    case 5:
        if (mHostLink == 0) {
            AloneNetStart(this, OnFound, 0);
        } else {
            AloneHostNetStart(this, OnFound, 0);
        }
        SetTaskStates(1);
        mState = 6;
        break;
    case 6:
        break;
    case 7:
        Connect(this);
        break;
    case 8: // (the master-server log-on in client and server)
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
