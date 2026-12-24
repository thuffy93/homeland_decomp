#include "game/main/TFHFCurve.h"

void TFHFCurveObjectPolygonBlendWeight::Load(DataStream* stream, u32* heap) {
    stream->Read(&mIndex, 1);
    TFHFCurveStandard::Load(stream, heap);
}

void TFHFCurveObjectPolygonBlendWeight::Apply(void* target, TFHFCurveState* state, f32 time) const {
    ((TFHPolygonTarget*)target)->SetWeight((const u8)mIndex, Evaluate(&mData, state, time));
}

void TFHFCurveObjectPolygonBlendWeight::CalcSize(u32* size, DataStream* stream) {
    stream->Seek(1, 0);
    TFHFCurveStandard::CalcSize(size, stream);
}
