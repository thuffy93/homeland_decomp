// A technique that does nothing: the clients are only told it was used.
// Placeholder names.
#include "game/STechnique.h"

STECHNIQUE_CLASS_E(STechniqueFeatInvalid);

STechniqueFeatInvalid::STechniqueFeatInvalid(const TechniqueParam& param) : STechnique(param) {}

void STechniqueFeatInvalid::Execute(SCreature* owner, s16* time) {
    TechniqueMsg msg;
    Send(owner, &msg);
    *time = 0x3C;
}
