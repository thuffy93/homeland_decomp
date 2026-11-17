// main.dol 0x800442F8-0x800446DC: TFHSubstNodeConstraintScale, the instance
// of a scale constraint: it scales the constrained matrix by the lengths of
// the target matrix's axes.
#define CLS TFHSubstNodeConstraintScale
#define NODE TFHNodeConstraintScale
#include "game/TFHSubstNodeConstraint.inc"

extern "C" void PSMTXScale(Mtx m, f32 x, f32 y, f32 z);

static Vec sAxisZ;
static Vec sAxisY;
static Vec sAxisX;

void TFHSubstNodeConstraintScale::Vfunc30(MtxPtr mtx, u8 world) const {
    Mtx targetMtx;
    TFHSubstNodeTransform* target = mTarget;
    if (target == 0) {
        while (true) {}
    }
    if (world) {
        target->CalcWorldMatrix(targetMtx);
    } else {
        PSMTXCopy(target->mMtx, targetMtx);
    }
    Vec ax = sAxisX;
    Vec ay = sAxisY;
    Vec az = sAxisZ;
    Mtx scale;
    ax.x = targetMtx[0][0];
    ax.y = targetMtx[1][0];
    ax.z = targetMtx[2][0];
    ay.x = targetMtx[0][1];
    ay.y = targetMtx[1][1];
    ay.z = targetMtx[2][1];
    az.x = targetMtx[0][2];
    az.y = targetMtx[1][2];
    az.z = targetMtx[2][2];
    f32 x = PSVECMag(&ax);
    f32 y = PSVECMag(&ay);
    PSMTXScale(scale, x, y, PSVECMag(&az));
    PSMTXConcat(mtx, scale, mtx);
}
