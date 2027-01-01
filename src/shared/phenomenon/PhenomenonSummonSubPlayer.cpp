// Placeholder names.
#include "game/Phenomenon.h"

PhenomenonSummonSubPlayer::PhenomenonSummonSubPlayer(int item) : Phenomenon(0x5A, 0x21), mItem(item) {}

void PhenomenonSummonSubPlayer::Apply(PhenomenonResult* out) {
    Phenomenon::Apply(out);
    int kind;
    switch (mItem) {
    case 0x84:
        kind = 0x21;
        break;
    case 0x85:
        kind = 0x22;
        break;
    case 0x86:
        kind = 0x24;
        break;
    case 0x87:
        kind = 0x25;
        break;
    case 0x88:
        kind = 0x23;
        break;
    case 0x89:
        kind = 0x26;
        break;
    default:
        HANG();
    }
    SAccountPlayer* owner = ToAccountPlayer(mSource);
    if (SummonSubPlayer(kind, owner)) {
        out->mSuccess = 1;
    } else {
        out->mSuccess = 0;
    }
}

PHENOMENON_DEFINE_CG(PhenomenonSummonSubPlayer, 0x35)
