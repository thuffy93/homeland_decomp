// main.dol 0x80042580-0x80042738: a reference from one TFH object to another
// by (id, index), with its resolve, load and skip functions. TFH objects
// embed it (e.g. at +0xC in unk_8003D544's class). Names are guesses; the
// functions keep their address names.
#include "game/main/DataStream.h"

struct TFHRefTable {
    /* 0x0 */ u8 _0[8];
    /* 0x8 */ void** mItems;
    /* 0xC */ u32 mCount;

    void* Get(u32 i) const {
        if (!(i < mCount)) {
            while (true) {}
        }
        return mItems[i];
    }
};

struct TFHRef {
    /* 0x0 */ void* mVtable;
    /* 0x4 */ u32 mId;    // 0xFFFFFFFF: none
    /* 0x8 */ u32 mIndex;
};

extern "C" void* fn_80042580(TFHRef* ref, TFHRefTable* table, u32 id) {
    if (ref->mId != 0xFFFFFFFF && ref->mId == id && ref->mIndex < table->mCount) {
        return table->Get(ref->mIndex);
    }
    return 0;
}

extern "C" void fn_800425C8(TFHRef* ref, DataStream* stream) {
    stream->Read(&ref->mId, 4);
    stream->Read(&ref->mIndex, 4);
}

extern "C" void fn_80042634(TFHRef* ref, DataStream* stream) {
    stream->Seek(8, 0);
}
