// The local link's state (alone; game/LocalLink.h). Placeholder names.
#include "game/LocalLink.h"
#include "game/common.h"

extern "C" {
int gLocalClientUp;
int gLocalSessionState;
int gLocalSessionKeepAlive;
Countdowns gLocalLinkCountdowns;
}

// Opens the link: empties the host's queue and resets the state.
extern "C" void OpenLocalLink() {
    gLocalToHostQueue.Reset();
    gLocalClientUp = 0;
    gLocalSessionState = 0;
    gLocalSessionKeepAlive = 0;
    gLocalLinkCountdowns.Set(0, 0);
}

extern "C" void CloseLocalLink() {
    gLocalClientUp = 0;
    gLocalSessionState = 0;
}

// A frame of the host's receive interval.
extern "C" void TickLocalLinkReceive() {
    gLocalLinkCountdowns.Tick();
}
