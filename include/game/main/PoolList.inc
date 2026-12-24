// A list of up to POOL_LIST_N values of type POOL_LIST_T whose nodes come
// from a fixed pool, as the class POOL_LIST. Included once per list type
// (MenuList.h, FrameList.h, ...). Not a template: functions using inline
// members of a class template that is not yet instantiated get their code
// generated at the end of the TU (in reverse order), and the original keeps
// the source order.

class POOL_LIST {
public:
    typedef POOL_LIST_T T;
    enum { N = POOL_LIST_N };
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

    // Trivially copyable: an inlined function taking or returning one by
    // value goes through a stack temporary (Erase(Find(v))). The assignment
    // is user-declared: using an implicit operator= also defers a function
    // to the end of the TU.
    struct Iterator {
        Iterator() : mList(0), mNode(0) {}
        Iterator(POOL_LIST* list, Node* node) : mList(list), mNode(node) {}
        Iterator& operator=(const Iterator& o) {
            mList = o.mList;
            mNode = o.mNode;
            return *this;
        }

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
        bool IsEnd() const { return mNode == 0; }
        bool HasNext() const {
            if (mNode && mNode->mNext) {
                return true;
            }
            return false;
        }
        // The same test; Advance's loop materializes this one's result
        // (cntlzw) where IsEnd compiles to a compare.
        bool AtEnd() const {
            if (mNode) {
                return false;
            }
            return true;
        }

        /* 0x0 */ POOL_LIST* mList;
        /* 0x4 */ Node* mNode;
    };

    POOL_LIST() { Clear(); }

    void Clear() {
        mHead = 0;
        memset(mNodes, 0, sizeof(mNodes));
    }

    Iterator Begin() const { return Iterator((POOL_LIST*)this, mHead); }
    Iterator End() { return Iterator(this, 0); }

    Node* AllocNode() {
        Node* node = mNodes;
        for (int i = 0; i < N; i++, node++) {
            if (!node->mUsed) {
                return node;
            }
        }
        return 0;
    }

    Iterator Insert(Iterator pos, const T& value) {
        Node** p = &mHead;
        while (true) {
            if (*p == pos.mNode) {
                Node* node = AllocNode();
                if (!node) {
                    return Iterator();
                }
                node->mUsed = 1;
                node->mValue = value;
                node->mNext = *p;
                *p = node;
                return Iterator(this, node);
            }
            if (!*p) {
                return Iterator();
            }
            p = &(*p)->mNext;
        }
    }

    bool PushBack(const T& value) {
        Iterator end = End();
        Iterator it = Insert(end, value);
        return it.mList != 0;
    }

    Iterator Find(const T& value) const {
        for (Iterator it = Begin(); !it.IsEnd(); ++it) {
            if (*it == value) {
                return it;
            }
        }
        return Iterator();
    }

    bool Erase(Iterator it) {
        if (!it.mList) {
            return false;
        }
        Node** p = &mHead;
        while (*p) {
            if (*p == it.mNode) {
                *p = it.mNode->mNext;
                if (it.mNode) {
                    it.mNode->mUsed = 0;
                    it.mNode->mNext = 0;
                }
                return true;
            }
            p = &(*p)->mNext;
        }
        return false;
    }

    bool Remove(const T& value) { return Erase(Find(value)); }

    // The position of it (the count for the end, -1 if not in the list).
    u32 IndexOf(Iterator it) {
        u32 i = 0;
        for (Iterator p = Begin(); !p.IsEnd(); ++p, i++) {
            if (it.mNode == p.mNode) {
                return i;
            }
        }
        if (it.mNode == 0) {
            return i;
        }
        return -1;
    }

    // The node index nodes from the front (the end if past it).
    Iterator At(u32 index) {
        Iterator it = Begin();
        while (index != 0 && !it.IsEnd()) {
            index--;
            ++it;
        }
        return it;
    }

    Iterator Advance(Iterator it, s16 n, bool wrap);

    /* 0x0 */ Node* mHead;
    /* 0x4 */ Node mNodes[N];
};

#undef POOL_LIST
#undef POOL_LIST_T
#undef POOL_LIST_N
