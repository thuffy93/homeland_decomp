// main.dol 0x80043B1C-0x80043FC8: TFHSubstNodeConstraintOrient, the instance
// of an orient constraint: it gives the constrained matrix the target's
// rotation (both stripped of translation and scale).
#define CLS TFHSubstNodeConstraintOrient
#define NODE TFHNodeConstraintOrient
#include "game/TFHSubstNodeConstraint.inc"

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

void TFHSubstNodeConstraintOrient::Vfunc30(MtxPtr mtx, u8 world) const {
    Mtx targetMtx;
    Mtx rot;
    Mtx inv;
    TFHSubstNodeTransform* target = mTarget;
    if (target == 0) {
        while (true) {}
    }
    if (world) {
        target->CalcWorldMatrix(targetMtx);
    } else {
        PSMTXCopy(target->mMtx, targetMtx);
    }
    PSMTXCopy(targetMtx, rot);
    rot[0][3] = 0.0f;
    rot[1][3] = 0.0f;
    rot[2][3] = 0.0f;
    NormalizeRows(rot);
    PSMTXCopy(mtx, inv);
    inv[0][3] = 0.0f;
    inv[1][3] = 0.0f;
    inv[2][3] = 0.0f;
    PSMTXInverse(inv, inv);
    NormalizeRows(inv);
    PSMTXConcat(inv, rot, rot);
    PSMTXConcat(mtx, rot, mtx);
}
