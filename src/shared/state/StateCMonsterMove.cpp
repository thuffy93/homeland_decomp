// A monster moving (alone and client). The movement itself is driven by
// the host's 0x188 messages through the creature's mover.
#include "game/StateCMonster.h"

class StateCMonsterMove : public ActionStateCMonster {
public:
    virtual void Update(CMonster* owner);
    virtual int GetId();
};

void StateCMonsterMove::Update(CMonster* owner) {}

int StateCMonsterMove::GetId() {
    return 1;
}
