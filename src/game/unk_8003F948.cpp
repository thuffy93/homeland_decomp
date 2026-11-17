// main.dol 0x8003F948-0x8003FC80: TFHNodeObjectLightPoint, the point light
// node, and the factory of its TFHSubstNodeObjectLightPoint.
#include "game/main/TFHSubstNode.h"

void TFHNodeObjectLightPoint::Load(DataStream* stream, u32* heap) {
    TFHNodeObjectLight::Load(stream, heap);
    stream->Read(&m10, 4);
    stream->Read(&m14, 4);
    m14 = 20.0f;
    stream->Read(&m18, 4);
    stream->Read(&m1C, 4);
    stream->Read(&m20, 4);
}

void TFHNodeObjectLightPoint::CalcInstanceSize(u32* heap) {
    *heap += sizeof(TFHSubstNodeObjectLightPoint);
}

void* TFHNodeObjectLightPoint::CreateInstance(u32* heap, TFHModelSubstance* owner) {
    TFHSubstNodeObjectLightPoint* inst = new (heap) TFHSubstNodeObjectLightPoint(this, heap, owner);
    if (inst != 0 && !(inst->mFlags & 1)) {
        inst->~TFHSubstNodeObjectLightPoint();
        inst = 0;
    }
    return inst;
}

void TFHNodeObjectLightPoint::CalcSize(u32* size, DataStream* stream) {
    TFHNodeObjectLight::CalcSize(size, stream);
    stream->Seek(0x14, 0);
}
