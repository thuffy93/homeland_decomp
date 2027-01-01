// The local player breaks out of a bind: it is moved to a point, facing it,
// and returns to normal once the move ends (alone and client).
#include "game/StateCCP.h"

class StateCCPBindEscape : public ActionStateCCP {
public:
    StateCCPBindEscape(CControllablePlayer* owner, const Vec2* to);
    virtual void Update(CControllablePlayer* owner);
    virtual int GetId();
};

StateCCPBindEscape::StateCCPBindEscape(CControllablePlayer* owner, const Vec2* to) {
    f32 angle;
    fn_800087E0(&angle, &owner->mPos, to);
    owner->mMover.Start(owner, to, &angle, 1, 1, 0, 1.0f);
}

void StateCCPBindEscape::Update(CControllablePlayer* owner) {
    if (!owner->mMover.mActive) {
        owner->ReturnToNormal();
    }
}

int StateCCPBindEscape::GetId() {
    return 3;
}
