// Duplicates an item in the target's bag for twice its price. Placeholder
// names.
#include "game/Phenomenon.h"

struct ItemKindInfo {
    u16 mValue; // the price
    u8 unk2[2];
    u16 mFlags;
};
extern const ItemKindInfo gItemKind[];

int ListIndexOf(void* list, int item, int start); // alone 0x2268 (placeholder)
void BagDuplicate(SBag* bag, int item);     // alone 0x110710 (placeholder)

class PhenomenonDuplicateItem : public Phenomenon {
public:
    PHENOMENON_DECLARE();
    /* 0x10 */ u16 mItem;
};

void PhenomenonDuplicateItem::Apply(PhenomenonResult* out) {
    Phenomenon::Apply(out);
    out->mItem = 0;
    SAccountPlayer* player = AsAccountPlayer(mTarget);
    if (player && mItem != 0) {
        int price;
        SBag* bag = player->GetBag();
        if (((u8*)bag)[0x50] != ((u8*)bag)[0x51] && ListIndexOf((u8*)bag + 0x4C, mItem, 0) != -1) {
            price = gItemKind[mItem].mValue * 2;
            if (price <= player->GetMoney()) {
                BagDuplicate(bag, mItem);
                player->AddMoney(-price, 1);
                out->mItem = mItem;
            }
        }
    }
}

PHENOMENON_DEFINE_CG(PhenomenonDuplicateItem, 0x2F)
