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
extern s16 lbl_804D7CDC;
extern s16 lbl_804D7CE6;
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

u8 lbl_804D7D88;           // center each line
u8 lbl_804D7D89;           // center the block vertically
int lbl_804D7D8C;          // lines to center for (0: those shown)
int lbl_804D7D90;          // line spacing
u8 lbl_804D7D94;           // show all lines at once
u8 lbl_804D7D95;           // fading out
int lbl_804D7D98;          // the line appearing
int lbl_804D7D9C;          // the oldest line
LogPos lbl_804D7DA0;       // position
u16 lbl_804D7DA4;          // frames per character (0: whole lines)
u16 lbl_804D7DA6;          // fade frames
TextColor lbl_804D7DA8;    // text color
u16 lbl_804D7DAC;          // font size
u16 lbl_804D7DAE;          // alpha of the appearing line
u16 lbl_804D7DB0;          // characters shown of the appearing line
u16 lbl_804D7DB2;          // fade timer
char lbl_8046066C[15][59]; // the lines (a ring)

// Whether c starts a two-byte shift-JIS character.
static inline bool IsLeadByte(u32 c) {
    return (c >= 0x81 && c <= 0x9F) || (c >= 0xE0 && c <= 0xEF) || c == 0xFD || c == 0xFE || c >= 0x100;
}

// Sets the 2D text size (Font.cpp's state).
static inline void SetTextSize(s16 size) {
    lbl_804D7CDC = size << 4;
    lbl_804D7CE6 = 2;
}

extern "C" void InitMessageLog() {
    SetMessageLogLayout(1, 1, 0, 0);
    ResetMessageLog();
    TextColor white = {0xFF, 0xFF, 0xFF, 0xFF};
    lbl_804D7DA4 = 0;
    lbl_804D7DA6 = 0;
    lbl_804D7D94 = 0;
    lbl_804D7DAE = 0;
    lbl_804D7D95 = 0;
    lbl_804D7DA0.x = 60;
    lbl_804D7DA0.y = 200;
    lbl_804D7DAC = 20;
    lbl_804D7DA8.r = white.r;
    lbl_804D7DA8.g = white.g;
    lbl_804D7DA8.b = white.b;
    lbl_804D7DA8.a = white.a;
}

extern "C" void ClearMessageLogLines() {
    for (int i = 0; i < 15; i++) {
        for (int j = 0; j < 59; j++) {
            lbl_8046066C[i][j] = 0;
        }
    }
}

extern "C" void ResetMessageLog() {
    lbl_804D7D98 = 0;
    lbl_804D7D9C = 0;
    lbl_804D7D95 = 0;
    ClearMessageLogLines();
    lbl_804D7DB2 = lbl_804D7DA6;
}

// Copies one line's worth of text from pos into the ring; returns the
// characters used. An inline because the original's register order shows its
// locals were declared after the caller's.
static inline int AddLine(const char* text, int pos) {
    int n;
    const char* src = text + pos;
    char* dst = lbl_8046066C[lbl_804D7D9C];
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
    lbl_804D7D9C = (lbl_804D7D9C + 1) % 15;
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
    lbl_804D7DB2 = lbl_804D7DA6;
    lbl_804D7DAE = lbl_804D7DA6 ? 0 : 0xFF;
    lbl_804D7D95 = 0;
}

