// main.dol 0x800317CC-0x800321D4: the message log: up to 15 lines of text on
// screen that fade in one after another (or type out a character at a time)
// and fade out together. Names are guesses.
#include "game/main/Frame.h"

extern "C" {
char* strcpy(char* dst, const char* src);
char* strncpy(char* dst, const char* src, unsigned long n);
unsigned long strlen(const char* s);
void* memset(void* dst, int c, unsigned long n);
void GXSetChanMatColor(u32 chan, TextColor color);
void GXSetTevColorIn(int stage, int a, int b, int c, int d);
void GXSetTevColorOp(int stage, int op, int bias, int scale, int clamp, int reg);
void GXSetBlendMode(int type, int src, int dst, int op);
// Text (Font.cpp).
int TextPixelWidth(const char* text); // width
int PutFontText(s16 x, s16 y, int color, const char* text);
extern s16 gFontGlyphSize;
extern s16 gFontLineSpacing;
// 2D drawing (unk_8002EF60).
void SetScreenProjection();
void SetupScreenFont();

void ClearMessageLogLines();
void ResetMessageLog();
void SetMessageLogLayout(u8 center, u8 middle, int lines, int spacing);
}

struct LogPos {
    s16 x;
    s16 y;
};

u8 gMessageLogCenterLines;           // center each line
u8 gMessageLogCenterBlock;           // center the block vertically
int gMessageLogLayoutLines;          // lines to center for (0: those shown)
int gMessageLogLineSpacing;          // line spacing
u8 gMessageLogShowAll;           // show all lines at once
u8 gMessageLogFadingOut;           // fading out
int gMessageLogCurrentLine;          // the line appearing
int gMessageLogHead;          // the oldest line
LogPos gMessageLogPos;       // position
u16 gMessageLogCharFrames;          // frames per character (0: whole lines)
u16 gMessageLogFadeFrames;          // fade frames
TextColor gMessageLogColor;    // text color
u16 gMessageLogFontSize;          // font size
u16 gMessageLogAlpha;          // alpha of the appearing line
u16 gMessageLogCharsShown;          // characters shown of the appearing line
u16 gMessageLogTimer;          // fade timer
char gMessageLogLines[15][59]; // the lines (a ring)

// Whether c starts a two-byte shift-JIS character.
static inline bool IsLeadByte(u32 c) {
    return (c >= 0x81 && c <= 0x9F) || (c >= 0xE0 && c <= 0xEF) || c == 0xFD || c == 0xFE || c >= 0x100;
}

// Sets the 2D text size (Font.cpp's state).
static inline void SetTextSize(s16 size) {
    gFontGlyphSize = size << 4;
    gFontLineSpacing = 2;
}

extern "C" void InitMessageLog() {
    SetMessageLogLayout(1, 1, 0, 0);
    ResetMessageLog();
    TextColor white = {0xFF, 0xFF, 0xFF, 0xFF};
    gMessageLogCharFrames = 0;
    gMessageLogFadeFrames = 0;
    gMessageLogShowAll = 0;
    gMessageLogAlpha = 0;
    gMessageLogFadingOut = 0;
    gMessageLogPos.x = 60;
    gMessageLogPos.y = 200;
    gMessageLogFontSize = 20;
    gMessageLogColor.r = white.r;
    gMessageLogColor.g = white.g;
    gMessageLogColor.b = white.b;
    gMessageLogColor.a = white.a;
}

extern "C" void ClearMessageLogLines() {
    for (int i = 0; i < 15; i++) {
        for (int j = 0; j < 59; j++) {
            gMessageLogLines[i][j] = 0;
        }
    }
}

extern "C" void ResetMessageLog() {
    gMessageLogCurrentLine = 0;
    gMessageLogHead = 0;
    gMessageLogFadingOut = 0;
    ClearMessageLogLines();
    gMessageLogTimer = gMessageLogFadeFrames;
}

// Copies one line's worth of text from pos into the ring; returns the
// characters used. An inline because the original's register order shows its
// locals were declared after the caller's.
static inline int AddLine(const char* text, int pos) {
    int n;
    const char* src = text + pos;
    char* dst = gMessageLogLines[gMessageLogHead];
    n = (u16)strlen(src);
    if (n <= 58) {
        strcpy(dst, src);
    } else {
        bool lead = false;
        for (n = 0; n < 58; n++, dst++) {
            *dst = *src++;
            if (!lead) {
                if ((u8)*dst >= 0x80) {
                    lead = true;
                    if (n >= 57) {
                        break;
                    }
                }
            } else {
                lead = false;
            }
        }
        *dst = 0;
    }
    gMessageLogHead = (gMessageLogHead + 1) % 15;
    return n;
}

// Adds text, wrapped into lines.
extern "C" void AddMessageLogText(const char* text) {
    int len;
    int pos;
    len = strlen(text);
    if (len >= 0x366) {
        while (true) {
        }
    }
    for (pos = 0; pos < len;) {
        pos += AddLine(text, pos);
    }
    gMessageLogTimer = gMessageLogFadeFrames;
    gMessageLogAlpha = gMessageLogFadeFrames ? 0 : 0xFF;
    gMessageLogFadingOut = 0;
}

