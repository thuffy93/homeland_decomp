// The god system's screen lookup (server): the current screen if it has
// the given id. Names are placeholders.
#include "types.h"
#include "game/common.h"
#include "game/SCreature.h"
#include "game/GodState.h"

GodState* GodStateHandler::Find(int id) {
    GodState* s = (GodState*)Get();
    if (s != 0 && id == s->GetId()) {
        return s;
    }
    return 0;
}
