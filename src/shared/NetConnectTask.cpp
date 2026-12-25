// The network connect sequence (client and server "ManualMsgSender.cpp",
// the splitter's unit name): asks whether to connect, asks for the
// connection password when the saved settings need one, looks for the
// connection (retrying the password on error 15), then logs on to the
// master server, and reports the outcome through the caller's callback.
// The two modules differ only in the master-server socket, the task states
// they switch and the look-up's argument. Names are placeholders.
#include "types.h"
#include "game/common.h"
#include "game/NetConnectTask.h"
#include "game/TaskManager.h"
#ifdef MODULE_SERVER
#include "game/SSocketMS.h"
#else
#include "game/CSocket.h"
#endif

#define HANG() while (true) {}

#ifdef MODULE_SERVER
extern SSocketMS gSSocketMS; // the master-server socket
#define NET_SOCKET gSSocketMS
#define TASK_DRAW_STATE 5
#define TASK_PROCESS_STATE 6
#define PasswordInit ConstructPasswordInput
#define PasswordUpdate UpdatePasswordInput
#define PasswordAsk StartPasswordInput
#define PasswordRetry RetryPasswordInput
#define FindConnection ServerNetStart
#else
extern CSocketMS gCSocketMS; // the master-server socket
#define NET_SOCKET gCSocketMS
#define TASK_DRAW_STATE 0x11
#define TASK_PROCESS_STATE 0x10
#define PasswordInit ConstructPasswordInput
#define PasswordUpdate UpdatePasswordInput
#define PasswordAsk StartPasswordInput
#define PasswordRetry RetryPasswordInput
#define FindConnection ClientNetStart
#endif

// (RelMenu.h's Frame clashes with the socket headers' one.)
struct MenuPoint {
    MenuPoint(u16 ax, u16 ay) {
        x = ax;
        y = ay;
    }
    u16 x, y;
};
class MenuStack;
typedef int (*MenuYesNoCallback)(void* user, int result);
class MenuYesNo {
public:
    MenuYesNo(const MenuPoint& pos, void* user, MenuStack* stack, MenuYesNoCallback callback, int a,
              const char** texts, u8 b, u8 c);
    u8 _0[0x38];
};

typedef void (*PasswordCallback)(void* user, int ok, const char* text);
typedef void (*FindCallback)(NetConnectTask* task, int result);

// The saved network settings (main.dol).
struct NetSettings {
    void ClearPassword();
    bool NeedsPassword();
    void SetPassword(const char* text);
};

extern "C" {
void* PasswordInit(void* in);
void PasswordUpdate(void* in);
void PasswordAsk(void* in, void* user, PasswordCallback callback);
void PasswordRetry(void* in, void* user, PasswordCallback callback);
void FindConnection(NetConnectTask* task, FindCallback callback, int arg);
void* __nw__4MenuFUl(u32 size);
MenuStack* MenuStackForPlayer(int player);
void QueueSound(int sound, int volume, int pan, int a, int b, int c);
void AddLoadingProgress(int n);
void ClearScreenLayer(int i);
extern NetSettings gNetSettings;
extern s8 gRepeatingWorld;   // a repeating world restarts
extern u8 gDirectIp;
extern int gLoadingDone;
extern const char* gMsgAskConnectNetwork; // the connect question
}

// Its question box (allocated from the menu heap).
class ConnectQuestion : public MenuYesNo {
public:
    ConnectQuestion(const MenuPoint& pos, void* user, MenuStack* stack, MenuYesNoCallback callback, int a,
                    const char** texts, u8 b, u8 c)
        : MenuYesNo(pos, user, stack, callback, a, texts, b, c) {}
    static void* operator new(u32 size) { return __nw__4MenuFUl(size); }
};

static NetConnectTask* sTask;
static const char* sQuestion[1] = {gMsgAskConnectNetwork};
static MenuPoint sQuestionPos(100, 200);

