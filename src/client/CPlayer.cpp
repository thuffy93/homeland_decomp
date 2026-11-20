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
}
extern "C" const char* const lbl_3_rodata_26978; // the warning text (placeholder)
extern "C" const char* const lbl_3_rodata_26910; // the text shown when the player is freed (placeholder)
extern "C" const u32 lbl_3_rodata_367D0;         // its colour (placeholder)
extern const char* gMsgMonsterEscaped;
const char* AbioName(int id); // a technique's name (CAbio.cpp)
extern "C" void fn_800087E0(f32* angle, const Vec2* from, const Vec2* to);
extern "C" void fn_8002A3F8(int sound, const Vec3& pos, u8 volume, s16 a, u8 attenuate);
extern "C" void fn_3_203F0(CCreature* creature, int a); // (CCreature.cpp)
extern "C" {
void fn_8000C728(void* log, const char* text, int a); // adds a line to the message log (main.dol)
extern void* lbl_804D6FB8;                            // the message log
u8 fn_3_871F0(CCreature* creature, Camera* camera, const Vec2* pos, int level);
void fn_3_3D8C0(void* motion);    // (placeholder)
void fn_3_2070C(CCreature* creature); // (CCreature.cpp)
void fn_3_176C0(CCreature* creature); // the camera follows the local player (placeholder)
int sprintf(char* buf, const char* format, ...);
extern const char* const lbl_3_rodata_26C90; // "learned %s" (placeholder)
extern const char* const lbl_3_rodata_2697C;
extern const char* const lbl_3_rodata_26980;
extern const char* const lbl_3_rodata_26984;
extern const char* const lbl_3_rodata_26988;
extern const char* const lbl_3_rodata_2698C;
extern const char* const lbl_3_rodata_26990;
extern const char* const lbl_3_rodata_26994;
extern const char* const lbl_3_rodata_26998;
extern const char* const lbl_3_rodata_2699C;
extern const char* const lbl_3_rodata_269A0;
extern const char* const lbl_3_rodata_269A4;
extern const char* const lbl_3_rodata_269A8;
extern const char* const lbl_3_rodata_269AC;
extern const char* const lbl_3_rodata_269B0;
extern const char* const lbl_3_rodata_269B4;
}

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

// Adds an entry unless present or the list is full.
static inline bool AddBinder(BindList& list, BindEntry key) {
    if (FindBinder(list, key) >= 0) {
        return false;
    }
    if (list.mCount < 8) {
        list.mItems[list.mCount++] = key;
        return true;
    }
    return false;
}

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
class RemoteBindCCrIteratorPl : public BindCCrIteratorPl {
public:
    RemoteBindCCrIteratorPl(CControllablePlayer* player);
};

extern "C" {
CCreature* fn_8001983C(CellArray* table, u16 id); // the object with an ID (main.dol)
u8 fn_8001A830(void* rng, u8 lo, u8 hi);          // a random number in [lo, hi] (main.dol)
extern u8 lbl_801ACAA4[];                         // the game's random generator
}

BindIter RemovePreBinder(CCreature* player, BindIter it); // fn_3_34894 (placeholder)
BindIter RemoveNearBinder(CCreature* player, BindIter it); // fn_3_34C40 (placeholder)
extern "C" void fn_3_83E94(); // (unk_083xxx)
extern "C" void fn_3_34F54(CPlayer* player);         // (placeholder)
u8 HasBinderKind(CPlayer* player, int mask);          // fn_3_3464C (placeholder)
void ReleasePreBinders(CPlayer* player);              // fn_3_34E90 (placeholder)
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
    ApplyStats(a, b, c);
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
        RemovePreBinder(obj, FindIter(&((CPlayer*)obj)->mBinders, key));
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
    AddBinder(mBinders, key);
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
    mBinders.Erase(it.mIndex);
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

// A monster starts binding the player from near: the player walks to it
// unless busy.
void AddPreBinder(CCreature* obj, CMonster* monster, const Vec2* to, const f32* angle, u8 slow) {
    CPlayer* player = (CPlayer*)obj;
    if (!monster) {
        while (true) {
        }
    }
    if (PreBindsMonster(player, monster)) {
        while (true) {
        }
    }
    u8 move = 0;
    if (!((CControllablePlayer*)player)->IsBusy() && !player->V6C()) {
        move = 1;
    }
    BindEntry key = {0, 4};
    key.mId = monster->mBeamNode;
    if (AddBinder(player->mBinders, key)) {
        if (move) {
            player->mMoveTo = *to;
            player->mMover.Start(player, &player->mMoveTo, angle, 1, 0, !slow, 2.0f);
        }
        player->VE0(monster);
    }
}

