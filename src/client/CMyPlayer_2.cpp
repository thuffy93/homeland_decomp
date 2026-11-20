// CMyPlayer: the local player.
// NONMATCHING: draft, in progress.
#include "game/StateCCP.h"
#include "game/Item.h"
#include "game/common.h"
#include "game/RelMenu.h"
#include "game/RelFrame.h"
#include "game/NetMsg.h"
#include "game/Camera.h"
#include "game/StateCC.h"
extern "C" char* strcpy(char* dst, const char* src);

extern "C" {
struct LocalPlayers;
LocalPlayers* fn_3_37ADC(int a);                                  // the local player list (unk_037A84)
void fn_3_37C1C(LocalPlayers* list, CControllablePlayer* player); // adds a player
void fn_3_37C44(LocalPlayers* list, CControllablePlayer* player); // removes a player
void* fn_80015538(int player);                                    // a player's menu stack (main.dol)
void fn_80015854(void* stack);                                    // closes its menus (main.dol)
const char* fn_80006B54();                                        // the player's name (main.dol)
void fn_3_9E374(void* object);                                    // (placeholder)
void fn_3_30244(CMyPlayer* player);
int fn_3_2BE9C(int id);
int fn_3_2BEF4(int id);
int fn_3_2BF4C(int id);
int fn_3_2BFA4(int id);
int fn_3_2BFFC(int id);
int fn_3_2C054(int id);
int fn_3_2C0A8(int id);
int fn_3_2C0FC(int id);
int fn_3_2C12C(CMyPlayer* player, int (*stat)(int id));
}

// File statics common to many units; sUnkC is a pad channel here.
static u32 sRed = 0xA40025FF;
static u32 sYellow = 0xFFD63FFF;
static u32 sGreen = 0x67CC67FF;
static u8 sUnkC = 1;
static f64 sUnk10 = 3.0;
static f64 sUnk18 = 0.5;

// Three item slots (unk_05C09C).
struct SlotArray3 {
    void Clear();
    void Set(int i, void* p);
    void* Get(int i);

    void* mSlots[3];
};

// The backpack (CBackpack.cpp).
class CBackpack : public CItem {
public:
    CBackpack(u16 netId, int id);
};

// A point on the screen (placeholder).
struct ScreenPoint {
    ScreenPoint(s16 x, s16 y) : x(x), y(y) {}
    s16 x, y;
};

// A pool of 0x504 bytes (placeholder).
struct Pool504 {
    Pool504() : mUsed(0) {}
    u8 mBuf[0x504];
    int mUsed;
};

static ScreenPoint sCenter(320, 160);
static ScreenPoint sCenter2(320, 160);
static Pool504 sPool;
static u8 sPoolEnd[4];

static inline SlotArray3* SlotsOf(CMyPlayer* p) {
    return (SlotArray3*)p->mSlots;
}

CMyPlayer::CMyPlayer(int id, int a, int b, int c, int d, int e, s16 f, u8 level, int exp, int techs)
    : CControllablePlayer(id, 0x4011, a, b, c, d, e, f, (const u8*)techs) {
    m710 = 0;
    unk72C = 1;
    unk72D = 0;
    m764 = 0;
    m768 = 0;
    m788 = sPool.mBuf;
    m78C = sPoolEnd;
    SlotsOf(this)->Clear();
    m79C = 0;
    for (int i = 0; i < 3; i++) {
        m7A0[i] = 0;
    }
    mIdleTimer = 300;
    mExp = exp;
    *(int*)((u8*)this + 0x340) = mExp;
    mLevel = level;
    *((u8*)this + 0x346) = mLevel;
    ApplyStats();
    mConditionMax = GetMaxHp();
    mPowerMax33A = GetMaxPower();
    m7A6 = 0;
    mBindersDown = 0;
    SetInputMode(sUnkRelPrefixData[0x24]);
    fn_3_37C1C(fn_3_37ADC(0), this);
    mBag = (PlayerBag*)new CBackpack(0xFFFF, 0);
    if (!mBag) {
        while (true) {
        }
    }
    mMoney = 0;
    m6FB = 90;
    mLabel.SetText(GetName());
    *(int*)&mLabel = 20;
    fn_3_30244(this);
    mMenu = fn_80015538(0);
    mRemoteMenu = fn_80015538(2);
    mMenu724 = fn_80015538(3);
    mLevelUpTimer = 0;
    mLevelUp = 0;
    m718 = 0;
    m77C = 0;
    m780 = 0;
    m782 = 0;
    m728 = 0;
    mTimeoutShown = 0;
    mTimeoutClosed = 0;
}

