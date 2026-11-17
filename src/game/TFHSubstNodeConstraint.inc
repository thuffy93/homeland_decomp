// The part every TFHSubstNodeConstraint* unit shares: the constructor and
// the target binding. Define CLS (the substance class) and NODE (its node
// class) before including.
#include "game/main/TFHSubstNodeReady.h"

CLS::CLS(NODE* node, u32* heap, TFHModelSubstance* owner)
    : TFHSubstNodeConstraint(owner), mNode(node), mTarget(0) {
    mType = mNode->mType;
    SetReady();
}

void CLS::Vfunc14(TFHModelSubstance* model) {
    TFHReference& ref = mNode->mTarget;
    if (ref.IsSet() && ref.mId == 0xFFFFFFFF) {
        mTarget = (TFHSubstNodeTransform*)model->GetNode(ref.mIndex);
    }
}

void CLS::Vfunc18(TFHSubstLink* link) {
    if (TFHLinkMatches(mNode->mTarget, link)) {
        mTarget = (TFHSubstNodeTransform*)link->mTarget;
    }
}

void CLS::Vfunc1C(TFHModelSubstance* model, u32 id) {
    TFHSubstNode* target = mNode->mTarget.Resolve(model, id);
    if (target != 0) {
        mTarget = (TFHSubstNodeTransform*)target;
    }
}

int CLS::Vfunc28() {
    if (mTarget != 0 && !(mTarget->mFlags & 2)) {
        return 0;
    }
    return 1;
}
