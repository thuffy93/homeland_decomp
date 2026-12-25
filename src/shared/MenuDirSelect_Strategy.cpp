// The direction picker (client and alone): an arrow model under the
// player, turned with the stick; confirm calls back with the angle.
// Placeholder names.
#include "types.h"

// Unreferenced in this unit; kept as in the original (see HostRodata.h).
static const u32 sRodataMask[2] = {0xEBEBEBE6, 0x10101010};
static const u32 sRodataHead[2] = {0, 0};
static const u32 sRodataHead6[2] = {6, 0};

#ifdef MODULE_ALONE
#include "alone/MenuDirSelect_Strategy.h"
#endif
#include "game/RelMenu.h"
#include "game/CCreature.h"
#include "game/StateCCP.h"
#include "game/main/Pad.h"
#include "game/common.h"

struct PlayerData;
extern "C" {
ModelSkeleton* PlayerDataShowAimModel(PlayerData* data); // the HUD's aim model, shown
void PlayerDataHideAimModel(PlayerData* data);           // and hidden
void UnlockPadDirections(PlayerPad* pad);
s8 StickToDir16(s8 x, s8 y); // the stick's direction (-1: none)
void HideStackMenus(MenuStack* stack);
void ShowStackMenus(MenuStack* stack);
}
f32 GroundYAt(const Vec2* pos);
f32 GetDirAngle(s8 dir);
f32 NormalizeAngle(f32 angle);

// A model's root transform. Placeholder names.
struct DirNode {
    /* 0x00 */ u8 unk0[0x20];
    /* 0x20 */ Vec3 mPos;
    /* 0x2C */ Vec3 mRot;
    /* 0x38 */ Vec3 mScale;
};

static inline DirNode* Root(ModelSkeleton* model) {
    return model->mBones ? (DirNode*)model->mBones[0] : 0;
}

static inline f32 Wrap(f32 a) {
    while (a < 0.0f) {
        a += 6.2831855f;
    }
    while (a > 6.2831855f) {
        a -= 6.2831855f;
    }
    return a;
}

static inline void SetRot(DirNode* n, f32 x, f32 y, f32 z) {
    n->mRot.x = x;
    n->mRot.y = y;
    n->mRot.z = z;
    n->mRot.x = Wrap(n->mRot.x);
    n->mRot.y = Wrap(n->mRot.y);
    n->mRot.z = Wrap(n->mRot.z);
}

class MenuDirSelect;

// What the picker calls back. Placeholder names.
struct DirSelectDesc {
    int (*mOnOk)(void* user, MenuDirSelect* menu, const f32* angle);
    int (*mOnCancel)(void* user, MenuDirSelect* menu);
};

class MenuDirSelect : public Menu {
public:
    class Strategy : public MenuStrategy {
    public:
        Strategy(void* user, const DirSelectDesc* desc, CControllablePlayer* player, MenuDirSelect* menu);
        ~Strategy();
        virtual int Input(int sel, PlayerPad* pad);
        virtual void DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const {}
        void Place();

        /* 0x08 */ CControllablePlayer* mPlayer;
        /* 0x0C */ MenuDirSelect* mMenu;
        /* 0x10 */ int (*mOnOk)(void* user, MenuDirSelect* menu, const f32* angle);
        /* 0x14 */ int (*mOnCancel)(void* user, MenuDirSelect* menu);
        /* 0x18 */ void* mUser;
        /* 0x1C */ ModelSkeleton* mModel;
        /* 0x20 */ f32 mAngle;
    };

    MenuDirSelect(void* user, MenuStack* stack, const DirSelectDesc* desc, CControllablePlayer* player);
    virtual ~MenuDirSelect();

    /* 0x10 */ Strategy mStrategy;
};

MenuDirSelect::Strategy::Strategy(void* user, const DirSelectDesc* desc, CControllablePlayer* player,
                                  MenuDirSelect* menu) {
    mUser = user;
    mPlayer = player;
    mOnOk = desc->mOnOk;
    mOnCancel = desc->mOnCancel;
    mMenu = menu;
    mAngle = mPlayer->mFacing;
    mModel = PlayerDataShowAimModel(mPlayer->GetData());
    Place();
}

MenuDirSelect::Strategy::~Strategy() {
    PlayerDataHideAimModel(mPlayer->GetData());
}

int MenuDirSelect::Strategy::Input(int sel, PlayerPad* pad) {
    int result = 0;
    UnlockPadDirections(pad);
    if (PadConfirmHeld(pad)) {
        if (mOnOk && (result = mOnOk(mUser, mMenu, &mAngle))) {
            PlaySystemSound(0x10);
            return result;
        }
    } else if (PadCancelHeld(pad)) {
        result = 1;
        if (mOnCancel && (result = mOnCancel(mUser, mMenu))) {
            PlaySystemSound(3);
            return result;
        }
    } else {
        s8 dir;
        if (IsPadUsable(pad)) {
            PadStatus* s = &lbl_8030A138[pad->mPort];
            dir = StickToDir16(((s8*)s)[2], ((s8*)s)[3]);
        } else {
            dir = -1;
        }
        if (dir != -1) {
            mAngle = NormalizeAngle(GetDirAngle(dir));
        }
        Place();
    }
    return result;
}

void MenuDirSelect::Strategy::Place() {
    Vec2 pos;
    pos.x = mPlayer->mPos.x;
    f32 z = mPlayer->mPos.y;
    pos.y = z;
    f32 x;
    f32 y = 8.0f + GroundYAt(&pos);
    x = pos.x;
    DirNode* n = Root(mModel);
    n->mPos.x = x;
    n->mPos.y = y;
    n->mPos.z = z;
    SetRot(Root(mModel), 0.0f, mAngle, 0.0f);
    n = Root(mModel);
    n->mScale.x = 5.0f;
    n->mScale.y = 5.0f;
    n->mScale.z = 5.0f;
}

MenuDirSelect::MenuDirSelect(void* user, MenuStack* stack, const DirSelectDesc* desc, CControllablePlayer* player)
    : Menu(stack), mStrategy(user, desc, player, this) {
    mFrame = new MenuFrame(MenuPoint(0, 0), this, &mStrategy, 0x14, 0);
    Show();
    HideStackMenus(mStack);
}

MenuDirSelect::~MenuDirSelect() {
    ShowStackMenus(mStack);
}