void CMyPlayer::V90() {
    fn_80015854(mMenu724);
    if (unk72D) {
        fn_3_9E374(&unk72C);
    }
    if (mBag) {
        delete (CItem*)mBag;
        mBag = 0;
    }
    fn_3_37C44(fn_3_37ADC(0), this);
    CControllablePlayer::V90();
}

const char* CMyPlayer::GetName() {
    return fn_80006B54();
}

// An item's equipment stats, as laid out in gItemTable (placeholder names).
struct ItemStats {
    /* 0x00 */ u8 unk0[6];
    /* 0x06 */ s16 m6;
    /* 0x08 */ s16 m8;
    /* 0x0A */ s8 mA;
    /* 0x0B */ s8 mB;
    /* 0x0C */ s8 mC;
    /* 0x0D */ s8 mD;
    /* 0x0E */ s8 mE;
    /* 0x0F */ s8 mF;
    /* 0x10 */ u8 unk10[8];
};

static inline void CheckItem(int id) {
    if (id < 1 || id > 0x75) {
        while (true) {
        }
    }
}
#define STAT(id, f) (CheckItem(id), ((const ItemStats*)gItemTable)[(id) - 1].f)

int CMyPlayer::V1C() {
    return fn_3_2C12C(this, fn_3_2BE9C);
}

extern "C" int fn_3_2BE9C(int id) {
    return STAT(id, mD);
}

int CMyPlayer::V20() {
    return fn_3_2C12C(this, fn_3_2BEF4);
}

extern "C" int fn_3_2BEF4(int id) {
    return STAT(id, mE);
}

int CMyPlayer::V24() {
    return fn_3_2C12C(this, fn_3_2BF4C);
}

extern "C" int fn_3_2BF4C(int id) {
    return STAT(id, mA);
}

int CMyPlayer::V28() {
    return fn_3_2C12C(this, fn_3_2BFA4);
}

extern "C" int fn_3_2BFA4(int id) {
    return STAT(id, mB);
}

int CMyPlayer::V2C() {
    return fn_3_2C12C(this, fn_3_2BFFC);
}

extern "C" int fn_3_2BFFC(int id) {
    return STAT(id, mC);
}

int CMyPlayer::V30() {
    return fn_3_2C12C(this, fn_3_2C054);
}

extern "C" int fn_3_2C054(int id) {
    return STAT(id, m6);
}

int CMyPlayer::V34() {
    return fn_3_2C12C(this, fn_3_2C0A8);
}

extern "C" int fn_3_2C0A8(int id) {
    return STAT(id, m8);
}

int CMyPlayer::V38() {
    return fn_3_2C12C(this, fn_3_2C0FC);
}

extern "C" int fn_3_2C0FC(int id) {
    return STAT(id, mF);
}

// Sums one stat over the equipped items.
extern "C" int fn_3_2C12C(CMyPlayer* player, int (*stat)(int id)) {
    int sum = 0;
    for (int i = 0; i < 3; i++) {
        Item* item = player->GetEquipped(i);
        if (item) {
            sum += stat(item->mId);
        }
    }
    return sum;
}

void CMyPlayer::V98(int a, int b) {
    CCreature::V98(a, b);
    if (GetInputMode() != 7) {
        if (mLevelUpTimer == 0) {
            mLevelFrom = a;
        }
        mLevelUpTimer = 50;
        mLevelTo = b;
    }
}

Item* CMyPlayer::GetEquipped(int slot) {
    return (Item*)SlotsOf(this)->Get(slot);
}

