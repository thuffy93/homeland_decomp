// Shows the accessory a player wears. The original only has models for weapons and
// shields: gItemModels holds -1 for every accessory, and AppearanceCPlayer has two slots.
//
// tools/accessories.py compiles this, adds it to alone.rel and client.rel as a section of its own, and
// points three vtable entries at the functions below, each of which calls the original:
//   AppearanceCPlayer::V18, its destructor, and CStaticDiscLoader::OnFinished.
// It also adds gAccessories, gAccessoryCount and gAccessoryData, made from the mods.
#include "game/CCreature.h"
#include "game/main/SerLoader.h"
#include "game/main/TFHFCurve.h"
#include "game/main/TFHSubstNode.h"

// Where a model sits on each kind of body (gCreatureKindTable); scale 0: not shown.
struct AccessoryPose {
    f32 mPos[3];
    f32 mRot[3];
    f32 mScale;
};

struct Accessory {
    int mItem;
    u32 mModule;           // the model's id
    u32 mOffset;           // the model, in gAccessoryData
    u32 mSize;
    AccessoryPose mPoses[26];
};

extern "C" {
extern const Accessory gAccessories[];
extern const int gAccessoryCount;
extern u8 gAccessoryData[];

// main.dol
TFHModelSubstance* CreateModuleInstance(u32 id, void* buffer, int size, int align);
void AddToDrawList(TFHModelSubstance* model);
void DestroyInstance(TFHModelSubstance* model);
void ResolveSubstanceRefs(TFHModelSubstance* model, ModelSkeleton* parent, u32 flags);
void* LoadModule(u32 key, SerLoader* loader, void* buffer, int size, int align, int flag);

// the functions the vtables had
void V18__17AppearanceCPlayerFv(AppearanceCPlayer* self);
void* __dt__17AppearanceCPlayerFv(AppearanceCPlayer* self, s16 del);
void OnFinished__17CStaticDiscLoaderFv(void* self);
}
u8 CanSeeHidden(CCreature* player);
u8 IsDrawn(CCreature* creature);
extern CCreature* gLocalPlayer;

// What each player wears. There are as many as AppearanceCPlayer's pool has cells.
#ifdef MODULE_ALONE
#define PLAYERS 18
#else
#define PLAYERS 35
#endif
struct Worn {
    AppearanceCPlayer* mPlayer;
    ModelSkeleton* mSkeleton; // that it was put on
    TFHModelSubstance* mModel;
    const Accessory* mAccessory;
    int mKind;
};
static Worn sWorn[PLAYERS];

static Worn* FindWorn(AppearanceCPlayer* player) {
    for (int i = 0; i < PLAYERS; i++) {
        if (sWorn[i].mPlayer == player) {
            return &sWorn[i];
        }
    }
    return 0;
}

static const Accessory* FindAccessory(int item) {
    for (int i = 0; i < gAccessoryCount; i++) {
        if (gAccessories[i].mItem == item) {
            return &gAccessories[i];
        }
    }
    return 0;
}

static void TakeOff(Worn* worn) {
    if (worn->mModel) {
        DestroyInstance(worn->mModel);
    }
    worn->mPlayer = 0;
    worn->mModel = 0;
}

// The model's root follows the head through its constraint; its child has the pose.
static void PutOn(AppearanceCPlayer* player, const Accessory* accessory) {
    int kind = gCreatureKindTable[player->mKind];
    if (kind >= 26 || accessory->mPoses[kind].mScale == 0.0f) {
        return;
    }
    Worn* worn = FindWorn(0);
    if (!worn) {
        return;
    }
    TFHModelSubstance* model = CreateModuleInstance(accessory->mModule, 0, 0, 4);
    if (!model) {
        return;
    }
    worn->mPlayer = player;
    worn->mSkeleton = player->mSkeleton;
    worn->mModel = model;
    worn->mAccessory = accessory;
    worn->mKind = kind;
    AddToDrawList(model);
    ResolveSubstanceRefs(model, player->mSkeleton, 0x80000003);
    const AccessoryPose* pose = &accessory->mPoses[kind];
    TFHSubstNodeTransform* node = ((TFHSubstNodeTransform*)model->mNodes[0])->mChildren[0];
    node->mPos.x = pose->mPos[0];
    node->mPos.y = pose->mPos[1];
    node->mPos.z = pose->mPos[2];
    node->mRot.x = pose->mRot[0];
    node->mRot.y = pose->mRot[1];
    node->mRot.z = pose->mRot[2];
    node->mScale.x = node->mScale.y = node->mScale.z = pose->mScale;
}

// Each frame, in the place of AppearanceCPlayer::V18.
extern "C" void AccessoryUpdate(AppearanceCPlayer* self) {
    V18__17AppearanceCPlayerFv(self);
    const Accessory* accessory = 0;
    if (self->mMode != 2 && self->mSkeleton && self->mOwner->GetWeapon()) {
        accessory = FindAccessory(((u16*)self->mOwner->GetWeapon())[2]);
    }
    Worn* worn = FindWorn(self);
    if (worn && (worn->mAccessory != accessory || worn->mSkeleton != self->mSkeleton ||
                 worn->mKind != gCreatureKindTable[self->mKind])) {
        TakeOff(worn);
        worn = 0;
    }
    if (!worn && accessory) {
        PutOn(self, accessory);
        worn = FindWorn(self);
    }
    if (worn) {
        // as V18 does for the shield
        bool shown = self->mShadowOn2 && IsDrawn(self->mOwner);
        if (self->mConditionTint == 5 && !CanSeeHidden(gLocalPlayer)) {
            shown = false;
        }
        ((TFHSubstNodeTransform*)worn->mModel->mNodes[0])->mVisible = shown;
    }
}

// In the place of AppearanceCPlayer's destructor.
extern "C" void* AccessoryDestroy(AppearanceCPlayer* self, s16 del) {
    Worn* worn = self ? FindWorn(self) : 0;
    if (worn) {
        TakeOff(worn);
    }
    return __dt__17AppearanceCPlayerFv(self, del);
}

// When the models that stay loaded are in, in the place of CStaticDiscLoader::OnFinished.
extern "C" void AccessoryLoad(void* self) {
    OnFinished__17CStaticDiscLoaderFv(self);
    for (int i = 0; i < gAccessoryCount; i++) {
        SerMemSegment segments[2];
        segments[0].mStart = gAccessoryData + gAccessories[i].mOffset;
        segments[0].mSize = gAccessories[i].mSize;
        segments[1].mStart = 0;
        segments[1].mSize = 0;
        SerLoaderMem loader(segments);
        LoadModule(gAccessories[i].mModule, &loader, 0, 0, 2, 1);
    }
}
