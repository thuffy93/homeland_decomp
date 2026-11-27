/*
 * The HVQM4 player's allocator hooks (start.rel): by default HVQM4Alloc and
 * HVQM4Free use OS heap 3. Names other than HVQM4Alloc/HVQM4Free are
 * placeholders.
 */
#include <dolphin/os.h>

static void* AllocDefault(u32 size)
{
  return OSAllocFromHeap(3, size);
}

static void FreeDefault(void* p)
{
  OSFreeToHeap(3, p);
}

static void* (*sAlloc)(u32 size) = AllocDefault;
static void (*sFree)(void* p) = FreeDefault;

void* HVQM4Alloc(u32 size)
{
  return sAlloc(size);
}

void HVQM4Free(void* p)
{
  sFree(p);
}
