// CMyPlayer: the local player.
// NONMATCHING: draft, in progress.
#include "game/StateCCP.h"
#include "game/Item.h"
#include "game/common.h"
#include "game/RelMenu.h"
#include "game/RelFrame.h"
#include "game/NetMsg.h"
#include "game/Camera.h"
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