// Advances the fades.
extern "C" void UpdateMessageLog() {
    if (lbl_804D7D95) {
        if (lbl_804D7DB2) {
            lbl_804D7DB2--;
            lbl_804D7DAE = 255.0f / lbl_804D7DA6 * lbl_804D7DB2;
        } else {
            lbl_804D7DAE = 0;
            ClearMessageLogLines();
            lbl_804D7D95 = 0;
        }
        return;
    }
    int count = 0;
    for (int i = 0; i < 15; i++) {
        if (lbl_8046066C[i][0]) {
            count++;
        }
    }
    if (lbl_804D7DA4) {
        if (lbl_804D7DB2) {
            lbl_804D7DB2--;
            if (lbl_804D7DA6) {
                lbl_804D7DAE = 255.0f - 255.0f / lbl_804D7DA4 * lbl_804D7DB2;
            } else {
                lbl_804D7DAE = 0xFF;
            }
        } else {
            lbl_804D7DB2 = lbl_804D7DA4;
            lbl_804D7DAE = 0;
            int n = 0;
            int line = lbl_804D7D9C;
            while (n < count) {
                char* text = lbl_8046066C[line];
                if (text[0]) {
                    if (n == lbl_804D7D98) {
                        if (IsLeadByte((u8)text[lbl_804D7DB0])) {
                            lbl_804D7DB0 += 2;
                        } else {
                            lbl_804D7DB0 += 1;
                        }
                        if (lbl_804D7DB0 >= strlen(text)) {
                            lbl_804D7D98++;
                            lbl_804D7DB0 = 0;
                        }
                        return;
                    }
                    n++;
                }
                line = (line + 1) % 15;
            }
        }
    } else if (lbl_804D7DA6) {
        if (lbl_804D7DB2) {
            lbl_804D7DB2--;
            lbl_804D7DAE = 255.0f - 255.0f / lbl_804D7DA6 * lbl_804D7DB2;
        } else {
            lbl_804D7DAE = 0xFF;
        }
        if (!lbl_804D7D94 && lbl_804D7D98 < count && lbl_804D7DAE == 0xFF) {
            lbl_804D7D98++;
            lbl_804D7DAE = 0;
            lbl_804D7DB2 = lbl_804D7DA6;
        }
    } else {
        lbl_804D7DAE = 0xFF;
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
        if (lbl_8046066C[i][0]) {
            count++;
        }
    }
    lbl_804D7DA8.a = lbl_804D7DAE;
    GXSetChanMatColor(4, lbl_804D7DA8);
    GXSetTevColorIn(0, 15, 8, 10, 15);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetBlendMode(1, 4, 5, 0);
    // Member by member: copying the struct makes MWCC emit this function after
    // SetMessageLogLayout.
    pos.x = lbl_804D7DA0.x;
    pos.y = lbl_804D7DA0.y;
    if (lbl_804D7D89) {
        if (lbl_804D7D8C > 0) {
            pos.y = (480 - lbl_804D7D8C * lbl_804D7DAC - (lbl_804D7D8C - 1) * lbl_804D7D90) / 2;
        } else {
            pos.y = (480 - count * lbl_804D7DAC - (count - 1) * lbl_804D7D90) / 2;
        }
    }
    line = lbl_804D7D9C;
    for (n = 0; n < count;) {
        text = lbl_8046066C[line];
        if (text[0]) {
            SetTextSize(lbl_804D7DAC);
            if (lbl_804D7D88) {
                int w = TextPixelWidth(text);
                if (w < 640) {
                    pos.x = (640 - w) / 2;
                }
            }
            char buf[59];
            char lead[3];
            memset(buf, 0, sizeof(buf));
            memset(lead, 0, sizeof(lead));
            if (lbl_804D7DA4 == 0) {
                if (lbl_804D7D94 == 0) {
                    TextColor color = lbl_804D7DA8;
                    if (n == lbl_804D7D98) {
                        color.a = lbl_804D7DAE;
                    } else if (n < lbl_804D7D98) {
                        color.a = 0xFF;
                    } else {
                        color.a = 0;
                    }
                    if (lbl_804D7D95) {
                        color.a = lbl_804D7DAE;
                    }
                    GXSetChanMatColor(4, color);
                } else {
                    GXSetChanMatColor(4, lbl_804D7DA8);
                }
                strcpy(buf, text);
            } else {
                TextColor color = lbl_804D7DA8;
                if (!lbl_804D7D95) {
                    color.a = 0xFF;
                }
                GXSetChanMatColor(4, color);
                if (n == lbl_804D7D98) {
                    if (IsLeadByte((u8)text[lbl_804D7DB0])) {
                        strncpy(lead, text + lbl_804D7DB0, 2);
                    } else {
                        strncpy(lead, text + lbl_804D7DB0, 1);
                    }
                    strncpy(buf, text, lbl_804D7DB0);
                    if (strlen(buf) >= 59) {
                        while (true) {
                        }
                    }
                } else if (n < lbl_804D7D98) {
                    strcpy(buf, text);
                }
            }
            int w = PutFontText(pos.x, pos.y, 0, buf);
            if (lead[0]) {
                lbl_804D7DA8.a = lbl_804D7DAE;
                GXSetChanMatColor(4, lbl_804D7DA8);
                PutFontText(pos.x + w, pos.y, 0, lead);
            }
            n++;
            pos.y = pos.y + lbl_804D7D90 + lbl_804D7DAC;
        }
        line = (line + 1) % 15;
    }
}

extern "C" void SetMessageLogLayout(u8 center, u8 middle, int lines, int spacing) {
    lbl_804D7D88 = center;
    lbl_804D7D89 = middle;
    lbl_804D7D8C = lines;
    lbl_804D7D90 = spacing;
}
