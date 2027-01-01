// The players' data (client and alone; the split is misnamed
// MenuItemShortcut): two PlayerData blocks, made on first use, and the
// HUD aim model shown in them. Placeholder names.
#include "types.h"
#ifdef MODULE_ALONE
#include "alone/MenuItemShortcut.h"
#endif
#include "game/StateCCP.h"
#include "game/CCreature.h"
#include "game/common.h"

extern "C" {
ModelSkeleton* CreateModuleInstance(u32 id, void* buffer, int size, int align); // loads a model (main.dol)
void* CreateAnimGroup(int id, void* buffer, int size, int align);          // loads an animation
void ModelGroupBind(void* anim, ModelSkeleton* model);
void DestroyInstance(ModelSkeleton* model); // frees a model
void DestroyAnimGroup(void* anim);           // frees an animation
int AddToDrawList(ModelSkeleton* model);  // shows a model
void StartAnimGroup(void* anim);           // starts an animation
}

PlayerData::PlayerData() : mAimModel(0), mAimAnim(0) {}

// The player's (0) or the sub player's (1).
extern "C" PlayerData* PlayerDataOf(u32 index) {
    static PlayerData sData[2] __attribute__((aligned(32)));
    if (index >= 2) {
        while (true) {
        }
    }
    return &sData[index];
}

// (Something between them in the original: the static array's generated
// destructor comes before ~PlayerData.)
static inline void Unused() {}

PlayerData::~PlayerData() {}

extern "C" void PlayerDataInit(PlayerData* data, CControllablePlayer* player) {
    data->mHud.Init(player);
}

extern "C" void PlayerDataHideAimModel(PlayerData* data);

extern "C" void PlayerDataTerm(PlayerData* data, CControllablePlayer* player) {
    PlayerDataHideAimModel(data);
}

// Shows the aim model (the HUD marker's model, in the data's buffers).
extern "C" ModelSkeleton* PlayerDataShowAimModel(PlayerData* data) {
    if (data->mAimModel) {
        while (true) {
        }
    }
    if (data->mAimAnim) {
        while (true) {
        }
    }
    data->mAimModel = CreateModuleInstance(0xF1, data->mAimModelBuffer, 0x400, 4);
    data->mAimAnim = CreateAnimGroup(0xF2, data->mAimAnimBuffer, 0x400, 4);
    if (!data->mAimModel) {
        while (true) {
        }
    }
    if (!data->mAimAnim) {
        while (true) {
        }
    }
    data->mAimModel->mShown15 = 1;
    ModelGroupBind(data->mAimAnim, data->mAimModel);
    ((u8*)((void**)data->mAimAnim)[1])[0x18] = 1;
    AddToDrawList(data->mAimModel);
    StartAnimGroup(data->mAimAnim);
    return data->mAimModel;
}

// Hides it.
extern "C" void PlayerDataHideAimModel(PlayerData* data) {
    if (data->mAimModel) {
        DestroyInstance(data->mAimModel);
        data->mAimModel = 0;
    }
    if (data->mAimAnim) {
        DestroyAnimGroup(data->mAimAnim);
        data->mAimAnim = 0;
    }
}