// MenuLevelUp_Strategy.cpp.
class MenuLevelUp : public Menu {
public:
    MenuLevelUp(MenuStack* stack);
    void SetLevel(u8 level);

    /* 0x10 */ u8 unk10[0x10];
    /* 0x20 */ u8 mFrom;
};

// The level-up handler calls this through its own view of the player.
class CMenuOwner : public CCreature {
public:
    void UnlockMenus();
};

void CMenuOwner::UnlockMenus() {
    CMyPlayer* p = (CMyPlayer*)this;
    p->mLevelUp = 0;
    ((u8*)p->mMenu)[0x84] = 1;
}

extern "C" void fn_3_2C220(CMyPlayer* p) {
    p->mLevelUpTimer = 0;
}

// Opens the level-up window once the delay runs out.
extern "C" void fn_3_2C22C(CMyPlayer* p) {
    if (p->mLevelUpTimer >= 1 && !p->unk48) {
        p->mLevelUpTimer--;
        if (p->mLevelUpTimer == 0) {
            u8 from = p->mLevelFrom;
            u8 to = p->mLevelTo;
            if (p->mHp > 0) {
                if (!p->mLevelUp) {
                    if (to > from) {
                        ((u8*)p->mMenu)[0x84] = 0;
                        p->mLevelUp = new MenuLevelUp((MenuStack*)p->mMenu724);
                        if (!p->mLevelUp) {
                            while (true) {
                            }
                        }
                        p->mLevelUp->mFrom = from;
                        p->mLevelUp->SetLevel(to);
                    }
                } else {
                    p->mLevelUp->SetLevel(to);
                }
            }
        }
    }
}

// A flag and a value (unk_00C2A0).
struct FlagAndValue {
    u8 IsSet();
    void SetChecked(u16 value);
    u16 Get();
    void Set(u16 value);

    /* 0x0 */ s8 mFlag;
    /* 0x2 */ u16 mValue;
};

extern "C" {
extern s8 lbl_3_bss_5B78D;           // (placeholder)
u8 fn_3_87740(CCreature* creature);  // (placeholder)
}

// Moves the shown charge toward the real one.
extern "C" void fn_3_2C308(CMyPlayer* p) {
    if (lbl_3_bss_5B78D) {
        u16 target = 0;
        if (fn_3_87740(p)) {
            target = 100;
        } else if (p->V88()) {
            target = p->V88()->Get();
        }
        if (target > p->m728) {
            p->m728++;
        } else if (target < p->m728) {
            p->m728 = target;
        }
    }
}

extern "C" int lbl_804D784C;                       // frames without input (main.dol)
// The socket's interface (SocketBase.h, which can't be included beside RelFrame.h).
class SocketBase {
public:
    /* 0x00 */ u8 unk0[0x14];
    virtual ~SocketBase();
    virtual void Update();
    virtual u8 Unk10() = 0;
    virtual u8 IsConnected() = 0;
    virtual void Connect(int a, int b, const char* host, int d) = 0;
    virtual void OnError(int code) = 0;
};
extern u8 lbl_3_bss_54BE0[]; // the socket (NetMsg.cpp)
extern const char* const lbl_3_rodata_26E30;       // the time-out message (placeholder)
extern "C" int fn_3_2C534(CMyPlayer* p, int result);

// Shows the time-out message after 15 minutes without input; after 90
// seconds, tells the host the player is idle every 300 frames.
extern "C" void fn_3_2C3BC(CMyPlayer* p) {
    if (lbl_804D784C > 54000) {
        ((SocketBase*)lbl_3_bss_54BE0)->OnError(0);
        MenuPoint pos = MenuText::Place(MenuPoint(320, 240), lbl_3_rodata_26E30, 20);
        MenuText* text = new MenuText(pos, p, (MenuStack*)p->mRemoteMenu, (MenuText::Callback)fn_3_2C534, 0);
        if (!text) {
            while (true) {
            }
        }
        if (text) {
            strcpy(text->mText, lbl_3_rodata_26E30);
            int h = MenuText::TextHeight(text->mText, text->mFrame->mFontSize);
            int w = MenuText::TextWidth(text->mText, text->mFrame->mFontSize);
            ((Frame*)text->mFrame)->SetSize(w, h);
        }
        p->mTimeoutShown = 1;
    } else if (lbl_804D784C > 5400) {
        if (p->mIdleTimer < 0) {
            u16 id = p->mId;
            if (NetMsgBegin(0x113)) {
                NetMsgWriteU16(id);
                NetMsgEnd();
            }
            p->mIdleTimer = 300;
        }
        p->mIdleTimer--;
    }
}

