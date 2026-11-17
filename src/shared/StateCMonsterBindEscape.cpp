// A monster breaking out of a bind: moved to a point, facing it (alone and
// client).
#include "game/StateCMonster.h"

class StateCMonsterBindEscape : public ActionStateCMonster {
public:
    StateCMonsterBindEscape(CMonster* owner, const Vec2* to);
    virtual void Update(CMonster* owner);
    virtual int GetId();
};

StateCMonsterBindEscape::StateCMonsterBindEscape(CMonster* owner, const Vec2* to) {
    f32 angle;
    fn_800087E0(&angle, &owner->mPos, to);
    owner->mMover.Start(owner, to, &angle, 1, 0, 0, 1.0f);
}

void StateCMonsterBindEscape::Update(CMonster* owner) {}

int StateCMonsterBindEscape::GetId() {
    return 4;
}
