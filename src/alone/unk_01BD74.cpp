// The local message queue's destructor (alone) and a pair of countdowns.
// Placeholder names.
#include "game/MsgQueue.h"
#include "game/common.h"

MsgQueue::~MsgQueue() {}

// Two countdowns, each with its start value.
struct Countdowns {
    void Clear();
    void Set(s16 a, s16 b);
    void Tick();

    /* 0x0 */ s16 mStartA;
    /* 0x2 */ s16 mA;
    /* 0x4 */ s16 mStartB;
    /* 0x6 */ s16 mB;
};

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
