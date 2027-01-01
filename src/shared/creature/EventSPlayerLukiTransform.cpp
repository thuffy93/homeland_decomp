// Luki's transformation (server and alone; RTTI "EventSPlayerLukiTransform"):
// a creature memo event that resets the player's low-HP warning when it
// fires (queued by SPlayer::WarnLowHp, SPlayer.cpp).
#include "types.h"
#include "game/SCreature.h"
#include "game/StateS.h"

class EventSPlayerLukiTransform : public EventSCreature {
public:
    EventSPlayerLukiTransform() {}
    virtual void V10(SCreature* c);
};

void EventSPlayerLukiTransform::V10(SCreature* c) {
    WorldKeyB(c)->ResetLowHp();
}
