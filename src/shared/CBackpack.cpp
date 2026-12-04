// CBackpack (client and alone): the bag item, holding up to 14 items in
// a list over its slot block; deleting it deletes its contents. And the
// iterator over an item array (ItemArrayIter, which the host code also
// uses). Placeholder names.
// NONMATCHING: draft.
#include "types.h"
#ifdef MODULE_ALONE
#include "alone/CBackpack.h"
#endif
#include "game/Item.h"
#include "game/ItemList.h"
#include "game/common.h"

// The item the iterator's constructor is named for (the host's SItem in
// the alone module).
#ifdef MODULE_ALONE
class SItem;
typedef SItem IterItem;
#else
typedef CItem IterItem;
#endif

// Walks an item array, forwards or backwards.
struct ItemArrayIter {
    ItemArrayIter(IterItem** items, int count, int reverse);
    void Reset();
    u8 IsEnd();
    void Next();

    IterItem** mBegin;
    IterItem** mEnd;
    int mCount;
    int mReverse;
    IterItem** mCur;
};

class CBackpack : public CItem {
public:
    CBackpack(u16 netId, int index);
    virtual ~CBackpack();
    u8 Delete(CItem* item);
    void DeleteAll();

    /* 0x14 */ int mBagIndex;
    /* 0x18 */ ItemList mList;
};

static CItem* sSlots[1][14];

CBackpack::CBackpack(u16 netId, int index) : CItem(netId, 0x76) {
    Host1FF0(&mList);
    mKind = 5;
    mBagIndex = index;
    Host2004(&mList, (int)sSlots[index], 14);
}

CBackpack::~CBackpack() {
    ItemArrayIter it = ItemArrayIter((IterItem**)mList.mItems, mList.mCount, 1);
    while (!it.IsEnd()) {
        CItem* item = (CItem*)ItemIterGet(&it);
        ItemListRemove(&mList, item);
        delete item;
        it.Next();
    }
}

// Takes an item out and deletes it.
u8 CBackpack::Delete(CItem* item) {
    if (item) {
        ItemListRemove(&mList, item);
        delete item;
        return 1;
    }
    return 0;
}

// Deletes everything but money.
void CBackpack::DeleteAll() {
    ItemArrayIter it = ItemArrayIter((IterItem**)mList.mItems, mList.mCount, 1);
    while (!it.IsEnd()) {
        CItem* item = (CItem*)ItemIterGet(&it);
        if (item->mKind != 1) {
            ItemListRemove(&mList, item);
            delete item;
        }
        it.Next();
    }
}

ItemArrayIter::ItemArrayIter(IterItem** items, int count, int reverse) {
    mBegin = items;
    mEnd = items + count;
    mCount = count;
    mReverse = reverse;
    Reset();
}

void ItemArrayIter::Reset() {
    mCur = mReverse == 0 ? mBegin : mEnd - 1;
}

u8 ItemArrayIter::IsEnd() {
    u8 end = 0;
    IterItem** cur = mCur;
    if (cur >= mEnd || cur < mBegin) {
        end = 1;
    }
    return end;
}

void ItemArrayIter::Next() {
    if (IsEnd()) {
        while (true) {
        }
    }
    if (mReverse == 0) {
        mCur++;
    } else {
        mCur--;
    }
}
