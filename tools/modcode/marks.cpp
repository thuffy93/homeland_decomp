// Added to alone.rel and server.rel by tools/marks.py: marks 5 to 31 of a player, for mods.
// Player.participate(N) and isParticipate(N) keep marks 0 to 4 for the story, one bit each in
// SAccountPlayer::mActiveFlags, which is saved with the player's state in that world. The
// original stops at other numbers, and for companions, who are in the lists of players too.
#include "types.h"
#include "game/SCreature.h"

int Host13EA78(int mark);
int Host13EAB4(int mark);
SCreature* CurrentWorld13C();

static inline SAccountPlayer* Account() {
    SCreature* c = CurrentWorld13C();
    return c->mType == 0x8011 ? (SAccountPlayer*)c : NULL;
}

extern "C" int MarkPlayer(int mark) {
    if (mark < 5 || mark > 31) {
        return Host13EA78(mark);
    }
    SAccountPlayer* p = Account();
    if (p) {
        p->mActiveFlags |= 1 << mark;
    }
    return 0;
}

// A companion has every mark, as nothing should wait for one.
extern "C" int IsPlayerMarked(int mark) {
    if (mark < 5 || mark > 31) {
        return Host13EAB4(mark);
    }
    SAccountPlayer* p = Account();
    return !p || (p->mActiveFlags & (1 << mark)) ? 1 : 0;
}