extern "C" int fn_3_2C534(CMyPlayer* p, int result) {
    p->mTimeoutClosed = 1;
    return 1;
}

extern "C" void fn_3_2C544(CMyPlayer* p, int amount) {
    p->mMoney->SetAmount(amount);
}

extern "C" void fn_3_2C568(CMyPlayer* p, int amount, s16 delay) {
    p->mMoney->Set(amount, delay);
}

int CMyPlayer::GetMoney() {
    return mMoney->GetAmount();
}

extern CCreature* gSubPlayer;
extern "C" {
extern int lbl_804D6DA4;          // (main.dol)
u8 fn_3_10C7C(int status);        // whether the status blocks menus (placeholder)
s16 fn_3_1708();                  // the power a tool costs (placeholder)
}

// Whether the player can use an item now.
extern "C" u8 fn_3_2C5B0(CMyPlayer* p, const ItemUse* use, CItem* item) {
    u8 held = 0;
    u8 bound = 0;
    if (p->V74() || p->V78()) {
        bound = 1;
    }
    if (bound && p->V74()) {
        held = 1;
    }
    if (!item->CanUse(use)) {
        return 0;
    }
    if (fn_3_10C7C(p->V4C()) || ((u8*)p->GetStatus())[2] == 3) {
        return 0;
    }
    switch (*(const int*)use) {
    case 0:
        if ((item->mFlags & 0x80) && p->V6C()) {
            return 0;
        }
        switch (item->mId) {
        case 0x30:
        case 0x31:
            if (*p->V3C() == 0) {
                return 0;
            }
            break;
        case 0x78:
        case 0x79:
            return 1;
        case 0x84:
        case 0x85:
        case 0x86:
        case 0x87:
        case 0x88:
        case 0x89:
            if (lbl_804D6DA4 || gSubPlayer) {
                return 0;
            }
            break;
        case 0x8A:
            if (p->V6C()) {
                return 0;
            }
            break;
        case 0x91:
        case 0xA3:
            return p->mHp > 0;
        case 0x98:
            if (fn_3_87740(p)) {
                return 0;
            }
            break;
        default:
            if (p->mPower < fn_3_1708()) {
                return 0;
            }
            break;
        }
        break;
    case 5:
    case 6:
        if (p->V6C()) {
            return 0;
        }
        break;
    }
    if (p->mHp > 0 && !held) {
        return 1;
    }
    return 0;
}

// Warps the player (sending the warp to the host); with wait set, it
// first waits for the host's reply.
extern "C" void fn_3_2C880(CMyPlayer* p, u16 target, int unused, u8 wait, f32 angle) {
    gCamera.GetField();
    if (wait) {
        ChangeState(p, new (p) StateCCPWaitMessage);
        p->SetControl(0, 0, 0, 0);
    }
    f32 facing = p->mFacing;
    Vec2 pos = p->mPos;
    u16 id = p->mId;
    if (NetMsgBegin(0x116)) {
        NetMsgWriteU16(id);
        NetMsgWriteU16(target);
        NetMsgWriteFloat(angle);
        NetMsgWriteS8(wait);
        NetMsgWriteVec2(&pos);
        NetMsgWriteFloatPtr(&facing);
        NetMsgEnd();
    }
}

class CSubPlayer : public CControllablePlayer {
public:
    void SetWaiting(u8 waiting);
};

