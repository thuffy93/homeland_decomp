// main.dol 0x80009558-0x80009DEC: MenuManager (the name its cell pool is
// given), the heap the menus are allocated from (TCellArray<Menu>, named by
// its RTTI) and the list of live menus, which it updates every frame and
// deletes once closed. Names are guesses.
#include "game/main/Menu.h"
#include "game/main/CellArray.h"

extern "C" {
void* memset(void* dst, int c, unsigned long n);
}

template <class T>
class TCellArray : public CellArray {
public:
    ~TCellArray() {}
};

// A list of up to N values whose nodes come from a fixed pool (unk_800321D4
// and unk_80015418 inline the same code for other values). Not a template
// here: functions using inline members of a class template that is not yet
// instantiated get their code generated at the end of the TU (in reverse
// order), and the original keeps the source order.
class MenuList {
public:
    typedef Menu* T;
    enum { N = 10 };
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
        Iterator(MenuList* list, Node* node) : mList(list), mNode(node) {}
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
        // The same test; Advance's loop materializes this one's result
        // (cntlzw) where IsEnd compiles to a compare.
        bool AtEnd() const {
            if (mNode) {
                return false;
            }
            return true;
        }

        /* 0x0 */ MenuList* mList;
        /* 0x4 */ Node* mNode;
    };

    MenuList() { Clear(); }

    void Clear() {
        mHead = 0;
        memset(mNodes, 0, sizeof(mNodes));
    }

    Iterator Begin() { return Iterator(this, mHead); }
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

    Iterator Find(const T& value) {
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

static u8 sUnused[0x24];
static u8 sMenuMemory[0x2A8 * 10 + 12];
static TCellArray<Menu> sMenuCells;
static MenuList sMenus;
static s8 sInitialized;

extern "C" void fn_80009894();

extern "C" void fn_80009558() {
    sMenuCells.Init(sMenuMemory, 0x2A8, 10, (int)"MenuManager");
    sMenus.Clear();
    sInitialized = 1;
}

// Updates the open menus, then deletes the closed ones.
extern "C" void fn_800095C4() {
    if (sInitialized) {
        for (MenuList::Iterator it = sMenus.Begin(); !it.IsEnd(); ++it) {
            Menu* menu = *it;
            if (!(menu->mFlags & 2)) {
                menu->Update();
            }
        }
        fn_80009894();
    }
}

// Closes and deletes every menu.
extern "C" void fn_80009644() {
    MenuList::Iterator it = sMenus.Begin();
    while (!it.IsEnd()) {
        MenuList::Iterator next = sMenus.Advance(it, 1, true);
        Menu* menu = *it;
        if (!(menu->mFlags & 2)) {
            menu->Close();
        }
        delete menu;
        it = next;
    }
    sMenus.Clear();
}

// Moves it n nodes on (back if negative). Past either end it gives the end
// (or, with wrap, stays at the end going forward / gives the first node
// going back).
MenuList::Iterator MenuList::Advance(Iterator it, s16 n, bool wrap) {
    if (n == 0) {
        return it;
    }
    if (n > 0) {
        ++it;
        while (--n != 0 && !it.AtEnd()) {
            ++it;
        }
        if (n == 0 || wrap) {
            return it;
        }
        return Iterator();
    }
    u32 back = -n;
    u32 index = IndexOf(it);
    if (back > index) {
        if (wrap) {
            return Begin();
        }
        return Iterator();
    }
    index -= back;
    return At(index);
}

// Deletes the closed menus.
extern "C" void fn_80009894() {
    MenuList::Iterator it = sMenus.Begin();
    while (!it.IsEnd()) {
        MenuList::Iterator next = sMenus.Advance(it, 1, true);
        Menu* menu = *it;
        if (menu->mFlags & 2) {
            delete menu;
            it = next;
        } else {
            ++it;
        }
    }
}

extern "C" void* fn_8000996C(unsigned long size) {
    return sMenuCells.Alloc(size);
}

extern "C" void fn_80009998(void* p) {
    CellArray* cells = &sMenuCells; // Free is a virtual call, not devirtualized
    cells->Free(sMenuCells.IndexOf(p));
}

extern "C" bool fn_800099E0(Menu* menu) {
    return sMenus.PushBack(menu);
}

extern "C" bool fn_80009A98(Menu* menu) {
    return sMenus.Remove(menu);
}

extern "C" bool fn_80009B68(void* p) {
    return sMenuCells.Contains(p);
}
