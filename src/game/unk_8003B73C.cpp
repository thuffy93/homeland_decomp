// main.dol 0x8003B73C-0x8003B87C: load and skip the 4-byte field at +4 of a
// TFH object. fn_8003B73C is the slot at +0xC of TFHNode's vtable (0x801716BC,
// in unk_8003B87C), so this is probably TFHNode's (or TFHBase's) loader. The
// third argument the callers pass is unused. Names stay at their addresses
// until the classes are worked out.
#include "game/main/DataStream.h"

struct TFHObjectHead {
    /* 0x0 */ void* mVtable;
    /* 0x4 */ u32 mId;
};

extern "C" void fn_8003B73C(TFHObjectHead* obj, DataStream* stream) {
    stream->Read(&obj->mId, 4);
}

extern "C" void fn_8003B778(TFHObjectHead* obj, DataStream* stream) {
    stream->Seek(4, 0);
}
