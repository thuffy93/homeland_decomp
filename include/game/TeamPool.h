#ifndef GAME_TEAMPOOL_H
#define GAME_TEAMPOOL_H
// The host's teams (the Jintori mode): a pool of 13 team nodes in an
// intrusive list, and the team members (player ids) in one list. The
// node's constructor and destructors are out of line in Host118864.cpp;
// the teams themselves are in Host116BA8.cpp.
#include "types.h"

extern "C" void* memset(void* dst, int c, unsigned long n);

#ifndef HANG
#define HANG() while (true) {}
#endif

// A team's settings (a node's bytes 5-8).
struct TeamInfo {
    s8 mLeader; // -2: absent, -1: invalid
    s8 mLevel;
    s8 mFirst;  // its first member in the member list
    s8 mCount;
};

struct TeamNode {
    TeamNode();
    ~TeamNode();

    TeamNode* mNext;
    s8 mUsed;
    TeamInfo mInfo;
    u8 unk9[3];
};

struct TeamPool;

// A list position: the pool and a node (0: the end).
struct TeamIter {
    TeamIter(TeamPool* pool, TeamNode* node) {
        mPool = pool;
        mNode = node;
    }
    TeamInfo& operator*() {
        if (mNode == 0) {
            HANG();
        }
        return mNode->mInfo;
    }
    void operator++() {
        if (mNode != 0) {
            mNode = mNode->mNext;
        }
    }

    TeamPool* mPool;
    TeamNode* mNode;
};

struct TeamPool {
    TeamPool() {
        mHead = 0;
        memset(mNodes, 0, sizeof(mNodes));
    }
    ~TeamPool();

    u32 Count() {
        u32 n = 0;
        for (TeamNode* t = mHead; t != 0;) {
            if (t != 0) {
                t = t->mNext;
            }
            n++;
        }
        return n;
    }
    TeamNode* Alloc() {
        TeamNode* n = mNodes;
        for (int i = 0; i < 13; i++, n++) {
            if (n->mUsed == 0) {
                return n;
            }
        }
        return 0;
    }
    TeamIter Begin() { return TeamIter(this, mHead); }
    TeamIter End() { return TeamIter(this, 0); }
    // Links a new node in before pos; returns it (0: the pool is full).
    TeamNode* Insert(TeamIter pos, const TeamInfo& info) {
        TeamNode** link = &mHead;
        while (true) {
            if (*link == pos.mNode) {
                TeamNode* n = Alloc();
                if (n != 0) {
                    n->mUsed = 1;
                    n->mInfo = info;
                    n->mNext = *link;
                    *link = n;
                }
                return n;
            }
            if (*link == 0) {
                return 0;
            }
            link = &(*link)->mNext;
        }
    }

    TeamNode* mHead;
    TeamNode mNodes[13];
};

struct TeamMembers {
    TeamMembers() { mCount = 0; }

    int IndexOf(s16 id) {
        for (int i = 0; i < mCount; i++) {
            if (mIds[i] == id) {
                return i;
            }
        }
        return -1;
    }
    s16 At(int i) {
        if (i >= mCount) {
            HANG();
        }
        return mIds[i];
    }
    void Add(const s16& id) {
        mIds[mCount++] = id;
        if (mCount > 50) {
            HANG();
        }
    }

    int mCount;
    s16 mIds[58];
};

#endif
