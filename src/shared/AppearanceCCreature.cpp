// A creature's model (alone and client): the skeleton with its animations,
// scale and pose, the creature-level effects drawn with it, and the
// per-frame updates. Names are placeholders.
// NONMATCHING: in progress (14 of 71 functions written; 13 match, Scale
// 99.5%).
#include "game/CCreature.h"
#include "game/main/TFHFCurve.h"
#include "game/main/TFHSubstNode.h"

f32 GetMassRatio(int a, int b);

// A creature kind's animations: the default one and sixteen by slot.
struct CreatureAnims {
    int mDefault;
    int mIds[16];
};
extern const CreatureAnims gCreatureAnims[];

// Extra animations of some creature kinds, by animation number.
struct AnimOverride {
    int mAnim;
    int mId;
    int unk8;
};
struct AnimOverrides {
    int mKind;
    const AnimOverride* mItems;
    u32 mCount;
};
extern AnimOverrides gAnimOverrides[];

static inline TFHSubstNodeTransform* Root(ModelSkeleton* model) {
    return model->mBones ? (TFHSubstNodeTransform*)model->mBones[0] : 0;
}

AppearanceCCreature::AppearanceCCreature(CCreature* owner) {
    mBC24 = 0;
    mAnim = 0;
    mBC2C = 0;
    mBC30 = 0;
    mBC34 = 0;
    mBC38 = 0;
    mBC3C = 0;
    mOwner = owner;
    mKind = 0;
    m50 = -1;
    mBC54 = 0;
    mBC56 = 0;
    mBC5A = 0;
    mBC5C = 0;
    mBC5E = 0;
    mBC60 = -1;
    mBC61 = -1;
    mBC62 = -1;
    mBC6E = 1;
    mBC6F = 1;
    mBC78 = 0;
    mShadowOn = 1;
    mBC7E = 0;
    mBC80 = 0;
    mBC90 = 0;
}

const AnimOverride* FindAnimOverride(int model, int anim);

// The ID of a model's animation (-1 for the default one).
int AnimationId(int model, int anim) {
    int id = -1;
    if (anim < 16) {
        int kind = gCreatureKindTable[model];
        if (anim == -1) {
            id = gCreatureAnims[kind].mDefault;
        } else {
            id = gCreatureAnims[kind].mIds[anim];
        }
    } else {
        const AnimOverride* item = FindAnimOverride(model, anim);
        if (item) {
            id = item->mId;
        }
    }
    return id;
}

const AnimOverride* FindAnimOverride(int model, int anim) {
    int kind = gCreatureKindTable[model];
    for (const AnimOverrides* table = gAnimOverrides; table->mItems; table++) {
        if (kind == table->mKind) {
            const AnimOverride* item = table->mItems;
            for (u32 i = 0; i < table->mCount; i++, item++) {
                if (anim == item->mAnim) {
                    return item;
                }
            }
            break;
        }
    }
    return 0;
}

void AppearanceCCreature::Sync() {
    SyncModel();
}

void AppearanceCCreature::SetPosition(const Vec3* pos) {
    Appearance::SetPosition(pos);
}

void AppearanceCCreature::SetAngle(f32 angle) {
    if (mMode != 2) {
        Appearance::SetAngle(angle);
    }
}

Vec3 AppearanceCCreature::Position() {
    TFHSubstNodeTransform* root = Root(mSkeleton);
    Vec3 pos;
    pos.x = root->mPos.x;
    pos.y = root->mPos.y;
    pos.z = root->mPos.z;
    return pos;
}

f32 AppearanceCCreature::Scale() {
    if (mKind != 0) {
        if (mOwner->GetStatus()->mState == 0x11 && (mOwner->mType & 0x10)) {
            return GetMassRatio(mOwner->unk2, mKind);
        }
        return gModelInfo[mKind].mScale;
    }
    return 1.0f;
}

void AppearanceCCreature::SetScale(f32 scale) {
    f32 s = scale * Scale();
    TFHSubstNodeTransform* root = Root(mSkeleton);
    root->mScale.x = s;
    root->mScale.y = s;
    root->mScale.z = s;
}

void AppearanceCCreature::ClearFlag69() {
    mBC69 = 0;
    mOwner->SetFlagPair(0, 0);
}

void AppearanceCCreature::Shake(f32 time) {
    if (mMode != 2 && mAnim) {
        TFHSubstNodeAnimation* node = mAnim->mNode;
        node->mTime = time;
        node->WrapTime();
    }
}

void AppearanceCCreature::ShakeToEnd() {
    if (mMode != 2 && mAnim) {
        TFHSubstNodeAnimation* node = mAnim->mNode;
        node->mTime = node->mNode->mEndTime;
        node->WrapTime();
    }
}

void AppearanceCCreature::SetPose(int pose) {
    if (mMode != 2 && mAnim) {
        *(s8*)&mAnim->mNode->mLoop = pose;
    }
}

void AppearanceCCreature::SetGlow(f32 speed) {
    if (mMode != 2 && mAnim) {
        mAnim->mNode->mSpeed = speed;
    }
}
