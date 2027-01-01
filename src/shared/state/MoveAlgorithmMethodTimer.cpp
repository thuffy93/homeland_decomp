// Calls one of the creature's script methods ("behave" by default) every
// interval. Placeholder names.
#include "game/SCreature.h"
extern "C" {
char* strcpy(char* dst, const char* src);
u32 strlen(const char* s);
}

// A script value (as in RandomScript145948.cpp).
struct ScriptValue {
    ScriptValue() {}
    int mRaw;
};

class MoveAlgorithmMethodTimer : public MoveAlgorithm {
public:
    MoveAlgorithmMethodTimer(SCreature* owner, int interval, const char* method);
    virtual void Enter();
    virtual void Exit();
    virtual void Update();
    virtual int V14();

    /* 0x18 */ int mInterval;
    /* 0x1C */ int mTimer;
    /* 0x20 */ char mMethod[0x40];
};

MoveAlgorithmMethodTimer::MoveAlgorithmMethodTimer(SCreature* owner, int interval, const char* method)
    : MoveAlgorithm(owner) {
    mInterval = interval;
    if (method == 0 || method[0] == 0) {
        strcpy(mMethod, "behave");
    } else {
        if (strlen(method) >= 0x40) {
            HANG();
        }
        strcpy(mMethod, method);
    }
}

void MoveAlgorithmMethodTimer::Enter() {
    mTimer = mInterval;
}

void MoveAlgorithmMethodTimer::Exit() {
}

void MoveAlgorithmMethodTimer::Update() {
    mTimer -= mOwner->mZone->mFrames;
    if (mTimer <= 0) {
        mOwner->CallMethod(mMethod, 0, 0);
        mTimer = mInterval;
    }
}

int MoveAlgorithmMethodTimer::V14() {
    return 0xE;
}