// The host's answer to a wait: wait for its message, or carry on.
extern "C" void fn_3_2C9A8(CMyPlayer* p, const u8* msg) {
    if ((s8)msg[2]) {
        ChangeState(p, new (p) StateCCPWaitMessage);
    } else {
        p->ReturnToNormal();
    }
    if (gSubPlayer) {
        ((CSubPlayer*)gSubPlayer)->SetWaiting((s8)msg[2] != 0);
    }
}

// Ends a scripted control mode for both local players.
extern "C" void fn_3_2CA5C(CMyPlayer* p) {
    if (p->GetInputMode() == 8) {
        p->ReturnToNormal();
    }
    CControllablePlayer* sub = (CControllablePlayer*)gSubPlayer;
    if (sub && sub->GetInputMode() == 8) {
        sub->ReturnToNormal();
    }
}

// The host's camera messages.
struct CameraMoveMsg {
    /* 0x00 */ u8 unk0[4];
    /* 0x04 */ Vec3 mPos;
    /* 0x10 */ int mFrames;
    /* 0x14 */ int mA;
};
struct CameraFollowMsg {
    /* 0x00 */ u8 unk0[2];
    /* 0x02 */ u16 mTarget;
    /* 0x04 */ int mFrames;
    /* 0x08 */ int mA;
};
struct CameraValueMsg {
    /* 0x00 */ u8 unk0[4];
    /* 0x04 */ f32 mValue;
    /* 0x08 */ int mFrames;
    /* 0x0C */ int mA;
};
struct CameraResetMsg {
    /* 0x00 */ u8 unk0[4];
    /* 0x04 */ int mFrames;
    /* 0x08 */ int mA;
};

static inline CameraFollow* Follow() {
    return &gCamera.mFollow;
}

extern "C" void fn_3_2CAC0(CMyPlayer* p, const CameraMoveMsg* msg) {
    Follow()->MoveTo(&msg->mPos, msg->mFrames, msg->mA);
}

extern "C" void fn_3_2CAF8(CMyPlayer* p, const CameraMoveMsg* msg) {
    CameraFollow* f = Follow();
    Vec3 to;
    to.x = f->mTarget.x + msg->mPos.x;
    to.y = f->mTarget.y + msg->mPos.y;
    to.z = f->mTarget.z + msg->mPos.z;
    f->MoveTo(&to, msg->mFrames, msg->mA);
}

extern "C" void fn_3_2CB64(CMyPlayer* p, const CameraFollowMsg* msg) {
    CameraFollow* f = Follow();
    CCreature* c = FindCreature(msg->mTarget);
    f32 height = f->mHeight;
    f32 z = c->mPos.y;
    Vec3 root = c->mModel->Position();
    Vec3 focus;
    focus.x = c->mPos.x;
    focus.y = root.y + height;
    focus.z = z;
    f->Follow(FindCreature(msg->mTarget), &focus, msg->mFrames, msg->mA);
}

extern "C" void fn_3_2CC18(CMyPlayer* p, const CameraValueMsg* msg) {
    Follow()->SetDistance(msg->mValue, msg->mFrames, msg->mA);
}

extern "C" void fn_3_2CC54(CMyPlayer* p, const CameraResetMsg* msg) {
    CameraFollow* f = Follow();
    f->SetDistance(f->mDefaultDistance, msg->mFrames, msg->mA);
}

extern "C" void fn_3_2CC90(CMyPlayer* p, const CameraValueMsg* msg) {
    Follow()->SetPitch(msg->mValue, msg->mFrames, msg->mA);
}

extern "C" void fn_3_2CCCC(CMyPlayer* p, const CameraResetMsg* msg) {
    CameraFollow* f = Follow();
    f->SetPitch(f->mDefaultPitch, msg->mFrames, msg->mA);
}

extern "C" void fn_3_2CD08(CMyPlayer* p, const CameraValueMsg* msg) {
    Follow()->SetRoll(msg->mValue, msg->mFrames, msg->mA);
}

extern "C" void fn_3_2CD44(CMyPlayer* p, const CameraResetMsg* msg) {
    Follow()->SetRoll(0.0f, msg->mFrames, msg->mA);
}