BindIter RemovePreBinder(CCreature* obj, BindIter it) {
    CPlayer* player = (CPlayer*)obj;
    BindEntry entry = (*it.mList)[it.mIndex];
    if (entry.mKind != 4) {
        while (true) {
        }
    }
    BindEntry binder = (*it.mList)[it.mIndex];
    CMonster* monster = (CMonster*)fn_8001983C(&gObjectTable, binder.mId);
    if (it.mIndex >= it.mList->mCount) {
        while (true) {
        }
    }
    int index = it.mIndex;
    player->mBinders.Erase(index);
    monster->EndPreBind();
    player->VE4(monster);
    BindIter next(&player->mBinders);
    next.mIndex = index;
    return next;
}

// A monster binds the player.
void CPlayer::VF0(CCreature* other) {
    CPlayer* player = this;
    CMonster* monster = (CMonster*)other;
    if (!monster) {
        while (true) {
        }
    }
    if (BindsMonster(player, monster) || PreBindsMonster(player, monster)) {
        return;
    }
    BindEntry key = {0, 1};
    key.mId = monster->mBeamNode;
    if (AddBinder(player->mBinders, key)) {
        monster->StartBind();
    }
    fn_3_83E94();
}

void UpdateBind(CCreature* obj, CMonster* monster) {
    if (!monster) {
        while (true) {
        }
    }
    if (PreBindsMonster(obj, monster)) {
        UpdatePreBind(obj, monster);
    } else {
        BindEntry key = {0, 1};
        key.mId = monster->mBeamNode;
        RemoveNearBinder(obj, FindIter(&((CPlayer*)obj)->mBinders, key));
    }
}

BindIter RemoveNearBinder(CCreature* obj, BindIter it) {
    CPlayer* player = (CPlayer*)obj;
    if (it.mIndex >= it.mList->mCount) {
        while (true) {
        }
    }
    BindEntry entry = (*it.mList)[it.mIndex];
    if (entry.mKind != 1) {
        while (true) {
        }
    }
    BindEntry binder = (*it.mList)[it.mIndex];
    CMonster* monster = (CMonster*)fn_8001983C(&gObjectTable, binder.mId);
    if (it.mIndex >= it.mList->mCount) {
        while (true) {
        }
    }
    int index = it.mIndex;
    player->mBinders.Erase(index);
    if (!player->V6C()) {
        player->VF8();
        fn_3_83E94();
    }
    monster->EndBind();
    BindIter next(&player->mBinders);
    next.mIndex = index;
    return next;
}

void CPlayer::VF4() {
    ReleasePreBinders(this);
    for (BindIter it(&mBinders); !it.IsEnd();) {
        BindEntry entry = *it;
        if (entry.mKind == 1) {
            it = RemoveNearBinder(this, it);
        } else {
            ++it;
        }
    }
    if (V6C()) {
        while (true) {
        }
    }
}

void ReleasePreBinders(CPlayer* player) {
    for (BindIter it(&player->mBinders); !it.IsEnd();) {
        BindEntry entry = *it;
        if (entry.mKind == 4) {
            it = RemovePreBinder(player, it);
        } else {
            ++it;
        }
    }
}

// Drops the pre-binders that have stopped walking.
extern "C" void fn_3_34F54(CPlayer* player) {
    if (player->mMoving) {
        return;
    }
    for (BindIter it(&player->mBinders); !it.IsEnd(); ++it) {
        BindEntry entry = *it;
        if (entry.mKind == 4) {
            BindEntry binder = *it;
            CMonster* monster = (CMonster*)fn_8001983C(&gObjectTable, binder.mId);
            if (!monster) {
                while (true) {
                }
            }
            if (!monster->mMoving) {
                BindEntry key = {0, 4};
                key.mId = monster->mBeamNode;
                player->mBinders.Remove(key);
                player->VF0(monster);
            }
        }
    }
}

void CPlayer::VA8() {
    if (!(unk48 & 2)) {
        mFloatText.unk90 = 7;
        u32 color = lbl_3_rodata_367D0;
        mFloatText.Show(lbl_3_rodata_26910, &color);
        fn_8002A3F8(0x9D, GetPosition(), 100, 0, 1);
    }
    CCreature::VA8();
}

// Runs from a monster to to.
void CPlayer::VB0(const Vec2* to) {
    f32 angle;
    fn_800087E0(&angle, &mPos, to);
    mMover.Start(this, to, &angle, 1, 0, 0, 1.0f);
    mFloatText.ShowColored(gMsgMonsterEscaped, gFloatTextColor);
}

