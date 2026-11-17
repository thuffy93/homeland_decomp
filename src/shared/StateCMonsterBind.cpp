// A bound monster (alone and client).
#include "game/StateCMonster.h"

class StateCMonsterBind : public ActionStateCMonster {
public:
    virtual void Update(CMonster* owner);
    virtual void Enter(CMonster* owner);
    virtual void Exit(CMonster* owner);
    virtual int GetId();
};

void StateCMonsterBind::Enter(CMonster* owner) {
    if (owner->mModel) {
        owner->SetModelFlag(0);
    }
}

void StateCMonsterBind::Update(CMonster* owner) {}

void StateCMonsterBind::Exit(CMonster* owner) {}

int StateCMonsterBind::GetId() {
    return 3;
}
