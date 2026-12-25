// Formats a frame count (30 per second) as minutes and seconds into a
// static buffer, with main.dol's format strings. Placeholder names.
#include "types.h"
extern "C" int sprintf(char* s, const char* format, ...);

extern "C" const char* const gMsgStartsInFormat; // "starts in %2d min %2d sec, %2d players"
extern "C" const char* const gMsgEndsInFormat;

static char sText[256];
static char sText2[256];

const char* FormatTime(u32 frames, int extra) {
    u32 seconds = frames / 30;
    sprintf(sText, gMsgStartsInFormat, seconds / 60, seconds % 60, extra);
    return sText;
}

const char* FormatTime2(u32 frames) {
    u32 seconds = frames / 30;
    sprintf(sText2, gMsgEndsInFormat, seconds / 60, seconds % 60);
    return sText2;
}
