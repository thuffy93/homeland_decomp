// A player (client): the common base of the local and remote players, with
// the creatures binding it. Placeholder names.
// NONMATCHING: draft, in progress.
#include "game/StateCCP.h"
#include "game/StateCMonster.h"
#include "game/Camera.h"
#include "game/main/CellArray.h"

extern const char* gCitizenNames[0x26C];
extern CellArray gObjectTable;
extern "C" {
int fn_3_28C38();                 // the number of players (CMyPlayer.cpp)
u8 fn_3_139D4(CameraField* field, f32 radius, const Vec3* to, void* at, int flags); // whether the ground is free
void fn_80008E84(Vec3* out, const Vec2* in); // (x, 0, y) (main.dol)
void fn_3_85EF8(CCreature* creature, int a, int b, s16 c); // (CCreature.cpp)
}
extern "C" const char* const lbl_3_rodata_26978; // the warning text (placeholder)

// One-pointer holders (unk_0385AC.cpp, unk_00CB2C.cpp).
struct PointerSlot {
    void Set(void* p);
    void* Get();

    void* mPtr;
};
struct CreatureRef {
    void Refresh();
    CCreature* mCreature;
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
struct BindIter {
    BindIter(BindList* list) : mList(list), mIndex(0) {}
    bool IsEnd() const { return mIndex >= mList->mCount; }
    const BindEntry& operator*() const { return (*mList)[mIndex]; }
    void operator++() {
        if (mIndex >= mList->mCount) {
            while (true) {
            }
        }
        mIndex++;
    }

    BindList* mList;
    int mIndex;
};

// The position of an entry (the end if absent).
static inline BindIter FindIter(BindList* list, BindEntry key) {
    BindIter it(list);
    for (; !it.IsEnd(); ++it) {
        BindEntry entry = *it;
        if (entry == key) {
            break;
        }
    }
    return it;
}

// A walk over a binder list that keeps the count it started with.
struct BindCursor {
    BindCursor(BindList* list) : mList(list), mIndex(0), mCount(list->mCount) {}
    bool IsEnd() const { return mIndex >= mCount; }
    const BindEntry& operator*() const {
        if (mIndex < 0 || mIndex >= mCount) {
            while (true) {
            }
        }
        return mList->mItems[mIndex];
    }
    void operator++() {
        if (mIndex >= mCount) {
            while (true) {
            }
        }
        mIndex++;
    }

    BindList* mList;
    int mIndex;
    int mCount;
};

// Walks the creatures binding a player (BindCCrIteratorPl.cpp).
class BindCCrIterator {
public:
    virtual u8 Done() = 0;
    virtual void Next() = 0;
    virtual CCreature* GetObject() const = 0;
};
class BindCCrIteratorPl : public BindCCrIterator {
public:
    virtual u8 Done();
    virtual void Next();
    virtual CCreature* GetObject() const;

