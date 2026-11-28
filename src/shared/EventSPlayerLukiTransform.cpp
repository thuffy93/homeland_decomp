// Luki's transformation (server and alone; RTTI "EventSPlayerLukiTransform"):
// a creature memo event that resets the player's low-HP warning when it
// fires (queued by SPlayer::WarnLowHp, SPlayer.cpp).
#include "types.h"
#include "game/SCreature.h"
#include "game/StateS.h"

extern "C" void* fn_80017DDC(u32 size, void* buf, u32 cap); // placement allocation with a size check (main.dol)

// A timed event of a creature (its memo pool; RTTI "EventSCreature").
class EventSCreature {
public:
    static void* operator new(u32 size, void* buf, u32 cap) { return fn_80017DDC(size, buf, cap); }
    virtual ~EventSCreature() {}
    virtual void V0C(); // (its key function: the vtable is SPlayer's, not emitted here)
    virtual void V10(SCreature* c) = 0;
};

class EventSPlayerLukiTransform : public EventSCreature {
public:
    EventSPlayerLukiTransform() {}
    virtual void V10(SCreature* c);
};

void EventSPlayerLukiTransform::V10(SCreature* c) {
    WorldKeyB(c)->ResetLowHp();
}
