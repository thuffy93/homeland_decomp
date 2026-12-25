// A walk along a linked list (next pointer at +0x24) (alone ListIter10CC00,
// server ListIter10CC00). Names are placeholders.
#include "types.h"

struct ListNode10C {
    u8 unk0[0x24];
    ListNode10C* mNext;
};
struct List10C {
    u8 unk0[4];
    ListNode10C* mHead;
};

class ListIter10C {
public:
    ListIter10C(List10C* list);
    void Reset();
    void Next();
    bool IsDone();

    List10C* mList;
    ListNode10C* mCur;
};

ListIter10C::ListIter10C(List10C* list) {
    mList = list;
    Reset();
}

void ListIter10C::Reset() {
    mCur = mList->mHead;
}

void ListIter10C::Next() {
    if (mCur) {
        mCur = mCur->mNext;
    }
}

bool ListIter10C::IsDone() {
    return mCur == 0;
}