extern "C" void fn_3_178B4(CameraFollow* follow, f32 value); // (placeholder)

extern "C" u16 fn_3_16AB0(CameraField* field, const Vec2* pos); // the area at pos (placeholder)

extern "C" void fn_3_2CD84(CMyPlayer* p, const CameraValueMsg* msg) {
    fn_3_178B4(Follow(), msg->mValue);
}

extern "C" void fn_80029D18(int sound); // plays a system sound (main.dol)

extern "C" void fn_3_2CDB4(CMyPlayer* p, const s16* msg) {
    fn_80029D18(msg[1]);
}

extern "C" void fn_3_162E8(CameraField* field, const Vec2* pos, s8 dir, f32 radius, f32 speed, void* out); // (placeholder)

// Updates the walk for the player's facing (16 directions).
extern "C" void fn_3_2CDD8(CMyPlayer* p) {
    CameraField* field = gCamera.GetField();
    f32 speed = p->WalkSpeed(0);
    s8 dir = (int)(0.19634955f + 16.0f * p->mFacing / 6.2831855f) % 16;
    fn_3_162E8(field, &p->mPos, dir, p->mRadius, speed, (u8*)p + 0x700);
}

// CEquipment.cpp.
class CEquipment : public CItem {
public:
    void Equip(CControllablePlayer* owner, u8 on);
};

static inline CEquipment* ToEquipment(Item* item) {
    if (!item) {
        while (true) {
        }
    }
    if (item->mKind != 4) {
        while (true) {
        }
    }
    return (CEquipment*)item;
}

// Puts on an item, taking off what was in its slot.
extern "C" void fn_3_2CEAC(CMyPlayer* p, Item* item, s16 frames) {
    CEquipment* e = ToEquipment(item);
    int slot = ItemSubtype(e->mId);
    if (!(e->mState & 1)) {
        CEquipment* cur = (CEquipment*)p->GetEquipped(slot);
        if (cur) {
            cur->Equip(p, 0);
        }
        e->Equip(p, 1);
        ((AppearanceCPlayer*)p->mModel)->SetSlotTimer(slot, frames);
    }
}

// Takes off an item.
extern "C" void fn_3_2CF58(CMyPlayer* p, Item* item, s16 frames) {
    CEquipment* e = ToEquipment(item);
    int slot = ItemSubtype(e->mId);
    if (e->mState & 1) {
        e->Equip(p, 0);
        ((AppearanceCPlayer*)p->mModel)->SetSlotTimer(slot, frames);
    }
}

// Toggles an item; returns the item taken off, if any.
extern "C" Item* fn_3_2CFE4(CMyPlayer* p, CEquipment* item) {
    Item* off = 0;
    int slot = ItemSubtype(item->mId);
    if (item->mState & 1) {
        item->Equip(p, 0);
        off = item;
    } else {
        CEquipment* cur = (CEquipment*)p->GetEquipped(slot);
        if (cur) {
            cur->Equip(p, 0);
            off = cur;
        }
        item->Equip(p, 1);
    }
    return off;
}

// The window refreshed with the backpack (placeholder).
struct BagWindow {
    virtual void V8();
    virtual void Refresh();
};

// CBackpack.cpp.
extern "C" void fn_3_5BA98(void* bag); // (placeholder)

extern "C" void fn_3_2D080(CMyPlayer* p) {
    fn_3_5BA98(p->mBag);
    BagWindow* w = (BagWindow*)p->m718;
    if (w) {
        w->Refresh();
    }
}

extern "C" s8 lbl_3_bss_5B78B; // (placeholder)

extern "C" u8 fn_3_2D0CC() {
    return lbl_3_bss_5B78B != 0;
}

extern "C" {
extern const u32 lbl_3_rodata_367D8;          // a float text color (placeholder)
int fn_80022E50(u8 chan);                     // (main.dol)
void fn_8000C728(void* frame, const char* text, int a); // shows a message (main.dol)
extern void* lbl_804D6FB8;                    // the message window (main.dol)
}
extern const char* const lbl_3_rodata_26BE4; // (placeholder)
extern const char* const lbl_3_rodata_26B10; // (placeholder)

