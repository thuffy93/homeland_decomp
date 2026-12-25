// The network error watch (client NetErrorWatch, server NetErrorWatch; CNetStartupTask uses it): polls for a
// network error, tells its owner (1), then shows the error's message once
// the pad is free and tells the owner again (0) when it is closed.
// Placeholder names.
#include "types.h"
#ifdef MODULE_SERVER
#include "server/NetErrorWatch.h"
#endif
#include "game/common.h"

extern "C" {
int CheckDiscCardCable();                   // the current network error (0: none)
int ErrorCodeMessage(int code);           // an error's message
void CloseKtieEditor();
void CloseMessageBox(int a, int b);
u8 AreDiscReadsDone();                  // the pad is free (main.dol)
void ShowConfirmMessageBox(int message, int buttons, void* arg, void (*onClose)(void*)); // a message box
extern int gMessageBoxPriority;
extern s8 gMessageBoxShown;
extern int gMemoryCardOp;
}

typedef void (*NetErrorCallback)(void* ctx, int raised);

struct NetLinkTask {
    NetLinkTask();

    /* 0x0 */ int mState; // 0 off, 1 watching, 2 raised, 3 shown
    /* 0x4 */ void* mContext;
    /* 0x8 */ NetErrorCallback mCallback;
    /* 0xC */ int mError;
};

extern "C" {
void NetErrorWatchStop(NetLinkTask* w);
void NetErrorWatchPoll(NetLinkTask* w);
void NetErrorWatchShow(NetLinkTask* w);
void NetErrorWatchOnClosed(void* arg);
}

NetLinkTask::NetLinkTask() {
    NetErrorWatchStop(this);
}

extern "C" void NetErrorWatchStop(NetLinkTask* w) {
    w->mState = 0;
    w->mContext = 0;
    w->mCallback = 0;
    w->mError = 0;
}

extern "C" void NetErrorWatchStart(NetLinkTask* w, void* ctx, NetErrorCallback callback) {
    NetErrorWatchStop(w);
    w->mContext = ctx;
    w->mCallback = callback;
    w->mState = 1;
}

extern "C" void NetErrorWatchUpdate(NetLinkTask* w) {
    int state;
    do {
        state = w->mState;
        switch (state) {
        case 1:
            NetErrorWatchPoll(w);
            break;
        case 2:
            NetErrorWatchShow(w);
            break;
        }
    } while (w->mState != state);
}

#ifdef MODULE_SERVER
// Whether the error is being shown (server).
extern "C" int NetLinkShowingError(NetLinkTask* w) {
    switch (w->mState) {
    case 2:
    case 3:
        return 1;
    }
    return 0;
}
#endif

extern "C" void NetErrorWatchPoll(NetLinkTask* w) {
    w->mError = CheckDiscCardCable();
    if (w->mError) {
#ifndef MODULE_SERVER
        CloseKtieEditor();
#endif
        u8 close = 0;
        if (gMessageBoxPriority == 3 && gMessageBoxShown) {
            close = 1;
        }
        if (close) {
            CloseMessageBox(3, 0);
        }
        if (w->mCallback) {
            w->mCallback(w->mContext, 1);
        }
        w->mState = 2;
    }
}

extern "C" void NetErrorWatchShow(NetLinkTask* w) {
    if (gMemoryCardOp == 0 && AreDiscReadsDone()) {
        ShowConfirmMessageBox(ErrorCodeMessage(w->mError), 3, w, NetErrorWatchOnClosed);
        w->mState = 3;
    }
}

extern "C" void NetErrorWatchOnClosed(void* arg) {
    NetLinkTask* w = (NetLinkTask*)arg;
    if (w->mCallback) {
        w->mCallback(w->mContext, 0);
    }
    NetErrorWatchStop(w);
}