u8 CPlayer::V70() {
    return HasBinderKind(this, 2);
}

bool HoldsMonster(CCreature* obj, CMonster* monster) {
    BindEntry key = {0, 2};
    key.mId = monster->mBeamNode;
    return FindBinder(((CPlayer*)obj)->mBinders, key) >= 0;
}

RemoteBindCCrIteratorPl RemoteBinders(CControllablePlayer* player) {
    return RemoteBindCCrIteratorPl(player);
}

// Stops all motion.
void StopMotion(CPlayer* player) {
    if (player->mMotions.mCurrent) {
        player->mMotions.mCurrent->Exit(player->mMotions.mOwner);
    }
    player->mMotions.mCurrent = 0;
    player->mHeight = 0.0f;
    player->mMover.Stop(player);
}

void ResetControl(CPlayer* player, int a) {
    if (!player->V74()) {
        player->SetControl(0, 0, 0, 0);
        PointerSlot it;
        for (it.Set(player); it.mPtr; ((CreatureRef*)&it)->Refresh()) {
            CCreature* c = (CCreature*)it.Get();
            if ((c->mType & 0x10) || ((c->mType & 0x40) && (c->mFlags23 & 0x20))) {
                fn_3_203F0(c, a);
            }
        }
    }
}

void CPlayer::VBC() {
    if (mModel) {
        delete mModel;
        mModel = 0;
    }
    mModel = new AppearanceCPlayer(this);
    if (!mModel) {
        while (true) {
        }
    }
}

// Changes a part of a player's model while it is disguised (reaction 0x21).
void CCreature::SetPart(int slot, int part) {
    if (mReaction.mKind == 0x21) {
        ((AppearanceCPlayer*)mModel)->SetMotionModel(slot, part);
    }
}

void CPlayer::VFC(const f32* angle) {
    mWarn = 1;
    mWarnTimer = 0;
    if (!(mFlags23 & 0x10)) {
        mFacing = *angle;
    }
    if (!V78()) {
        ((AppearanceCPlayer*)mModel)->Hold(1);
    }
}

// Lets go of a held monster, saying why.
void CPlayer::V100(int reason) {
    CPlayer* player = this;
    player->mWarn = 0;
    ((AppearanceCPlayer*)player->mModel)->Release();
    switch (reason) {
    case 1:
        player->mFloatText.ShowColored(lbl_3_rodata_26984, gFloatTextColor);
        break;
    case 2:
        player->mFloatText.ShowColored(lbl_3_rodata_26988, gFloatTextColor);
        break;
    case 12:
        player->mFloatText.ShowColored(lbl_3_rodata_2698C, gFloatTextColor);
        break;
    case 13:
        player->mFloatText.ShowColored(lbl_3_rodata_26990, gFloatTextColor);
        break;
    case 3:
        player->mFloatText.ShowColored(lbl_3_rodata_26994, gFloatTextColor);
        break;
    case 14:
        player->mFloatText.ShowColored(lbl_3_rodata_269AC, gFloatTextColor);
        break;
    case 15:
        player->mFloatText.ShowColored(lbl_3_rodata_269AC, gFloatTextColor);
        break;
    case 5:
        player->mFloatText.ShowColored(lbl_3_rodata_269B0, gFloatTextColor);
        break;
    case 4:
        player->mFloatText.ShowColored(lbl_3_rodata_2697C, gFloatTextColor);
        if (player->mType == 0x4011) {
            fn_8000C728(lbl_804D6FB8, lbl_3_rodata_26998, 1);
        }
        break;
    case 6:
        player->mFloatText.ShowColored(lbl_3_rodata_26980, gFloatTextColor);
        break;
    case 7:
        player->mFloatText.ShowColored(lbl_3_rodata_26988, gFloatTextColor);
        if (player->mType == 0x4011) {
            fn_8000C728(lbl_804D6FB8, lbl_3_rodata_2699C, 1);
        }
        break;
    case 8:
        player->mFloatText.ShowColored(lbl_3_rodata_269A0, gFloatTextColor);
        break;
    case 9:
        player->mFloatText.ShowColored(lbl_3_rodata_26988, gFloatTextColor);
        if (player->mType == 0x4011) {
            fn_8000C728(lbl_804D6FB8, lbl_3_rodata_269A4, 1);
        }
        break;
    case 10:
        player->mFloatText.ShowColored(lbl_3_rodata_26988, gFloatTextColor);
        if (player->mType == 0x4011) {
            fn_8000C728(lbl_804D6FB8, lbl_3_rodata_269A8, 1);
        }
        break;
    case 11:
        player->mFloatText.ShowColored(lbl_3_rodata_2697C, gFloatTextColor);
        if (player->mType == 0x4011) {
            fn_8000C728(lbl_804D6FB8, lbl_3_rodata_269B4, 1);
        }
        break;
    }
}

