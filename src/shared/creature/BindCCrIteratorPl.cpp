// Walking the creatures that bind a player (alone and client): all of one
// kind of binding, near (1) or remote (2).
#include "game/StateCCP.h"

extern "C" {
void* ObjArrayFindById(void* table, u16 id); // the object with an ID (main.dol)
extern u8 gObjectTable[];
}
CCreature* ToCreature(void* obj); // checks the object is a creature (CMonster.cpp, placeholder)

class BindCCrIterator {
public:
    virtual bool Done() = 0;
    virtual void Next() = 0;
    virtual void* GetObject() const = 0;
};

class BindCCrIteratorPl : public BindCCrIterator {
public:
    BindCCrIteratorPl(CControllablePlayer* player, int kind);
    virtual bool Done();
    virtual void Next();
    virtual void* GetObject() const;
    CCreature* Get();

    /* 0x4 */ CControllablePlayer* mPlayer;
    /* 0x8 */ s8 mIndex;
    /* 0xC */ int mKind;
};

class NearBindCCrIteratorPl : public BindCCrIteratorPl {
public:
    NearBindCCrIteratorPl(CControllablePlayer* player);
};

class RemoteBindCCrIteratorPl : public BindCCrIteratorPl {
public:
    RemoteBindCCrIteratorPl(CControllablePlayer* player);
};

BindCCrIteratorPl::BindCCrIteratorPl(CControllablePlayer* player, int kind) {
    mPlayer = player;
    mKind = kind;
    mIndex = -1;
    Next();
}

bool BindCCrIteratorPl::Done() {
    return mIndex == mPlayer->mBinders.mCount;
}

void BindCCrIteratorPl::Next() {
    for (mIndex++; mIndex < mPlayer->mBinders.mCount; mIndex++) {
        BindEntry entry = mPlayer->mBinders[mIndex];
        if (entry.mKind == mKind) {
            break;
        }
    }
}

void* BindCCrIteratorPl::GetObject() const {
    BindEntry entry = mPlayer->mBinders[mIndex];
    return ObjArrayFindById(gObjectTable, entry.mId);
}

CCreature* BindCCrIteratorPl::Get() {
    return ToCreature(GetObject());
}

NearBindCCrIteratorPl::NearBindCCrIteratorPl(CControllablePlayer* player) : BindCCrIteratorPl(player, 1) {}

RemoteBindCCrIteratorPl::RemoteBindCCrIteratorPl(CControllablePlayer* player)
    : BindCCrIteratorPl(player, 2) {}
