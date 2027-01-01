// A player waiting for its turn. Placeholder names.
#include "game/StateS.h"

void StateSPlayerWaitTurn::Enter(SCreature* owner) {
    SPlayer* player = ToPlayer(owner);
    player->mWaitingTurn = 1;
}

void StateSPlayerWaitTurn::Exit(SCreature* owner) {}

void StateSPlayerWaitTurn::Update(SCreature* owner) {
    SPlayer* player = ToPlayer(owner);
    if (!player->IsTurnWaitDone()) {
        player->mWaitingTurn = 0;
        player->EndTurnWait();
    }
}

int StateSPlayerWaitTurn::GetId() {
    return 0xB;
}