// Advances the fades.
extern "C" void UpdateMessageLog() {
    if (gMessageLogFadingOut) {
        if (gMessageLogTimer) {
            gMessageLogTimer--;
            gMessageLogAlpha = 255.0f / gMessageLogFadeFrames * gMessageLogTimer;
        } else {
            gMessageLogAlpha = 0;
            ClearMessageLogLines();
            gMessageLogFadingOut = 0;
        }
        return;
    }
    int count = 0;
    for (int i = 0; i < 15; i++) {
        if (gMessageLogLines[i][0]) {
            count++;
        }
    }
    if (gMessageLogCharFrames) {
        if (gMessageLogTimer) {
            gMessageLogTimer--;
            if (gMessageLogFadeFrames) {
                gMessageLogAlpha = 255.0f - 255.0f / gMessageLogCharFrames * gMessageLogTimer;
            } else {
                gMessageLogAlpha = 0xFF;
            }
        } else {
            gMessageLogTimer = gMessageLogCharFrames;
            gMessageLogAlpha = 0;
            int n = 0;
            int line = gMessageLogHead;
            while (n < count) {
                char* text = gMessageLogLines[line];
                if (text[0]) {
                    if (n == gMessageLogCurrentLine) {
                        if (IsLeadByte((u8)text[gMessageLogCharsShown])) {
                            gMessageLogCharsShown += 2;
                        } else {
                            gMessageLogCharsShown += 1;
                        }
                        if (gMessageLogCharsShown >= strlen(text)) {
                            gMessageLogCurrentLine++;
                            gMessageLogCharsShown = 0;
                        }
                        return;
                    }
                    n++;
                }
                line = (line + 1) % 15;
            }
        }
    } else if (gMessageLogFadeFrames) {
        if (gMessageLogTimer) {
            gMessageLogTimer--;
            gMessageLogAlpha = 255.0f - 255.0f / gMessageLogFadeFrames * gMessageLogTimer;
        } else {
            gMessageLogAlpha = 0xFF;
        }
        if (!gMessageLogShowAll && gMessageLogCurrentLine < count && gMessageLogAlpha == 0xFF) {
            gMessageLogCurrentLine++;
            gMessageLogAlpha = 0;
            gMessageLogTimer = gMessageLogFadeFrames;
        }
    } else {
        gMessageLogAlpha = 0xFF;
    }
}

extern "C" void DrawMessageLog() {
    LogPos pos;
    char* text;
    int count;
    int n;
    int line;
    SetScreenProjection();
    SetupScreenFont();
    count = 0;
    for (int i = 0; i < 15; i++) {
        if (gMessageLogLines[i][0]) {
            count++;
        }
    }
    gMessageLogColor.a = gMessageLogAlpha;
    GXSetChanMatColor(4, gMessageLogColor);
    GXSetTevColorIn(0, 15, 8, 10, 15);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetBlendMode(1, 4, 5, 0);
    // Member by member: copying the struct makes MWCC emit this function after
    // SetMessageLogLayout.
    pos.x = gMessageLogPos.x;
    pos.y = gMessageLogPos.y;
    if (gMessageLogCenterBlock) {
        if (gMessageLogLayoutLines > 0) {
            pos.y = (480 - gMessageLogLayoutLines * gMessageLogFontSize - (gMessageLogLayoutLines - 1) * gMessageLogLineSpacing) / 2;
        } else {
            pos.y = (480 - count * gMessageLogFontSize - (count - 1) * gMessageLogLineSpacing) / 2;
        }
    }
    line = gMessageLogHead;
    for (n = 0; n < count;) {
        text = gMessageLogLines[line];
        if (text[0]) {
            SetTextSize(gMessageLogFontSize);
            if (gMessageLogCenterLines) {
                int w = TextPixelWidth(text);
                if (w < 640) {
                    pos.x = (640 - w) / 2;
                }
            }
            char buf[59];
            char lead[3];
            memset(buf, 0, sizeof(buf));
            memset(lead, 0, sizeof(lead));
            if (gMessageLogCharFrames == 0) {
                if (gMessageLogShowAll == 0) {
                    TextColor color = gMessageLogColor;
                    if (n == gMessageLogCurrentLine) {
                        color.a = gMessageLogAlpha;
                    } else if (n < gMessageLogCurrentLine) {
                        color.a = 0xFF;
                    } else {
                        color.a = 0;
                    }
                    if (gMessageLogFadingOut) {
                        color.a = gMessageLogAlpha;
                    }
                    GXSetChanMatColor(4, color);
                } else {
                    GXSetChanMatColor(4, gMessageLogColor);
                }
                strcpy(buf, text);
            } else {
                TextColor color = gMessageLogColor;
                if (!gMessageLogFadingOut) {
                    color.a = 0xFF;
                }
                GXSetChanMatColor(4, color);
                if (n == gMessageLogCurrentLine) {
                    if (IsLeadByte((u8)text[gMessageLogCharsShown])) {
                        strncpy(lead, text + gMessageLogCharsShown, 2);
                    } else {
                        strncpy(lead, text + gMessageLogCharsShown, 1);
                    }
                    strncpy(buf, text, gMessageLogCharsShown);
                    if (strlen(buf) >= 59) {
                        while (true) {
                        }
                    }
                } else if (n < gMessageLogCurrentLine) {
                    strcpy(buf, text);
                }
            }
            int w = PutFontText(pos.x, pos.y, 0, buf);
            if (lead[0]) {
                gMessageLogColor.a = gMessageLogAlpha;
                GXSetChanMatColor(4, gMessageLogColor);
                PutFontText(pos.x + w, pos.y, 0, lead);
            }
            n++;
            pos.y = pos.y + gMessageLogLineSpacing + gMessageLogFontSize;
        }
        line = (line + 1) % 15;
    }
}

extern "C" void SetMessageLogLayout(u8 center, u8 middle, int lines, int spacing) {
    gMessageLogCenterLines = center;
    gMessageLogCenterBlock = middle;
    gMessageLogLayoutLines = lines;
    gMessageLogLineSpacing = spacing;
}
