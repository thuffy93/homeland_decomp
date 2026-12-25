// main.dol 0x8003E6B8-0x8003F148: TFHNodeMaterialEx, an extended material
// node: three record arrays (the first with a word table each, the last
// with a texture reference each) carved from the load heap; and the factory
// of its TFHSubstNodeMaterialEx. The unit also holds the first (kept)
// copies of the TFHSubstNodeMaterial vtable, GetId and destructor.
#include "game/main/TFHSubstNode.h"

void TFHNodeMaterialEx::Load(DataStream* stream, u32* heap) {
    TFHNodeMaterial::Load(stream, heap);
    stream->Read(&mCountA, 4);
    stream->Read(&mCountB, 4);
    stream->Read(&mTexCount, 4);
    stream->Read(&mTevColor0, 4);
    stream->Read(&mTevColor1, 4);
    mChannels = (TFHMatExA*)*heap;
    *heap += (mCountA * sizeof(TFHMatExA) + 3) & ~3;
    for (u32 i = 0; i < mCountA; i++) {
        TFHMatExA* a = &mChannels[i];
        stream->Read(&a->mLighting, 4);
        stream->Read(&a->mMatColor, 4);
        stream->Read(&a->mAmbCount, 4);
        stream->Read(&a->mSceneAmbient, 1);
        stream->Read(&a->mMatSrc, 4);
        stream->Read(&a->mAmbSrc, 4);
        stream->Read(&a->mRange, 4);
        a->mAmbColors = (Color*)*heap;
        *heap += (a->mAmbCount * 4 + 3) & ~3;
        for (u32 j = 0; j < a->mAmbCount; j++) {
            stream->Read(&a->mAmbColors[j], 4);
        }
    }
    mTevStages = (TFHMatExB*)*heap;
    *heap += (mCountB * sizeof(TFHMatExB) + 3) & ~3;
    for (u32 i = 0; i < mCountB; i++) {
        TFHMatExB* b = &mTevStages[i];
        stream->Read(&b->mColorA, 4);
        stream->Read(&b->mColorB, 4);
        stream->Read(&b->mColorC, 4);
        stream->Read(&b->mColorD, 4);
        stream->Read(&b->mColorOp, 4);
        stream->Read(&b->mColorBias, 4);
        stream->Read(&b->mColorScale, 4);
        stream->Read(&b->mColorClamp, 1);
        stream->Read(&b->mColorOutReg, 4);
        stream->Read(&b->mAlphaA, 4);
        stream->Read(&b->mAlphaB, 4);
        stream->Read(&b->mAlphaC, 4);
        stream->Read(&b->mAlphaD, 4);
        stream->Read(&b->mAlphaOp, 4);
        stream->Read(&b->mAlphaBias, 4);
        stream->Read(&b->mAlphaScale, 4);
        stream->Read(&b->mAlphaClamp, 1);
        stream->Read(&b->mAlphaOutReg, 4);
        stream->Read(&b->mChannel, 4);
        stream->Read(&b->mTexMap, 4);
    }
    mTexs = (TFHMatExTex*)*heap;
    *heap += (mTexCount * sizeof(TFHMatExTex) + 3) & ~3;
    for (u32 i = 0; i < mTexCount; i++) {
        TFHMatExTex* tex = &mTexs[i];
        tex->mRef = new (heap) TFHReference;
        tex->mRef->Load(stream, heap);
        stream->Read(&tex->mImage, 4);
        stream->Read(&tex->mTexGen, 4);
        stream->Read(&tex->mTiling, 8);
        stream->Read(&tex->mOffset, 8);
        stream->Read(&tex->mRotation, 4);
    }
    if (mCountA == 0 && mTexCount == 0) {
        while (true) {}
    }
}

void TFHNodeMaterialEx::CalcSize(u32* size, DataStream* stream) {
    TFHNodeMaterial::CalcSize(size, stream);
    u32 countA;
    stream->Read(&countA, 4);
    u32 countB;
    stream->Read(&countB, 4);
    u32 texCount;
    stream->Read(&texCount, 4);
    stream->Seek(8, 0);
    *size += (countA * sizeof(TFHMatExA) + 3) & ~3;
    for (u32 i = 0; i < countA; i++) {
        stream->Seek(8, 0);
        u32 wordCount;
        stream->Read(&wordCount, 4);
        stream->Seek(0xD, 0);
        *size += (wordCount * 4 + 3) & ~3;
        stream->Seek(wordCount * 4, 0);
    }
    *size += (countB * sizeof(TFHMatExB) + 3) & ~3;
    stream->Seek(countB * 0x4A, 0);
    *size += (texCount * sizeof(TFHMatExTex) + 3) & ~3;
    for (u32 i = 0; i < texCount; i++) {
        *size += sizeof(TFHReference);
        TFHReference::CalcSize(size, stream);
        stream->Seek(0x1C, 0);
    }
}

void TFHNodeMaterialEx::CalcInstanceSize(u32* heap) {
    *heap += sizeof(TFHSubstNodeMaterialEx);
    TFHSubstNodeMaterialEx::CalcSize(heap, this);
}

void* TFHNodeMaterialEx::CreateInstance(u32* heap, TFHModelSubstance* owner) {
    TFHSubstNodeMaterialEx* inst = new (heap) TFHSubstNodeMaterialEx(this, heap, owner);
    if (inst != 0 && !(inst->mFlags & 1)) {
        inst->~TFHSubstNodeMaterialEx();
        inst = 0;
    }
    return inst;
}
