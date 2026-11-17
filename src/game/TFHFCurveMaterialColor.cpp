#include "game/main/TFHFCurve.h"

void TFHFCurveMaterialColor::Load(DataStream* stream, u32* heap) {
    stream->Read(&mIndex, 4);
    TFHFCurveStandard::Load(stream, heap);
}

void TFHFCurveMaterialColor::CalcSize(u32* size, DataStream* stream) {
    stream->Seek(4, 0);
    TFHFCurveStandard::CalcSize(size, stream);
}
