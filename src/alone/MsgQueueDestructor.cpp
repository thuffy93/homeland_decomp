// The local message queue's destructor (alone) and a pair of countdowns.
// Placeholder names.
#include "game/LocalLink.h"
#include "game/common.h"

MsgQueue::~MsgQueue() {}

void Countdowns::Clear() {
    mStartA = 0;
    mHostDelay = 0;
    mStartB = 0;
    mClientDelay = 0;
}

void Countdowns::Set(s16 a, s16 b) {
    mStartA = a;
    mHostDelay = a;
    mStartB = b;
    mClientDelay = b;
}

void Countdowns::Tick() {
    if (mHostDelay > 0) {
        mHostDelay--;
    }
    if (mClientDelay > 0) {
        mClientDelay--;
    }
}
