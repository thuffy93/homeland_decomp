// MotionStateCCActionWithMsg: an action motion that shows a message in the
// creature's speech balloon when it starts (alone and client).
#include "game/StateCC.h"

MotionStateCCActionWithMsg::MotionStateCCActionWithMsg(const ActionTargetList* targets, const ActionParam* param,
                                                       int motion, int mode, const void* message)
    : MotionStateCCAction(targets, param, motion, mode) {
    mMessage = message;
}

void MotionStateCCActionWithMsg::Update(CCreature* owner) {
    if (mPlayer.mTick == 0) {
        const void* message = mMessage;
        if (message) {
            owner->GetBalloon()->Set(message);
        }
    }
    MotionStateCCMES::Update(owner);
}

int MotionStateCCActionWithMsg::GetId() {
    return 0x19;
}
