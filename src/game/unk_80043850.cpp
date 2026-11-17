// main.dol 0x80043850-0x80043B1C: TFHSubstNodeConstraintChild, the
// instance of a child-of constraint: it binds to the transform substance
// its node references and hands out that transform's matrix.
#include "game/main/TFHSubstNodeReady.h"

TFHSubstNodeConstraintChild::TFHSubstNodeConstraintChild(TFHNodeConstraintChild* node, u32* heap,
                                                         TFHModelSubstance* owner)
    : TFHSubstNodeConstraint(owner), mNode(node), mTarget(0) {
    mType = mNode->mType;
    SetReady();
}

void TFHSubstNodeConstraintChild::Vfunc14(TFHModelSubstance* model) {
    TFHReference& ref = mNode->mTarget;
    if (ref.IsSet() && ref.mId == 0xFFFFFFFF) {
        mTarget = (TFHSubstNodeTransform*)model->GetNode(ref.mIndex);
    }
}

void TFHSubstNodeConstraintChild::Vfunc18(TFHSubstLink* link) {
    if (TFHLinkMatches(mNode->mTarget, link)) {
        mTarget = (TFHSubstNodeTransform*)link->mTarget;
    }
}

void TFHSubstNodeConstraintChild::Vfunc1C(TFHModelSubstance* model, u32 id) {
    TFHSubstNode* target = mNode->mTarget.Resolve(model, id);
    if (target != 0) {
        mTarget = (TFHSubstNodeTransform*)target;
    }
}

int TFHSubstNodeConstraintChild::Vfunc28() {
    if (mTarget != 0 && !(mTarget->mFlags & 2)) {
        return 0;
    }
    return 1;
}

void TFHSubstNodeConstraintChild::Vfunc30(MtxPtr mtx, u8 world) const {
    TFHSubstNodeTransform* target = mTarget;
    if (target == 0) {
        while (true) {}
    }
    if (world) {
        target->CalcWorldMatrix(mtx);
    } else {
        PSMTXCopy(target->mMtx, mtx);
    }
}
