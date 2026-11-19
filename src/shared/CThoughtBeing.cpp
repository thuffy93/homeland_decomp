// A creature that notices the players (alone and client): it tells the
// server when either player comes within reach, and waits five frames
// after one leaves before reporting it again. Names are placeholders.
// NONMATCHING: VDC (99.8%: the two IDs sent to the server swap registers).
#include "game/CCreature.h"
#include "game/NetMsg.h"

f32 ReachDistance(CCreature* a, CCreature* b);
extern CCreature* gLocalPlayer;
extern CCreature* gSubPlayer; // the second local player (placeholder)

// An NPC's appearance (AppearanceCNpc.cpp); opaque here, since the
// Appearance declaration in CCreature.h carries the player's layout.
class AppearanceCNpc {
public:
    AppearanceCNpc(CCreature* owner);
    static void* operator new(unsigned long size);

    u8 unk0[0xBCA0];
};

// Tells the server that a player came within reach of the creature.
static inline void SendNear(int id, int playerId) {
    if (NetMsgBegin(0x162)) {
        NetMsgWriteU16(id);
        NetMsgWriteU16(playerId);
        NetMsgEnd();
    }
}

class CThoughtBeing : public CCreature {
public:
    CThoughtBeing(int id, int a, int b, int c, int d);
    virtual ~CThoughtBeing();
    virtual int V60();
    virtual int VD0();
    virtual void VDC();

    /* 0x3B8 */ s8 mNear[2];     // each player within reach
    /* 0x3BA */ u8 mCooldown[2]; // frames before a player can be reported again
};

CThoughtBeing::CThoughtBeing(int id, int a, int b, int c, int d) : CCreature(id, 0x4100, a, b, c, d, 999, 0) {
    mModel = (Appearance*)new AppearanceCNpc(this);
    InitModel(unk2, 0);
    for (int i = 0; i < 2; i++) {
        mNear[i] = 0;
        mCooldown[i] = 0;
    }
}

void CThoughtBeing::VDC() {
    CCreature::VDC();
    CCreature* players[2] = {gLocalPlayer, gSubPlayer};
    for (int i = 0; i < 2; i++) {
        if (mCooldown[i] != 0) {
            mCooldown[i]--;
        }
        CCreature* player = players[i];
        if (ReachDistance(this, player) <= 0.0f) {
            if (!mNear[i]) {
                mNear[i] = 1;
                if (mCooldown[i] == 0) {
                    SendNear(mId, player->mId);
                }
            }
        } else if (mNear[i]) {
            mNear[i] = 0;
            mCooldown[i] = 5;
        }
    }
    UpdateModel();
}

CThoughtBeing::~CThoughtBeing() {}

int CThoughtBeing::VD0() {
    return 0;
}

int CThoughtBeing::V60() {
    return 0;
}