void Ask(NetConnectTask* task);
void CheckPassword(NetConnectTask* task);
void Connect(NetConnectTask* task);
void OnPassword(void* user, int ok, const char* text);
void OnFound(NetConnectTask* task, int result);
void Finish(NetConnectTask* task, bool ok);
void SetTaskStates(int state);

NetConnectTask::NetConnectTask() {
    PasswordInit(mPassword);
    mConnect.Init(&NET_SOCKET, &NET_SOCKET);
}

void NetConnectTask::Start(void* ctx, Callback callback, int a, int b) {
    sTask = this;
    mCtx = ctx;
    mCallback = callback;
    mHostLink = a;
    mLookUpOnly = b;
    ClearScreenLayer(0);
    mState = 0;
    mRetry = 0;
    if (gRepeatingWorld) {
        mState = 5;
    }
}

void NetConnectTask::Update() {
    switch (mState) {
    case 0:
        Ask(this);
        break;
    case 1:
        break;
    case 2:
        CheckPassword(this);
        break;
    case 3:
        SetTaskStates(2);
        ClearScreenLayer(0);
        if (sTask->mRetry) {
            PasswordRetry(mPassword, this, OnPassword);
        } else {
            PasswordAsk(mPassword, this, OnPassword);
        }
        mState = 4;
        break;
    case 4:
        PasswordUpdate(mPassword);
        break;
    case 5:
#ifdef MODULE_SERVER
        FindConnection(this, OnFound, mLookUpOnly);
#else
        FindConnection(this, OnFound, 0);
#endif
        SetTaskStates(1);
        mState = 6;
        break;
    case 6:
        break;
    case 7:
        Connect(this);
        break;
    case 8:
        mConnect.Update();
        break;
    }
}

int OnAnswer(void* user, int answer);

void Ask(NetConnectTask* task) {
    MenuStack* stack = MenuStackForPlayer(0);
    QueueSound(0x14, 100, 0x40, 0, 0, 0);
    new ConnectQuestion(sQuestionPos, task, stack, OnAnswer, 1, sQuestion, 1, 0);
    task->mState = 1;
}

int OnAnswer(void* user, int answer) {
    if (answer == 1) {
        sTask->mState = 2;
    } else {
        Finish(sTask, 0);
    }
    return 1;
}

void CheckPassword(NetConnectTask* task) {
    gNetSettings.ClearPassword();
    if (gNetSettings.NeedsPassword()) {
        sTask->mState = 3;
    } else {
        sTask->mState = 5;
    }
}

void OnPassword(void* user, int ok, const char* text) {
    if ((u8)ok) {
        gNetSettings.SetPassword(text);
        sTask->mRetry = 1;
        sTask->mState = 5;
    } else {
        sTask->mState = 0;
    }
}

void OnFound(NetConnectTask* task, int result) {
    if (sTask->mRetry) {
        switch (result) {
        case 15:
            sTask->mState = 3;
            gLoadingDone = 0;
            return;
        }
    }
    if (result == 0) {
        if (sTask->mLookUpOnly) {
            Finish(sTask, 1);
        } else if ((int)gDirectIp == 0) {
            sTask->mState = 7;
        } else {
            Finish(sTask, 1);
        }
    } else {
        Finish(sTask, 0);
    }
}

void OnConnected(void* ctx, int result);

void Connect(NetConnectTask* task) {
    task->mConnect.Start(task, OnConnected, 1);
    task->mState = 8;
}

void OnConnected(void* ctx, int result) {
    if (result == 0) {
        AddLoadingProgress(1);
        Finish(sTask, 1);
    } else {
        Finish(sTask, 0);
    }
}

void Finish(NetConnectTask* task, bool ok) {
    task->mCallback(task->mCtx, ok);
    task->mCallback = 0;
    task->mCtx = 0;
}

void SetTaskStates(int state) {
    gTaskDrawManager.SetState(TASK_DRAW_STATE, state);
    gTaskProcessManager.SetState(TASK_PROCESS_STATE, state);
}
