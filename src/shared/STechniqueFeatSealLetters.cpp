// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"
#include "game/Random.h"

STECHNIQUE_CLASS(STechniqueFeatSealLetters);

// The letters that can be sealed (Shift-JIS hiragana).
static const u16 sLetters[47] = { // (zero-terminated)
    0x82A0, 0x82A2, 0x82A4, 0x82A6, 0x82A8, 0x82A9, 0x82AB, 0x82AD, 0x82AF, 0x82B1,
    0x82B3, 0x82B5, 0x82B7, 0x82B9, 0x82BB, 0x82BD, 0x82BF, 0x82C2, 0x82C4, 0x82C6,
    0x82C8, 0x82C9, 0x82CA, 0x82CB, 0x82CC, 0x82CD, 0x82D0, 0x82D3, 0x82D6, 0x82D9,
    0x82DC, 0x82DD, 0x82DE, 0x82DF, 0x82E0, 0x82E2, 0x82E4, 0x82E6, 0x82E7, 0x82E8,
    0x82E9, 0x82EA, 0x82EB, 0x82ED, 0x82F0, 0x82F1,
};

STechniqueFeatSealLetters::STechniqueFeatSealLetters(int id, int kind, u16 target) : STechnique(id, kind, target) {}

void STechniqueFeatSealLetters::Execute(SCreature* owner, s16* time) {
    Broadcast(owner);
    *time = VariantB(0x34, owner->unk2);
}

void STechniqueFeatSealLetters::ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg) {
    s16 power;
    owner->OnTechniqueTarget(target);
    // (read through a non-const pointer: the load is not hoisted above the result stores)
    u16 letters = ((u16*)sLetters)[RandomRangeU32(&lbl_801ACAA4, 0, 0x2D)];
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    power = ((u8)owner->Base()->GetMind() * 10 / 255 + 12) * 30;
    PhenomenonSealLetters phenomenon(letters, (u8)owner->Base()->GetMind(), power);
    target->Receive(&phenomenon, &result, owner);
    msg->Add(&result);
}
