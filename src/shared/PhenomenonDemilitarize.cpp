// Takes off one of a player's equipped items at random. Placeholder names.
#include "game/Phenomenon.h"
#include "game/Random.h"

SItem* PlayerEquipped(SAccountPlayer* player, int slot); // fn_2_AAD48
int ItemSubtype(int item);

// A fixed number of slots (placeholder names).
template <class T, int N>
struct FixedList {
    FixedList() {
        int i = N;
        while (i-- > 0) {
            mItems[i] = 0;
        }
    }
    void Add(T item) {
        for (int i = 0; i < N; i++) {
            if (mItems[i] == 0) {
                mItems[i] = item;
                return;
            }
        }
    }
    int Count() {
        u16 n = 0;
        for (int i = 0; i < N; i++) {
            if (mItems[i] != 0) {
                n++;
            }
        }
        return n;
    }
    T operator[](u16 i) {
        if (i >= N) {
            HANG();
        }
        return mItems[i];
    }

    T mItems[N];
};

PhenomenonDemilitarize::PhenomenonDemilitarize() : Phenomenon(0x5A, 0x21) {}

void PhenomenonDemilitarize::Apply(PhenomenonResult* out) {
    if (!(mTarget->mType & 0x10)) {
        HANG();
    }
    Phenomenon::Apply(out);
    if (!mTarget->V150()) {
        out->mBytes[1] = 1;
        return;
    }
    out->mBytes[1] = 1;
    if (RandomPercent(&lbl_801ACAA4, 100)) {
        SAccountPlayer* player = ToAccountPlayer(mTarget);
        FixedList<SItem*, 3> items;
        for (u8 i = 0; i < 3; i++) {
            SItem* item = PlayerEquipped(player, i);
            if (item) {
                items.Add(item);
            }
        }
        SItem* chosen = 0;
        if (items.Count() > 0) {
            chosen = items[RandomRangeU8(&lbl_801ACAA4, 0, items.Count() - 1)];
        }
        if (chosen) {
            player->Unequip(chosen, 0);
            out->mBytes[0] = ItemSubtype(chosen->mId);
            out->mBytes[1] = 0;
            if ((u8)out->mBytes[0] >= 3) {
                HANG();
            }
        }
    }
}

PHENOMENON_DEFINE_CG(PhenomenonDemilitarize, 0xF)