// Whether a technique item can be used now.
extern "C" u8 fn_3_2D0E8(CMyPlayer* p, CItem* item) {
    if ((item->mFlags & 0x80) && (p->V6C() || p->V70())) {
        p->mFloatText.ShowColored(lbl_3_rodata_26BE4, lbl_3_rodata_367D8);
        return 0;
    }
    if (item->mId >= 0x84 && item->mId < 0x8A) {
        if (!fn_80022E50(sUnkC)) {
            fn_8000C728(lbl_804D6FB8, lbl_3_rodata_26B10, 1);
            return 0;
        }
    }
    return 1;
}

static inline u16 TargetId(HudTarget* t) {
    return t ? t->mId : 0xFFFF;
}

// The place the HUD points at, or the field area the player stands in.
static inline u16 PointedPlace(CMyPlayer* p) {
    PlayerData* d = p->GetData();
    u16 place = d->mHud.mMode == 2 ? d->mHud.mPlace : 0xFFFF;
    if (place == 0xFFFF) {
        place = fn_3_16AB0(p->GetCamera()->GetField(), &p->mPos);
    }
    return place;
}

void CMyPlayer::UseItemTechnique(CControllablePlayer* owner, CItem* item, int a, int choice) {
    if (fn_3_2D0E8(this, item)) {
        u16 ownerId = owner ? owner->mId : 0xFFFF;
        HudTarget* t = GetData()->mHud.Target();
        u16 targetId = t ? t->mId : 0xFFFF;
        u16 itemId = item->mNetId;
        u16 id = mId;
        if (NetMsgBegin(0x149)) {
            NetMsgWriteU16(id);
            NetMsgWriteU16(itemId);
            NetMsgWriteU16(a);
            NetMsgWriteU16(ownerId);
            NetMsgWriteU16(targetId);
            NetMsgWriteU32(choice);
            NetMsgEnd();
        }
        ChangeState(this, new (this) StateCCPWaitMessage);
    }
}

// Uses an item on the creature or place pointed at.
extern "C" void fn_3_2D31C(CMyPlayer* p, CItem* item) {
    if (fn_3_2D0E8(p, item)) {
        HudTarget* t = p->GetData()->mHud.Target();
        if (t) {
            u16 targetId = t->mId;
            u16 itemId = item->mNetId;
            u16 id = p->mId;
            if (NetMsgBegin(0x14A)) {
                NetMsgWriteU16(id);
                NetMsgWriteU16(itemId);
                NetMsgWriteU16(0xFFFF);
                NetMsgWriteU16(targetId);
                NetMsgEnd();
            }
        } else {
            u16 place = PointedPlace(p);
            u16 itemId = item->mNetId;
            u16 id = p->mId;
            if (NetMsgBegin(0x14A)) {
                NetMsgWriteU16(id);
                NetMsgWriteU16(itemId);
                NetMsgWriteU16(place);
                NetMsgWriteU16(0xFFFF);
                NetMsgEnd();
            }
        }
        ChangeState(p, new (p) StateCCPWaitMessage);
    }
}

extern "C" void fn_3_83E94(); // (placeholder)

void CMyPlayer::VC8(CCreature* other, int a) {
    CCreature::VC8(other, a);
    fn_3_83E94();
}

u8 CControllablePlayer::CanStartTalk() {
    u8 can = 0;
    if (lbl_804D6DA4 && mReaction.m2 != 4 && mReaction.m6 != 10) {
        can = 1;
    }
    return can;
}

extern "C" {
void fn_8001BCF4(int maxLength, int port, void (*onChange)(), void (*onDone)(), int a, const char* text, int b,
                 int c);       // opens the software keyboard (main.dol)
void fn_8001BF98(int port);    // closes it (main.dol)
void fn_3_2D7D0(const u16* text);
void fn_3_2D8A8(int result);
}

static u8 sTalkIcon[4] = {0}; // the balloon shown while typing (placeholder)

