// An account player on the host (alone and server): a player with an
// account (money), a look, its jump slots, its pending script request and
// the request replies from the clients. Placeholder names.
// NONMATCHING: a draft; many functions are not written yet. The layout is in
// game/SCreature.h (class SAccountPlayer).
#include "game/StateS.h"
#include "game/HostMsg.h"
#include "game/main/mpsStream.h"

// Unreferenced file statics (as in AppearanceCCreature).
static u32 sRed = 0xA40025FF;
static u32 sYellow = 0xFFD63FFF;
static u32 sGreen = 0x67CC67FF;
static u8 sUnkC = 1;
static f64 sUnk10 = 3.0;
static f64 sUnk18 = 0.5;
#include "game/ServerPtmf.h"

extern "C" {
void* memcpy(void* dst, const void* src, u32 n);
char* strcpy(char* dst, const char* src);
}

void* FindScriptClass(void* table, const char* name);
void ScriptInit(void* self, void* cls, SCreature* owner);
extern void* gScriptClasses;

// Request replies (Req147768.cpp).
void AskRecord(Request* r, void* record);
void ReplyInt149110(Request* r, int value);
void ReplyText(Request* r, int id, const char* text);
void ReplyList(Request* r, u8 count, u16* ids, int a);
void ReplyObjects(Request* r, u8 count, u16* ids, int a);
void ReplyU814937C(Request* r, int value);
void ReplyU81493C8(Request* r, int value);
void ReplyInt149414(Request* r, int value);
void ReplyInt149610(Request* r, int value);
void ReplyObject(Request* r, int id);
// (ReplyOne takes only the request; the caller passes the player's ID too.)
extern "C" void ReplyOne__FP7Request(Request* r, u16 id);

void GiftPrepare(SCreature* owner); // alone 0xF526C (placeholder)

// Other lanes' functions, by address name.
#ifdef MODULE_SERVER
#define PlayerInit490 fn_4_E7110
#define AccountOf fn_4_74FAC
#else
#define PlayerInit490 fn_2_223B8
#define AccountOf fn_2_110D74
#endif
extern "C" {
void PlayerInit490(void* p, SCreature* owner, int a); // the object at SPlayer+0x490 (placeholder)
struct AccountData* AccountOf(SItem* item);           // the account behind the player's item (placeholder)
}

// The account data (placeholder).
struct AccountData {
    u8 unk0[0x14];
    int mMoney;
};

// Incoming request replies (message layouts; placeholder names).
struct MsgByte {
    u8 unk0[2];
    u8 mValue;
};
struct MsgU16 {
    u8 unk0[2];
    u16 mValue;
};
struct MsgInt {
    u8 unk0[4];
    int mValue;
};
struct MsgText {
    u8 unk0[4];
    int mId;
    char mText[1];
};
struct MsgList {
    u8 unk0[2];
    u8 mCount;
    u8 unk3;
    u16 mIds[10];
    int m18;
};
struct MsgTarget {
    u8 unk0[4];
    int mId;
    u8 unk8[4];
    u8 mData[1];
};

SAccountPlayer::SAccountPlayer(int a, const u8* look, int b, const char* name)
    : SPlayer(0x8011, a, name), mRequest(this) {
    m5B8 = b;
    if (!m4C8) {
        HANG();
    }
    mAccount = AccountOf(m4C8);
    m5C0 = 0;
    m5C4 = 0;
    m5C6 = 0;
    m620 = -1;
    m622 = -1;
    m624 = 0;
    mJumpCost = 0;
    mJumpItem = 0xFFFF;
    m62C = 0;
    if (look) {
        for (int i = 0; i < 4; i++) {
            mLook[i] = look[i];
        }
    } else {
        for (int i = 0; i < 4; i++) {
            mLook[i] = 0xFF;
        }
    }
    m634 = 0;
    PlayerInit490(m490, this, 0);
    ScriptInit(&mScriptObj, FindScriptClass(&gScriptClasses, "Player"), this);
    for (int i = 0; i < 3; i++) {
        mCallbacks[i].mFunc = 0;
        mCallbacks[i].mArg = 0;
    }
    m65C = 0;
    m65D = 0;
    ClearSlots();
    ClearBusy();
}

SAccountPlayer::~SAccountPlayer() {
    mActionStates.Change(0);
}

void SAccountPlayer::SetJumpCost(s16 cost) {
    mJumpCost = cost;
}

void SAccountPlayer::SetJumpItem(u16 netId) {
    mJumpItem = netId;
}

u8 SAccountPlayer::CanJumpTo(SCreature* other) {
    return HasSlot(other->mId);
}

u8 SAccountPlayer::FreeSlotOf(SCreature* other, u8 show) {
    return FreeSlot(other->mId, show);
}

void SAccountPlayer::ClearSlots() {
    for (int i = 0; i < ACCOUNT_SLOTS; i++) {
        mSlots[i] = 0xFFFF;
    }
}

u8 SAccountPlayer::HasSlot(u16 id) {
    for (int i = 0; i < ACCOUNT_SLOTS; i++) {
        if (mSlots[i] == id) {
            return 1;
        }
    }
    return 0;
}

void SAccountPlayer::V154(u8* out) {
    memcpy(out, mLook, 4);
}

void SAccountPlayer::SetLook(const u8* look) {
    memcpy(mLook, look, 4);
}

void SAccountPlayer::V94() {
    SPlayer::V94();
    UpdateBusy();
    UpdateHome();
}

