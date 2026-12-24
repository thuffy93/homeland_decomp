// The library heap of the client's mps layer. Placeholder names.
#include "types.h"
#include "game/mtStream.h"

static mtStaticMemoryManager sStaticHeap;
static mtDynamicMemoryManager sDynamicHeap;

extern "C" void MpsHeapReserve(u32 size) {
    sStaticHeap.Reserve(size);
}

extern "C" void MpsHeapUnreserve(u32 size) {
    sStaticHeap.Unreserve(size);
}

extern "C" u32 MpsHeapSize() {
    return sStaticHeap.GetSize();
}

extern "C" u32 MpsHeapInit(void* mem, u32 size) {
    return (u32)sStaticHeap.Init(mem, size);
}

extern "C" void MpsHeapRelease() {
    sStaticHeap.Release();
}

extern "C" void* MpsHeapAlloc(u32 size) {
    return sStaticHeap.Alloc(size);
}

extern "C" void MpsHeapFree(void* p) {
    sStaticHeap.Free(p);
}
