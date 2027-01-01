// A list of up to 100 objects that run until they are done (client and
// alone; the game's task objects): each frame the done ones are deleted;
// leaving the game deletes them all. Placeholder names.
#include "types.h"
#ifdef MODULE_ALONE
#include "alone/TaskObjectList.h"
#endif
#include "game/common.h"

extern "C" void* memset(void* dst, int c, u32 n);

class PooledObject {
public:
    /* 0x0 */ u8 m0[0xC];
    /* 0xC */ // vtable
    virtual ~PooledObject();
    virtual u8 IsDone();
};

// A singly linked list of up to N values in a fixed pool (as MotionStateQueue's).
template <class T, int N>
class TPoolList {
public:
    struct Node {
        Node() { mUsed = 0; }
        ~Node() {
            mUsed = 0;
            mNext = 0;
        }
        /* 0x0 */ Node* mNext;
        /* 0x4 */ s8 mUsed;
        /* 0x8 */ T mValue;
    };

    class Iterator {
    public:
        Iterator(TPoolList* list, Node* node) : mList(list), mNode(node) {}
        T& operator*() {
            if (!mNode) {
                while (true) {
                }
            }
            return mNode->mValue;
        }
        void operator++() {
            if (mNode) {
                mNode = mNode->mNext;
            }
        }

        TPoolList* mList;
        Node* mNode;
    };

    TPoolList() { Clear(); }
    ~TPoolList() {}

    Iterator Begin() { return Iterator(this, mHead); }

    void Clear() {
        mHead = 0;
        memset(mPool, 0, sizeof(mPool));
    }

    Node* Alloc() {
        Node* n = mPool;
        for (int i = 0; i < N; i++, n++) {
            if (!n->mUsed) {
                return n;
            }
        }
        return 0;
    }

    Iterator End() { return Iterator(this, 0); }

    Iterator Insert(Iterator pos, const T& value) {
        Node* p = (Node*)this;
        while (true) {
            if (p->mNext == pos.mNode) {
                Node* n = Alloc();
                if (!n) {
                    return Iterator(0, 0);
                }
                n->mUsed = 1;
                n->mValue = value;
                n->mNext = p->mNext;
                p->mNext = n;
                return Iterator(this, n);
            }
            if (!p->mNext) {
                return Iterator(0, 0);
            }
            p = p->mNext;
        }
    }

    void Remove(const T& value) { Erase(Find(value)); }

    Iterator Find(const T& value) {
        for (Iterator it = Begin(); it.mNode; ++it) {
            if (*it == value) {
                return it;
            }
        }
        return Iterator(0, 0);
    }

    void Erase(Iterator it) {
        if (!it.mList) {
            return;
        }
        for (Node* p = (Node*)this; p->mNext; p = p->mNext) {
            if (p->mNext == it.mNode) {
                p->mNext = it.mNode->mNext;
                if (it.mNode) {
                    it.mNode->mUsed = 0;
                    it.mNode->mNext = 0;
                }
                return;
            }
        }
    }

    /* 0x0 */ Node* mHead;
    /* 0x4 */ Node mPool[N];
};

typedef TPoolList<PooledObject*, 100> ObjectList;
static ObjectList sObjects;

// One extern "C" block: written as single extern "C" definitions, mwcc emits
// these functions out of source order and the REL checksums fail.
extern "C" {

// Empties the list (CModeGame::Enter).
void ClearPooledObjects() {
    sObjects.Clear();
}

void DeletePooledObjects();

// Deletes them all (leaving the game).
void PooledObjectsOnLeave() {
    DeletePooledObjects();
}

// Adds an object (0: the list is full).
bool AddPooledObject(PooledObject* o) {
    return sObjects.Insert(sObjects.End(), o).mList != 0;
}

void RemovePooledObject(PooledObject* o) {
    sObjects.Remove(o);
}

void DeletePooledObjects() {
    for (ObjectList::Iterator it = sObjects.Begin(); it.mNode;) {
        PooledObject* o = *it;
        ++it;
        delete o;
    }
}

// A frame: the done objects are deleted.
void UpdatePooledObjects() {
    for (ObjectList::Iterator it = sObjects.Begin(); it.mNode;) {
        PooledObject* o = *it;
        ++it;
        if (o->IsDone()) {
            delete o;
        }
    }
}

} // extern "C"
