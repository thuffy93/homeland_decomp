// A technique (feat or spell) on the host. Placeholder names.
// NONMATCHING: StateHit (99%): the parameters and the message size get
// other registers (allocation order).
// Batch 58: the 0x1BB message as an inline with `u8* data = Begin(); u32
// size = mCur - data;` reaches 99.49/99.55; data and kind then swap (the
// original orders size > kind > msg > data, but kind is a named local and
// so numbered below the msg temporary). Tried: the post-check body as an
// inline (worse), named MsgWriter*/TechniqueMsg* locals, autowrap.py.
#include "game/STechnique.h"
#include "game/StateCC.h"
#include "game/HostMsg.h"

// The block stances: the owner guards, and a creature that then hits it
// gets a condition back.
class STechniqueFeatBlock : public STechnique {
public:
    STechniqueFeatBlock(int id, u16 target);
    virtual u8 CanUse(SCreature* owner, int arg);
    virtual void Execute(SCreature* owner, s16* time);
};

int BlockKind(int id);
Phenomenon* MakeBlockCondition(SCreature* c, int kind);

STechniqueFeatBlock::STechniqueFeatBlock(int id, u16 target) : STechnique(id, 1, target) {}

u8 STechniqueFeatBlock::CanUse(SCreature* owner, int arg) {
    if (owner->CanGuard()) {
        return CanUseImpl(owner, arg, 0);
    }
    return 0;
}

void STechniqueFeatBlock::Execute(SCreature* owner, s16* time) {
    owner->mState40 = BlockKind(mId);
    TechniqueMsg msg;
    Send(owner, &msg);
    *time = VariantB(0xA, owner->unk2);
}

// The stance a block technique takes (SCreature::mState40; placeholder).
int BlockKind(int id) {
    switch (id) {
    case 0x12:
    case 0xA3:
        return 1;
    case 0x13:
        return 2;
    case 0x14:
        return 3;
    case 0x15:
        return 4;
    case 0x16:
        return 5;
    case 0x17:
        return 6;
    default:
        HANG();
    }
}

// A creature hits a blocking one: the attacker gets the stance's condition
// (SCreature.cpp).
void StateHit(SCreature* c, SCreature* by, s16 motion, s16* time) {
    int kind = c->mState40;
    if (kind == 0 || kind == 1) {
        HANG();
    }
    Phenomenon* phenomenon = MakeBlockCondition(c, kind);
    if (phenomenon) {
        PhenomenonResult result;
        result.mFlags = 0;
        result.mDamageResult = 0;
        by->Receive(phenomenon, &result, c);
        delete phenomenon;
        TechniqueMsg msg;
        msg.Add(&result);
        c->mZone->Touch();
#ifdef MODULE_SERVER
        u16 id = c->mId;
        u8* data = msg.mWriter.Begin();
        u32 size = msg.mWriter.Size();
#else
        u8* data = msg.mWriter.Begin();
        u32 size = msg.mWriter.Size();
        u16 id = c->mId;
#endif
        if (BeginHostMsg(0x1BB)) {
            HostWriteU16(id);
            HostWriteU8(kind);
            HostWriteS16(motion);
            HostWriteSize(size);
            HostWriteData(data, size);
            EndHostMsg();
        }
        int variants[5] = {0xB0, 0xB1, 0xB2, 0xB3, 0xB4};
        VariantB(variants[kind - 2], c->unk2);
    }
}

Phenomenon* MakeBlockCondition(SCreature* c, int kind) {
    AttackInfo info;
    int condition;
    int strength;
    switch (kind) {
    case 2:
        condition = 0;
        strength = (u8)c->Base()->GetMind() + 0x32;
        info = AttackInfo(0x12C, 1, 0x186, 1, 0x1E0, 1);
        break;
    case 3:
        condition = 3;
        strength = (u8)c->Base()->GetMind() + 0x32;
        info = AttackInfo(0x1C2, 1, 0x21C, 1, 0x276, 1);
        break;
    case 4:
        condition = 1;
        strength = (u8)c->Base()->GetMind() + 0x32;
        info = AttackInfo(0x12C, 1, 0x186, 1, 0x1E0, 1);
        break;
    case 5:
        condition = 4;
        strength = (u8)c->Base()->GetMind() + 0x32;
        info = AttackInfo(0xFF, 1, 0x159, 1, 0x1B3, 1);
        break;
    case 6:
        condition = 0xA;
        strength = (u8)c->Base()->GetMind() + 0x32;
        info = AttackInfo(0x285, 1, 0x339, 1, 0x3ED, 1);
        break;
    }
    return new PhenomenonCondition(condition, 0, strength, info);
}

// The AI's rating of a block (TechniqueRates145B70.cpp; placeholder).
int RateBlock(SCreature* owner, int id, SCreature* target, bool flag) {
    if (id == 0x12) {
        return 0;
    }
    Phenomenon* phenomenon = MakeBlockCondition(owner, BlockKind(id));
    int result = target->WouldReceive(owner, id, phenomenon, flag ? 1 : 0);
    delete phenomenon;
    return result;
}
