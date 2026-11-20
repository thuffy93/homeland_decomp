// Not moving: entering or updating only restarts the creature's action.
// Placeholder names.
#include "game/SCreature.h"

class MoveAlgorithmNull : public MoveAlgorithm {
public:
    virtual void Enter();
    virtual void Update();
    virtual int V14();
};

void MoveAlgorithmNull::Enter() {
    mOwner->StartAction();
}

void MoveAlgorithmNull::Update() {
    mOwner->StartAction();
}

int MoveAlgorithmNull::V14() {
    return 0;
}