// Opens the keyboard for a chat line.
void CControllablePlayer::StartTalk() {
    fn_8001BCF4(20, mPad.mPort, (void (*)())fn_3_2D7D0, (void (*)())fn_3_2D8A8, 0, 0, -1, 3);
    Balloon* b = GetBalloon();
    ((NameLabel*)b)->SetText(GetName());
    b->Set(sTalkIcon);
    b->unk104 = 1;
    b->unk100 = 0;
    u16 id = mId;
    if (NetMsgBegin(0x13D)) {
        NetMsgWriteU16(id);
        NetMsgEnd();
    }
}

// A chat line.
struct ChatLine {
    char mText[0x78];
};
static const ChatLine sEmptyLine = {0};

extern "C" {
void fn_3_AE54(Balloon* b); // (placeholder)
void fn_3_BA9C(Balloon* b); // (placeholder)
void fn_3_AEDC(Balloon* b, ChatLine* line); // the typed text (placeholder)
u32 strlen(const char* s);
}

// Closes the keyboard and sends the line typed, to the creature pointed
// at or to everyone around.
extern "C" void fn_3_2D5DC(CMyPlayer* p) {
    Balloon* b = p->GetBalloon();
    fn_3_AE54(b);
    fn_3_BA9C(b);
    fn_8001BF98(p->mPad.mPort);
    u16 id = p->mId;
    if (NetMsgBegin(0x140)) {
        NetMsgWriteU16(id);
        NetMsgEnd();
    }
    ChatLine line = sEmptyLine;
    fn_3_AEDC(b, &line);
    if (line.mText[0]) {
        HudTarget* t = p->GetData()->mHud.Target();
        if (t && ((t->mFlags & 0x40) || (t->mFlags & 0x20) || (t->mFlags & 0x80))) {
            int len = strlen(line.mText) + 1;
            u16 targetId = t->mId;
            u16 me = p->mId;
            if (NetMsgBegin(0x117)) {
                NetMsgWriteU16(me);
                NetMsgWriteU16(targetId);
                NetMsgWriteS32(len);
                NetMsgWriteData(line.mText, len);
                NetMsgEnd();
            }
        } else {
            u16 place = PointedPlace(p);
            int len = strlen(line.mText) + 1;
            u16 me = p->mId;
            if (NetMsgBegin(0x118)) {
                NetMsgWriteU16(me);
                NetMsgWriteS32(place);
                NetMsgWriteS32(len);
                NetMsgWriteData(line.mText, len);
                NetMsgEnd();
            }
        }
    }
}

extern "C" u8 fn_3_10D40(CreatureReaction* reaction); // whether speech is garbled (placeholder)
extern "C" void fn_3_35B14(CCreature* player, const u16* text); // (CPlayer.cpp)
extern CCreature* gLocalPlayer;

// The keyboard's text changed: show it (and send it) as typed so far.
extern "C" void fn_3_2D7D0(const u16* text) {
    CCreature* me = gLocalPlayer;
    u16 buf[30];
    int n = 0;
    int i;
    for (i = 0; text[i]; i++, n++) {
        u16 c = text[i];
        if (c == 0x8140) {
            c = 0x20;
        } else if (fn_3_10D40(&me->mReaction)) {
            c = 0x817E;
        }
        buf[i] = c;
    }
    buf[i] = 0;
    n++;
    fn_3_35B14(me, buf);
    u16 id = me->mId;
    if (NetMsgBegin(0x13F)) {
        NetMsgWriteU16(id);
        NetMsgWriteS16(n);
        NetMsgWriteU16Array(buf, n);
        NetMsgEnd();
    }
}

extern "C" void fn_3_2D8A8(int result) {
    CMyPlayer* me = (CMyPlayer*)gLocalPlayer;
    fn_3_2D5DC(me);
    if (result == 2) {
        fn_80015854(me->mMenu);
    }
}

extern "C" u8 fn_3_2D8F8(CMyPlayer* p) {
    if (p->GetInputMode() == 7) {
        return ((u8*)p->mStates.Get())[7];
    }
    return 0;
}
