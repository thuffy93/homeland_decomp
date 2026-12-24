// The part every TFHSubstNodeConstraint* unit shares: the constructor and
// the target binding. Define CLS (the substance class) and NODE (its node
// class) before including.
#include "game/main/TFHSubstNodeReady.h"

// Normalizes the three row vectors of m's rotation part.
static inline void NormalizeRows(Mtx m) {
    Vec v;
    v.x = m[0][0];
    v.y = m[0][1];
    v.z = m[0][2];
    PSVECNormalize(&v, &v);
    m[0][0] = v.x;
    m[0][1] = v.y;
    m[0][2] = v.z;
    v.x = m[1][0];
    v.y = m[1][1];
    v.z = m[1][2];
    PSVECNormalize(&v, &v);
    m[1][0] = v.x;
    m[1][1] = v.y;
    m[1][2] = v.z;
    v.x = m[2][0];
    v.y = m[2][1];
    v.z = m[2][2];
    PSVECNormalize(&v, &v);
    m[2][0] = v.x;
    m[2][1] = v.y;
    m[2][2] = v.z;
}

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

void CLS::Vfunc18(const TFHSubstLink* link) {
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

bool CLS::Vfunc28() {
    if (mTarget != 0 && !(mTarget->mFlags & 2)) {
        return 0;
    }
    return 1;
}
