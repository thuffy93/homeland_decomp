// main.dol 0x800321D4-0x80032A70: an animated model group: one TFH
// animation (the TFHNodeAnimation of its data) and the models it animates,
// loaded from the ids the animation leaves unbound. The REL effects call
// these functions by address (include/game/Effect.h: EffectModelGroup).
// Names are guesses.
#include "game/main/TFHSubstNode.h"

extern "C" {
void* memset(void* dst, int c, unsigned long n);
}

// The animation data a group is built from: a list of nodes, one of them
// the TFHNodeAnimation (type 7).
class TFHAnimData : public TFHBase {
public:
    /* 0x4 */ u32 mId;
    /* 0x8 */ u32 mCount;
    /* 0xC */ TFHNode** mNodes;
};

// The pose of a model's root node.
struct TFHRootPose {
    /* 0x00 */ u8 _00[0x20];
    /* 0x20 */ Vec mPos;
    /* 0x2C */ Vec mRot;
};

static inline TFHRootPose* RootOf(TFHModelSubstance* model) {
    return model->mNodes ? (TFHRootPose*)model->mNodes[0] : 0;
}

// Keeps an angle in [0, 2 pi].
static inline f32 WrapAngle(f32 a) {
    while (a < 0.0f) {
        a += 6.2831855f;
    }
    while (a > 6.2831855f) {
        a -= 6.2831855f;
    }
    return a;
}

struct ModelGroup {
    TFHSubstNodeAnimation* Anim() {
        if (!mAnim) {
            while (true) {
            }
        }
        return mAnim;
    }

    TFHModelSubstance** FreeSlot() {
        for (int i = 0; i < 10; i++) {
            TFHModelSubstance** p = &mBound[i];
            if (!*p) {
                return p;
            }
        }
        return 0;
    }

    /* 0x00 */ TFHAnimData* mData;
    /* 0x04 */ TFHSubstNodeAnimation* mAnim;
    /* 0x08 */ TFHModelSubstance* mBound[10]; // models bound to the animation
    /* 0x30 */ u32 mCount;
    /* 0x34 */ TFHModelSubstance* mParts[10]; // models loaded for it
    /* 0x5C */ u8 mSize[0x60 - 0x5C];
    /* 0x60 */ u8 mOwned;
    /* 0x61 */ u8 mAutoFree;
};

// The live models (Renderer).
struct ModelEntry {
    /* 0x0 */ ModelEntry* mNext;
    /* 0x4 */ u8 mUsed;
    /* 0x8 */ TFHModelSubstance* mModel;
};

struct ModelList {
    // Trivially copyable: Remove's Erase(Find(v)) then returns the found
    // iterator through a stack temporary and copies it into Erase's parameter.
    struct Iterator {
        Iterator() {}
        Iterator(ModelList* list, ModelEntry* entry) : mList(list), mEntry(entry) {}
        ModelEntry& operator*() {
            if (!mEntry) {
                while (true) {
                }
            }
            return *mEntry;
        }
        void operator++() {
            if (mEntry) {
                mEntry = mEntry->mNext;
            }
        }

        ModelList* mList;
        ModelEntry* mEntry;
    };

    Iterator Find(TFHModelSubstance* model) {
        for (Iterator it(this, mHead); it.mEntry; ++it) {
            if ((*it).mModel == model) {
                return it;
            }
        }
        return Iterator(0, 0);
    }

    bool Erase(Iterator it) {
        if (!it.mList) {
            return false;
        }
        ModelEntry** p = &mHead;
        while (*p) {
            if (*p == it.mEntry) {
                *p = it.mEntry->mNext;
                if (it.mEntry) {
                    it.mEntry->mUsed = 0;
                    it.mEntry->mNext = 0;
                }
                return true;
            }
            p = &(*p)->mNext;
        }
        return false;
    }

    bool Remove(TFHModelSubstance* model) { return Erase(Find(model)); }

    /* 0x0 */ ModelEntry* mHead;
    /* 0x4 */ u8 _4[0x2EF0 - 0x4];
};

extern ModelList gDrawnModels;

extern "C" {
TFHModelSubstance* CreateModuleInstance(u32 id, void* block, u32 size, int a);
void DestroyInstance(TFHModelSubstance* model);
void AddToDrawList(TFHModelSubstance* model);
void StopAnimGroup(ModelGroup* group);
void SetSubstanceVariant(TFHModelSubstance* model, u8 variant);

int ModelGroupCreateAnim(ModelGroup* group, TFHAnimData* data, u32* heap);
void ModelGroupFreeContents(ModelGroup* group);
}

extern "C" ModelGroup* ModelGroupInit(ModelGroup* group, TFHAnimData* data, u32* heap) {
    group->mData = 0;
    group->mAnim = 0;
    group->mCount = 0;
    group->mOwned = 0;
    group->mAutoFree = 0;
    memset(group->mBound, 0, sizeof(group->mBound));
    if (ModelGroupCreateAnim(group, data, heap) < 0) {
        ModelGroupFreeContents(group);
    }
    return group;
}

