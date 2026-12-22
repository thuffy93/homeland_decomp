#ifndef GAME_BINDLIST_H
#define GAME_BINDLIST_H
#include "types.h"

// The creatures binding a player (CPlayer::mBinders; SPlayer+0x558).
// One creature binding a player: its object ID and how it binds (1 near,
// 2 remote). Placeholder names.
struct BindEntry {
    bool operator==(const BindEntry& other) const { return mId == other.mId && mKind == other.mKind; }

    /* 0x0 */ u16 mId;
    /* 0x4 */ int mKind;
};

struct BindIter;

struct BindList {
    /* 0x00 */ BindEntry mItems[8];
    /* 0x40 */ int mCount;

    int Count() const { return mCount; }

    // Removes an entry if present.
    void Remove(BindEntry key) {
        int i;
        for (i = 0; i < mCount; i++) {
            if (mItems[i] == key) {
                break;
            }
        }
        if (i < mCount) {
            mCount--;
            for (; i < mCount; i++) {
                mItems[i] = mItems[i + 1];
            }
        }
    }
    // Removes the entry a position is at; returns the position of the one
    // that took its place.
    BindIter Erase(const BindIter& it);

    const BindEntry& operator[](int i) const {
        if (i < 0 || i >= Count()) {
            while (true) {
            }
        }
        return mItems[i];
    }
};

// The index of an entry in a binder list (-1 if absent).
static inline int FindBinder(const BindList& list, BindEntry key) {
    for (int i = 0; i < list.mCount; i++) {
        if (list.mItems[i] == key) {
            return i;
        }
    }
    return -1;
}

// A position in a player's binder list; stepping and reading check bounds.
// Reading gives a copy of the entry (each read makes its own stack copy).
struct BindIter {
    BindIter(BindList* list) : mList(list), mIndex(0) {}
    BindIter(BindList* list, int index) : mList(list), mIndex(index) {}
    bool IsEnd() const { return mIndex >= mList->Count(); }
    BindEntry operator*() const { return (*mList)[mIndex]; }
    void operator++() {
        if (mIndex >= mList->Count()) {
            while (true) {
            }
        }
        mIndex++;
    }

    BindList* mList;
    int mIndex;
};

inline BindIter BindList::Erase(const BindIter& it) {
    if (it.IsEnd()) {
        while (true) {
        }
    }
    mCount--;
    for (int i = it.mIndex; i < mCount; i++) {
        mItems[i] = mItems[i + 1];
    }
    return BindIter(this, it.mIndex);
}

// Adds an entry unless present or the list is full.
static inline u8 AddBinder(BindList& list, BindEntry key) {
    if (FindBinder(list, key) >= 0) {
        return 0;
    }
    if (list.mCount < 8) {
        list.mItems[list.mCount++] = key;
        return 1;
    }
    return 0;
}

// The position of an entry (the end if absent).
static inline BindIter FindIter(BindList* list, BindEntry key) {
    BindIter it(list);
    for (; !it.IsEnd(); ++it) {
        if (*it == key) {
            break;
        }
    }
    return it;
}

// BindIter over a const list. The compiler keeps the count in a register
// across calls because the list is const.
struct BindCursor {
    BindCursor(const BindList* list) : mList(list), mIndex(0) {}
    bool IsEnd() const { return mIndex >= mList->mCount; }
    BindEntry operator*() const { return (*mList)[mIndex]; }
    void operator++() {
        if (mIndex >= mList->mCount) {
            while (true) {
            }
        }
        mIndex++;
    }

    const BindList* mList;
    int mIndex;
};

#endif
