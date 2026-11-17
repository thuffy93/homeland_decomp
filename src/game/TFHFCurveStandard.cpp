#include "game/main/TFHFCurve.h"

TFHFCurveStandard::~TFHFCurveStandard() {
    mData.mCount = 0;
    mData.mKeys = 0;
}

void TFHFCurveStandard::Load(DataStream* stream, u32* heap) {
    TFHFCurve::Load(stream, heap);
    LoadData(stream, heap, &mData);
}

void TFHFCurveStandard::CalcSize(u32* size, DataStream* stream) {
    TFHFCurve::CalcSize(size, stream);
    CalcDataSize(size, stream);
}
