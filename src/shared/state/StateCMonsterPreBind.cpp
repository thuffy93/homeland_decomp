// A monster about to be bound (alone and client).
#include "game/StateCMonster.h"

class StateCMonsterPreBind : public ActionStateCMonster {
public:
    virtual void Update(CMonster* owner);
    virtual int GetId();
};

void StateCMonsterPreBind::Update(CMonster* owner) {}

int StateCMonsterPreBind::GetId() {
    return 2;
}
