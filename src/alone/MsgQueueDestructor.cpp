// The local message queue's destructor (alone) and a pair of countdowns.
// Placeholder names.
#include "game/LocalLink.h"
#include "game/common.h"

MsgQueue::~MsgQueue() {}

void Countdowns::Clear() {
    mStartA = 0;
    mA = 0;
    mStartB = 0;
    mB = 0;
}

void Countdowns::Set(s16 a, s16 b) {
    mStartA = a;
    mA = a;
    mStartB = b;
    mB = b;
}

void Countdowns::Tick() {
    if (mA > 0) {
        mA--;
    }
    if (mB > 0) {
        mB--;
    }
}