    /* 0x4 */ CControllablePlayer* mPlayer;
    /* 0x8 */ s8 mIndex;
    /* 0xC */ int mKind;
};
class NearBindCCrIteratorPl : public BindCCrIteratorPl {
public:
    NearBindCCrIteratorPl(CControllablePlayer* player);
};

extern "C" {
CCreature* fn_8001983C(CellArray* table, u16 id); // the object with an ID (main.dol)
u8 fn_8001A830(void* rng, u8 lo, u8 hi);          // a random number in [lo, hi] (main.dol)
extern u8 lbl_801ACAA4[];                         // the game's random generator
}

BindIter RemoveBinder(CCreature* player, BindIter it); // fn_3_34894 (placeholder)
extern "C" void fn_3_34F54(CPlayer* player);         // (placeholder)
u8 HasBinderKind(CPlayer* player, int mask);          // fn_3_3464C (placeholder)
bool BindsMonster(CCreature* obj, CMonster* monster);

CPlayer::CPlayer(int id, int type, int a, int b, int c, int d, int e, s16 f)
    : CCreature(id, type, a, b, c, d, e, f) {
    mBinders.mCount = 0;
    m400 = 0;
    m402 = 0;
    mModel = new AppearanceCPlayer(this);
    if (!mModel) {
        while (true) {
        }
    }
    InitModel(unk2, 0);
    if (unk2 == 0) {
        while (true) {
        }
    }
    if (unk2 >= 0x26C) {
        while (true) {
        }
    }
    mLabel.SetText(gCitizenNames[unk2]);
    mWarn = 0;
}

void* CPlayer::operator new(unsigned long size) {
    if (fn_3_28C38() < 35) {
        return gObjectTable.Alloc(size);
    }
    return 0;
}

void CPlayer::VDC() {
    if (((CControllablePlayer*)this)->IsBusy()) {
        fn_3_34F54(this);
    }
    if (mWarn) {
        if (--mWarnTimer <= 0) {
            mWarnTimer = 150;
            mFloatText.ShowColored(lbl_3_rodata_26978, gFloatTextColor);
        }
    }
    CCreature::VDC();
}

void CPlayer::SetStats(int a, int b, s16 c) {
    fn_3_85EF8(this, a, b, c);
    if (c == -1) {
        mConditionMax = GetMaxHp();
        mPowerMax33A = GetMaxPower();
    }
}

u8 CPlayer::V58(Camera* camera, const Vec2* to) {
    f32 radius = mRadius;
    if (camera->GetField() && V5C()) {
        Vec3 at;
        fn_80008E84(&at, to);
        if (!fn_3_139D4(camera->GetField(), radius, &at, &mPos34, 0x20)) {
            return 0;
        }
    }
    return 1;
}

void CControllablePlayer::CancelInput() {
    if (!V74()) {
        PointerSlot it;
        for (it.Set(this); it.mPtr; ((CreatureRef*)&it)->Refresh()) {
            ((CCreature*)it.Get())->SetModelFlag(0);
        }
    }
}

u8 CControllablePlayer::IsBusy() {
    return HasBinderKind(this, 4);
}

bool PreBindsMonster(CCreature* obj, CMonster* monster) {
    BindEntry key = {0, 4};
    key.mId = monster->mBeamNode;
    return FindBinder(((CPlayer*)obj)->mBinders, key) >= 0;
}

void UpdatePreBind(CCreature* obj, CMonster* monster) {
    if (!monster) {
        while (true) {
        }
    }
    if (PreBindsMonster(obj, monster)) {
        BindEntry key = {0, 4};
        key.mId = monster->mBeamNode;
        RemoveBinder(obj, FindIter(&((CPlayer*)obj)->mBinders, key));
    }
}

u8 CPlayer::IsAlly(CCreature* other) {
    if (other->mType & 0x20) {
        return BindsMonster(this, (CMonster*)other);
    }
    return 0;
}

u8 CPlayer::V6C() {
    return HasBinderKind(this, 1);
}

bool BindsMonster(CCreature* obj, CMonster* monster) {
    BindEntry key = {0, 1};
    key.mId = monster->mBeamNode;
    return FindBinder(((CPlayer*)obj)->mBinders, key) >= 0;
}

// The number of creatures binding it from near.
u8 CPlayer::VA0() {
    u8 count = 0;
    for (BindCursor it(&mBinders); !it.IsEnd(); ++it) {
        BindEntry entry = *it;
        if (entry.mKind == 1) {
            count++;
        }
    }
    return count;
}

// A random creature binding the player from near.
CCreature* FindBindEscape(CControllablePlayer* player) {
    u8 count = player->VA0();
    if (count) {
        u8 pick = fn_8001A830(lbl_801ACAA4, 0, count - 1);
        NearBindCCrIteratorPl it = NearBindCCrIteratorPl(player);
        for (; !it.Done(); it.Next()) {
            if (!pick) {
                return it.GetObject();
            }
            pick--;
        }
        while (true) {
        }
    }
    return 0;
}

// Adds a creature binding the player from afar.
void CPlayer::VE8(CCreature* monster) {
    BindEntry key = {0, 2};
    key.mId = monster->mBeamNode;
    if (FindBinder(mBinders, key) < 0 && mBinders.mCount < 8) {
        mBinders.mItems[mBinders.mCount++] = key;
    }
}

// Removes a creature binding the player from afar.
void CPlayer::VEC(CCreature* monster) {
    BindEntry key = {0, 2};
    key.mId = monster->mBeamNode;
    BindIter it = FindIter(&mBinders, key);
    if (it.IsEnd()) {
        while (true) {
        }
    }
    int i = it.mIndex;
    mBinders.mCount--;
    for (; i < mBinders.mCount; i++) {
        mBinders.mItems[i].mId = mBinders.mItems[i + 1].mId;
        mBinders.mItems[i].mKind = mBinders.mItems[i + 1].mKind;
    }
}

// The creatures binding the player by any of the kinds in flags.
BinderList CPlayer::VA4(int flags) {
    BinderList list;
    for (BindCursor it(&mBinders); !it.IsEnd(); ++it) {
        BindEntry entry = *it;
        if (flags & entry.mKind) {
            BindEntry binder = mBinders[it.mIndex];
            list.Add(fn_8001983C(&gObjectTable, binder.mId));
        }
    }
    return list;
}

u8 HasBinderKind(CPlayer* player, int mask) {
    for (BindCursor it(&player->mBinders); !it.IsEnd(); ++it) {
        BindEntry entry = *it;
        if (mask & entry.mKind) {
            return 1;
        }
    }
    return 0;
}