extern "C" ModelGroup* ModelGroupDestroy(ModelGroup* group, s16 del) {
    if (group) {
        StopAnimGroup(group);
        ModelGroupFreeContents(group);
        if (del > 0) {
            while (true) {
            }
        }
    }
    return group;
}

// Binds a model to the animation.
extern "C" int ModelGroupBind(ModelGroup* group, TFHModelSubstance* model) {
    if (!model) {
        while (true) {
        }
    }
    TFHModelSubstance** slot = group->FreeSlot();
    if (!slot) {
        return -1;
    }
    if (group->mAnim->Bind(model, ((TFHAnimData*)model->mModule)->mId) < 0) {
        return -1;
    }
    *slot = model;
    return 0;
}

// Lists the ids of the models the animation needs.
extern "C" u32 ModelGroupNeededIds(ModelGroup* group, u32* ids, u32 max) {
    u32 count = 0;
    group->mAnim->CollectUnbound(&count, ids, max);
    return count;
}

// Loads the models the animation needs.
extern "C" void ModelGroupLoadModels(ModelGroup* group) {
    if (group->mCount != 0) {
        while (true) {
        }
    }
    memset(group->mParts, 0, sizeof(group->mParts));
    u32 count = 0;
    u32 ids[10];
    group->mAnim->CollectUnbound(&count, ids, 10);
    for (u32 i = 0; i < count; i++) {
        group->mParts[group->mCount] = CreateModuleInstance(ids[i], 0, 0, 4);
        if (group->mParts[group->mCount]) {
            ModelGroupBind(group, group->mParts[group->mCount]);
            group->mCount++;
        }
    }
}

extern "C" void ModelGroupAddToDraw(ModelGroup* group) {
    for (u32 i = 0; i < group->mCount; i++) {
        if (group->mParts[i]) {
            AddToDrawList(group->mParts[i]);
        }
    }
}

// Takes the models off the live list.
extern "C" void ModelGroupRemoveFromLive(ModelGroup* group) {
    for (u32 i = 0; i < group->mCount; i++) {
        TFHModelSubstance* part = group->mParts[i];
        if (part) {
            gDrawnModels.Remove(part);
        }
    }
}

// Moves the models.
extern "C" void ModelGroupSetPos(ModelGroup* group, const Vec* pos) {
    for (u32 i = 0; i < group->mCount; i++) {
        if (group->mParts[i]) {
            TFHRootPose* root = RootOf(group->mParts[i]);
            root->mPos.x = pos->x;
            root->mPos.y = pos->y;
            root->mPos.z = pos->z;
        }
    }
}

// Turns the models.
extern "C" void ModelGroupSetRot(ModelGroup* group, const Vec* rot) {
    for (u32 i = 0; i < group->mCount; i++) {
        if (group->mParts[i]) {
            TFHRootPose* root = RootOf(group->mParts[i]);
            root->mRot.x = rot->x;
            root->mRot.y = rot->y;
            root->mRot.z = rot->z;
            root->mRot.x = WrapAngle(root->mRot.x);
            root->mRot.y = WrapAngle(root->mRot.y);
            root->mRot.z = WrapAngle(root->mRot.z);
        }
    }
}

extern "C" void ModelGroupSetVariant(ModelGroup* group, u8 variant) {
    for (u32 i = 0; i < group->mCount; i++) {
        if (group->mParts[i]) {
            SetSubstanceVariant(group->mParts[i], variant);
        }
    }
}

// Advances the animation.
extern "C" void ModelGroupUpdateAnim(ModelGroup* group) {
    group->Anim()->Update();
}

// Creates the animation from data.
extern "C" int ModelGroupCreateAnim(ModelGroup* group, TFHAnimData* data, u32* heap) {
    if (!data) {
        while (true) {
        }
    }
    group->mAnim = 0;
    for (u32 i = 0; i < data->mCount; i++) {
        TFHNode* node = data->mNodes[i];
        if (node->mType == 7) {
            group->mAnim =
                (TFHSubstNodeAnimation*)node->CreateInstance(heap, (TFHModelSubstance*)group);
            break;
        }
    }
    if (!group->mAnim) {
        return -1;
    }
    group->mData = data;
    return 0;
}

extern "C" void ModelGroupFreeContents(ModelGroup* group) {
    for (u32 i = 0; i < group->mCount; i++) {
        if (group->mParts[i]) {
            DestroyInstance(group->mParts[i]);
            group->mParts[i] = 0;
        }
    }
    group->mCount = 0;
    memset(group->mBound, 0, sizeof(group->mBound));
    if (group->mAnim) {
        group->mAnim->~TFHSubstNodeAnimation();
        group->mAnim = 0;
    }
    group->mData = 0;
}

// The heap size of the animation of data.
extern "C" void ModelGroupAnimHeapSize(u32* heap, TFHAnimData* data) {
    if (!data) {
        while (true) {
        }
    }
    for (u32 i = 0; i < data->mCount; i++) {
        TFHNode* node = data->mNodes[i];
        if (node->mType == 7) {
            node->CalcInstanceSize(heap);
            break;
        }
    }
}