#ifndef MODULE_SERVER
void SAccountPlayer::SetName(const char* name) {
    strcpy(mName, name);
    NameChanged(name);
}

extern int lbl_804D6DA4;
extern char lbl_8017CCD0[];

const char* SAccountPlayer::GetName() {
    if (lbl_804D6DA4 == 0) {
        return lbl_8017CCD0;
    }
    return mName;
}
#endif

void SAccountPlayer::Escape() {
    if (!ShowGift()) {
        SPlayer::Escape();
    }
}

int SAccountPlayer::GetMoney() {
    return mAccount->mMoney;
}

void SAccountPlayer::OnHpZero() {
    SPlayer::OnHpZero();
}

void SAccountPlayer::OnDying() {
    HANG();
}

void SAccountPlayer::VB0(int side, SCreature* other) {
    GiftPrepare(other);
}

void SAccountPlayer::SetHomePoint() {
    m610.Set(mZone->MapId(), &mPos);
}

void SAccountPlayer::SetPending(void* p) {
    if (m4EC) {
        HANG();
    }
    m4EC = p;
}

void SAccountPlayer::CallEscape() {
    Escape();
}

void SAccountPlayer::Nop41C() {
}

void SAccountPlayer::ClearPending() {
    m4EC = 0;
    if (mZone) {
        Arrive();
    } else {
        m65C = 1;
    }
}

void SAccountPlayer::SetLeft() {
    m65D = 1;
}

void SAccountPlayer::DropCallbacks() {
    for (int i = 0; i < 3; i++) {
        mCallbacks[i].mFunc = 0;
        mCallbacks[i].mArg = 0;
    }
    RequestDropped(&mRequest);
}

void SAccountPlayer::V14C() {
    DropCallbacks();
    SCreature::V14C();
}

void SAccountPlayer::Ask(void* record) {
    AskRecord(&mRequest, record);
}

SCreature* SAccountPlayer::GetHandsLeader() {
    return m62C;
}

SCreature* SAccountPlayer::Partner() {
    SCreature* c = m62C;
    if (!c) {
        return 0;
    }
    if (c->mFlags48 & 8) {
        return 0;
    }
    return c;
}

void SAccountPlayer::ClearPartner() {
    if (!m62C) {
        HANG();
    }
    m62C = 0;
}

void* SAccountPlayer::V88() {
    return m5B4;
}

void SAccountPlayer::SetBusy(SCreature* by, s16 busy) {
    if (by) {
        m660 = by->mId;
    } else {
        m660 = 0xFFFF;
    }
    mBusy = busy;
}

void SAccountPlayer::ClearBusy() {
    mBusy = -1;
    m660 = 0xFFFF;
}

void SAccountPlayer::SetBusyDone() {
    ClearBusy();
    mBusy = -2;
    m660 = 0xFFFF;
}

void SAccountPlayer::Flee() {
    EscapeIfFleeing();
}

void SAccountPlayer::Recv11F(const MsgInt* msg) {
    ReplyInt149110(&mRequest, msg->mValue);
}

void SAccountPlayer::Recv120(const MsgText* msg) {
    ReplyText(&mRequest, msg->mId, msg->mText);
}

void SAccountPlayer::Recv124(MsgList* msg) {
    ReplyList(&mRequest, msg->mCount, msg->mIds, msg->m18);
}

void SAccountPlayer::Recv125(MsgList* msg) {
    ReplyObjects(&mRequest, msg->mCount, msg->mIds, msg->m18);
}

void SAccountPlayer::Recv126(const MsgByte* msg) {
    ReplyU814937C(&mRequest, msg->mValue);
}

void SAccountPlayer::Recv127(const MsgByte* msg) {
    ReplyU81493C8(&mRequest, msg->mValue);
}

void SAccountPlayer::Recv128(const MsgInt* msg) {
    ReplyInt149414(&mRequest, msg->mValue);
}

void SAccountPlayer::Recv12C(const void* msg) {
    ReplyInt149610(&mRequest, 0);
}

void SAccountPlayer::Recv12D(const MsgU16* msg) {
    ReplyObject(&mRequest, msg->mValue);
}

void SAccountPlayer::Recv12E(const void* msg) {
    ReplyOne__FP7Request(&mRequest, mId);
}

void SAccountPlayer::Recv12F(const void* msg) {
    SetLeft();
}

void SAccountPlayer::Recv130(const void* msg) {
}

void SAccountPlayer::Recv131(const MsgInt* msg) {
    SpendMoney(msg->mValue, 1);
}

void SAccountPlayer::Recv134(const void* msg) {
}

void SAccountPlayer::Recv135(const MsgByte* msg) {
    SetLookPart(msg->mValue, 1);
}

void SAccountPlayer::Recv118(const MsgTarget* msg) {
    Target(msg->mId, msg->mData);
}

void SAccountPlayer::Recv11D(const void* msg) {
    mZone != 0;
}

void SAccountPlayer::Recv11E(const void* msg) {
    mZone != 0;
}

void SAccountPlayer::Recv136(const void* msg) {
    if (m165) {
        EndActing(1);
    }
}

void SAccountPlayer::Recv137(const void* msg) {
    SetLeft();
}

SAccountPlayer* ToAccountPlayer(SCreature* creature) {
    if (creature->mType == 0x8011) {
        return (SAccountPlayer*)creature;
    }
    HANG();
}

void SAccountPlayer::Nop89C() {
}

void* SAccountPlayer::V8C() {
    return m5B4;
}

u8 SAccountPlayer::V150() {
    return m4EC != 0;
}
