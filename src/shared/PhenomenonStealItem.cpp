// A monster steals an item: from a player, one of the bag's stealable
// items (flag 0x100); from a monster, the item it stole or its own. The
// chance falls with the target's agility. Placeholder names.
#include "game/Phenomenon.h"
#include "game/Random.h"

SMonster* CreatureCallC7BAC(CCreature* creature); // the creature as a monster (placeholder)
SItem* MakeItem(int id);                          // SItemManager.cpp
void BagAdd(SBag* bag, SItem* item, int a);       // SItemManager.cpp
void BagTake(SBag* bag, SItem* item);             // SItemManager.cpp
int MonsterItem(int kind);                        // alone 0xA70FC: a monster kind's item (placeholder)

// Walks an item array (CBackpack.cpp in the client; placeholder names).
struct ItemArrayIter {
    ItemArrayIter(SItem** items, int count, int reverse); // alone 0x7781C
    u8 IsEnd();                                           // alone 0x77888
    void Next();                                          // alone 0x778B4
    SItem* Get();                                         // alone 0x25A0

    SItem** mBegin;
    SItem** mEnd;
    int mCount;
    int mReverse;
    SItem** mCur;
};

// A fixed number of slots (as in PhenomenonDemilitarize.cpp).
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

static const f32 sChanceDiff[4] = {-45.0f, -16.0f, 20.0f, 45.0f};
static const f32 sRate[4] = {0.1f, 0.4f, 0.5f, 0.9f};

static bool CanSteal(SCreature* thief);
static SItem* StealFrom(SCreature* target);
static SItem* StealFromPlayer(SAccountPlayer* player);
static SItem* StealFromMonster(SMonster* monster);

PhenomenonStealItem::PhenomenonStealItem(int chance) : Phenomenon(0x5A, 0x21) {
    mChance = chance;
}

void PhenomenonStealItem::Apply(PhenomenonResult* out) {
    Phenomenon::Apply(out);
    if (!CanSteal(mSource)) {
        out->mBytes[2] = 1;
        return;
    }
    if (mTarget->mType == 0x8011 && !mTarget->V150()) {
        out->mBytes[2] = 2;
        return;
    }
    f32 rate = PhenomenonInterp(sChanceDiff, sRate, mChance - (u8)mTarget->Base()->GetAgility());
    out->mBytes[2] = 2;
    SItem* item = 0;
    if (RandomChanceF32(&lbl_801ACAA4, rate)) {
        item = StealFrom(mTarget);
        if (item) {
            out->mBytes[2] = 0;
        }
    }
    if ((u8)out->mBytes[2] == 0) {
        out->mItem = item->mId;
        if (mSource->mType == 0x8011) {
            BagAdd(ToAccountPlayer(mSource)->GetBag(), item, 1);
        } else if (mSource->mType & 0x20) {
            SMonster* monster = CreatureCallC7BAC(mSource->Base());
            monster->mStolenItem = item->mId;
            delete item;
        }
    }
}

static bool CanSteal(SCreature* thief) {
    if (thief->mType & 0x10) {
        SBag* bag = thief->GetBag();
        if (bag) {
            return bag->mCount - bag->mFree != 0;
        }
    } else if (thief->mType & 0x20) {
        return CreatureCallC7BAC(thief->Base())->mStolenItem == 0;
    }
    return 0;
}

static SItem* StealFrom(SCreature* target) {
    SAccountPlayer* player = AsAccountPlayer(target);
    if (player) {
        return StealFromPlayer(player);
    }
    SMonster* monster = AsMonster(target);
    if (monster) {
        return StealFromMonster(monster);
    }
    return 0;
}

static SItem* StealFromPlayer(SAccountPlayer* player) {
    SBag* bag = player->GetBag();
    ItemArrayIter it = ItemArrayIter(bag->mItems, bag->mCount, 0);
    FixedList<SItem*, 14> items;
    for (; !it.IsEnd(); it.Next()) {
        SItem* item = it.Get();
        if (item->mFlags & 0x100) {
            items.Add(item);
        }
    }
    SItem* chosen = 0;
    if (items.Count() > 0) {
        chosen = items[RandomRangeU8(&lbl_801ACAA4, 0, items.Count() - 1)];
    }
    if (chosen) {
        BagTake(bag, chosen);
    }
    return chosen;
}

static SItem* StealFromMonster(SMonster* monster) {
    SItem* item = 0;
    int id;
    if (monster->mHasStolen) {
        id = monster->mStolenItem;
        monster->mStolenItem = 0;
    } else {
        id = MonsterItem(monster->unk2);
    }
    if (id) {
        item = MakeItem(id);
    }
    return item;
}

PHENOMENON_DEFINE_CG(PhenomenonStealItem, 0xE)