u8 CPlayer::VCC() {
    u8 level = 0;
    if (fn_3_871F0(this, &gCamera, &mPos, 2)) {
        level = 3;
    } else if (fn_3_871F0(this, &gCamera, &mPos, 1)) {
        level = 2;
    } else if (fn_3_871F0(this, &gCamera, &mPos, 0)) {
        level = 1;
    }
    return level;
}

void CPlayer::V108() {
}

void CPlayer::V10C() {
    fn_3_3D8C0(m3AC);
    mFlags21 &= ~0x10;
    mFlags22 &= ~0x4;
    mFlags21 &= ~0x20;
}

// Shows an icon over the player (0xFFFF: none).
extern "C" void fn_3_35ACC(CCreature* player, u16 id) {
    Balloon* balloon = player->GetBalloon();
    if (id == 0xFFFF) {
        balloon->ClearIcon();
    } else {
        balloon->AddIcon(id);
    }
}

// Shows icons over the player, up to a zero.
extern "C" void fn_3_35B14(CCreature* player, const u16* ids) {
    Balloon* balloon = player->GetBalloon();
    for (int i = 0; ids[i]; i++) {
        if (ids[i] == 0xFFFF) {
            balloon->ClearIcon();
        } else {
            balloon->AddIcon(ids[i]);
        }
    }
}

// The player's position (message 0x203).
struct MsgPosition {
    u8 unk0[4];
    Vec2 mPos;
    f32 mAngle;
};
extern "C" void fn_3_35B80(CPlayer* player, const MsgPosition* msg) {
    player->mPos = msg->mPos;
    if (!(player->mFlags23 & 0x10)) {
        player->mFacing = msg->mAngle;
    }
    if (!(player->mFlags23 & 0x10)) {
        player->mFacing2E8 = player->mFacing;
    }
    fn_3_2070C(player);
    if (player->mType == 0x4011) {
        f32 x = player->mPos.x;
        f32 z = player->mPos.y;
        AppearanceCCreature* model = player->mModel;
        CameraFollow* follow = &gCamera.mFollow;
        f32 ground = player->GroundHeight();
        Vec3 pos = model->Position();
        f32 y = pos.y - ground;
        if (follow->mMode != 3) {
            *(f32*)&follow->unkD8 = x;
            follow->mGroundFallback = y;
            *(f32*)&follow->unkE0 = z;
        }
        fn_3_176C0(player);
    }
}

// A technique learned or forgotten (message 0x204).
struct MsgTechnique {
    u8 unk0[2];
    s8 mForget;
    u8 mId;
};
extern "C" void fn_3_35C84(CControllablePlayer* player, const MsgTechnique* msg) {
    if (!msg->mForget) {
        char buf[0x100];
        sprintf(buf, lbl_3_rodata_26C90, AbioName(msg->mId));
        player->mFloatText.unk90 = 0;
        u32 color = gFloatTextColor;
        player->mFloatText.Show(buf, &color);
    }
    bool local = false;
    if (player->mType == 0x4011 || player->mType == 0x4012) {
        local = true;
    }
    if (local) {
        u8 id = msg->mId;
        u8 ok;
        if (msg->mForget) {
            ok = player->mTechs.Remove(1, &id);
        } else {
            ok = player->mTechs.Add(1, &id);
        }
        player->mTechsShown = player->mTechs;
        if (!ok) {
            while (true) {
            }
        }
    }
}

// Techniques learned or forgotten (message 0x205).
struct MsgTechniques {
    u8 unk0[2];
    s8 mForget;
    s8 mCount;
    u8 mIds[0x2E];
    s8 mAnnounce;
};
extern "C" void fn_3_35DCC(CControllablePlayer* player, const MsgTechniques* msg) {
    if (msg->mAnnounce && !msg->mForget) {
        FloatText* text = &player->mFloatText;
        for (int i = 0; i < msg->mCount; i++) {
            char buf[0x100];
            sprintf(buf, lbl_3_rodata_26C90, AbioName(msg->mIds[i]));
            text->ShowColored(buf, gFloatTextColor);
        }
    }
    bool local = false;
    if (player->mType == 0x4011 || player->mType == 0x4012) {
        local = true;
    }
    if (local) {
        if (msg->mForget) {
            player->mTechs.Remove(msg->mCount, msg->mIds);
        } else {
            player->mTechs.Add(msg->mCount, msg->mIds);
        }
        player->mTechsShown = player->mTechs;
    }
}
