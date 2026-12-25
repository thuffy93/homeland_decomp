// A creature's delayed motion effects (client and alone; creature+0x3AC):
// up to 8 queued motion states, each started when its delay runs out (one
// queued while full drops the oldest). Placeholder names.

#include "types.h"
#include "alone/MotionStateQueue.h"
#include "game/CCreature.h"
#include "game/StateCC.h"
#include "game/common.h"
extern "C" void* memset(void* dst, int c, u32 n);

extern "C" MotionStateCCreature* CreateMotionStateFromHost(CCreature* c, int kind, const void* params);

// A queued motion's parameters (EffectParam+0x8).
struct MotionArgs {
    u32 data[7];
};

struct MotionEntry {
    int mKind;
    s16 mDelay;
    MotionArgs mArgs;
};

// A singly linked list of up to N values in a fixed pool.
template <class T, int N>
class TPoolList {
public:
    struct Node {
        /* 0x0 */ Node* mNext;
        /* 0x4 */ s8 mUsed;
        /* 0x8 */ T mValue;
    };

    class Iterator {
    public:
        Iterator() : mList(0), mNode(0) {}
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
        bool operator!=(const Iterator& o) const { return mNode != o.mNode; }

        TPoolList* mList;
        Node* mNode;
    };

    Iterator Begin() { return Iterator(this, mHead); }
    Iterator End() { return Iterator(this, 0); }

    u32 Count() {
        u32 n = 0;
        Iterator it = Begin();
        while (it.mNode) {
            ++it;
            n++;
        }
        return n;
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

    Node* Alloc() {
        Node* n = mPool;
        for (int i = 0; i < N; i++, n++) {
            if (!n->mUsed) {
                return n;
            }
        }
        return 0;
    }

    void PushBack(const T& value) {
        Iterator end = End();
        Insert(end, value);
    }

    void Insert(Iterator end, const T& value) {
        Node* p = (Node*)this;
        while (true) {
            if (p->mNext == end.mNode) {
                Node* n = Alloc();
                if (n) {
                    n->mUsed = 1;
                    n->mValue = value;
                    n->mNext = p->mNext;
                    p->mNext = n;
                }
                return;
            }
            if (!p->mNext) {
                return;
            }
            p = p->mNext;
        }
    }

    void Clear() {
        mHead = 0;
        memset(mPool, 0, sizeof(mPool));
    }

    /* 0x0 */ Node* mHead;
    /* 0x4 */ Node mPool[N];
};

class CreatureMotionQueue {
public:
    typedef TPoolList<MotionEntry, 8> List;

    MotionStateCCreature* State(MotionEntry& e) { return CreateMotionStateFromHost(mOwner, e.mKind, &e.mArgs); }

    /* 0x0 */ CCreature* mOwner;
    /* 0x4 */ List mList;
};

extern "C" {
// Queues a motion (CCreature::StartEffect).
void QueueCreatureMotion(CreatureMotionQueue* q, const EffectParam* param) {
    if (q->mList.Count() == 8) {
        q->State(*q->mList.Begin())->ShowMessage(q->mOwner);
        q->mList.Erase(q->mList.Begin());
    }
    // EffectParam's head is the queued entry.
    q->mList.PushBack(*(const MotionEntry*)param);
}

// A frame: starts the motions whose delay ran out.
void UpdateCreatureMotionQueue(CreatureMotionQueue* q) {
    CreatureMotionQueue::List::Iterator it;
    it = q->mList.Begin();
    while (it.mNode) {
        CreatureMotionQueue::List::Iterator cur = it;
        ++it;
        MotionEntry& e = *cur;
        if (e.mDelay-- > 0) {
            continue;
        }
        if (e.mKind > 0x60) {
            MotionStateCCreature* now = q->mOwner->mMotions.Current();
            if (now && now->GetId() < 0x60) {
                q->State(e)->ShowMessage(q->mOwner);
                q->mList.Erase(cur);
                continue;
            }
        }
        q->mOwner->mMotions.Change(q->State(e));
        q->mList.Erase(cur);
    }
}

// Drops the current motion and every queued one.
void ClearCreatureMotionQueue(CreatureMotionQueue* q) {
    q->mOwner->mMotions.Change(0);
    for (CreatureMotionQueue::List::Iterator it = q->mList.Begin(); it.mNode; ++it) {
        q->State(*it)->ShowMessage(q->mOwner);
    }
    q->mList.Clear();
}
}
