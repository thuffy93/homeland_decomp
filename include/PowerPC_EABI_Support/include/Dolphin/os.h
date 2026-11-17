#ifndef _PPCEABI_COMPAT_DOLPHIN_OS_H
#define _PPCEABI_COMPAT_DOLPHIN_OS_H

// Minimal stand-in for pikmin2's include/Dolphin/os.h: only the Dolphin OS
// declarations that the vendored Runtime / MSL_C / TRK sources use. It lives in
// the PowerPC_EABI_Support include root, so it never reaches game code.

#include "types.h"
#include "Dolphin/OS/OSContext.h"
#include "Dolphin/OS/OSInterrupt.h"
#include "Dolphin/OS/OSUtil.h"

#ifdef __cplusplus
extern "C" {
#endif

void OSReport(const char* message, ...);
void OSPanic(const char* file, int line, const char* message, ...);
void OSResetSystem(int reset, u32 resetCode, BOOL forceMenu);
BOOL OSEnableScheduler(void);
void PPCHalt(void);

void* OSGetArenaHi(void);
void* OSGetArenaLo(void);
void OSSetArenaHi(void* addr);
void OSSetArenaLo(void* addr);

typedef int OSHeapHandle;
extern volatile OSHeapHandle __OSCurrHeap;
void* OSInitAlloc(void* arenaStart, void* arenaEnd, int maxHeaps);
OSHeapHandle OSCreateHeap(void* start, void* end);
OSHeapHandle OSSetCurrentHeap(OSHeapHandle heap);
void OSFreeToHeap(OSHeapHandle heap, void* ptr);

#ifdef __cplusplus
}
#endif

#endif
