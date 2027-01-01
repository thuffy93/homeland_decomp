// A necklace: equipment that takes the owner's necklace slot. Placeholder
// names.
#include "game/SCreature.h"

SNecklace::SNecklace(int id) : SEquipment(id) {}

void SNecklace::OnEquip(SCreature* owner, u8 on, bool notify) {
    SEquipment::OnEquip(owner, on, notify);
    SEquipSlots* slots = owner->GetEquipSlots();
    if (!slots) {
        HANG();
    }
    if (on) {
        slots->mNecklace = this;
    } else {
        slots->mNecklace = 0;
    }
}

SNecklace::~SNecklace() {}
