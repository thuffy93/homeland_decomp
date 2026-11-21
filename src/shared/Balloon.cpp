// The name and speech balloon over a creature: its text lines and log,
// typing a pending message out a character at a time (with the message's
// wait, speed and pause codes), and drawing it over the creature.
// Placeholder names.
// NONMATCHING: draft.
#include "game/CCreature.h"
#include "game/Camera.h"
#include "game/NetMsg.h"
#include "game/common.h"
#ifdef MODULE_ALONE
#include "alone/Balloon.h"
#endif

extern "C" {
char* strcpy(char* dst, const char* src);
char* strncpy(char* dst, const char* src, unsigned long n);
char* strcat(char* dst, const char* src);
unsigned long strlen(const char* s);
void* memcpy(void* dst, const void* src, unsigned long n);

void fn_3_8C00(Balloon* b);
void fn_3_8D24(Balloon* b);
void fn_3_ABF4(Balloon* b);
void fn_3_A580(Balloon* b, const char* message);
void fn_3_AC68(Balloon* b, const char* text);
void fn_3_ADA4(Balloon* b);
void fn_3_AE88(Balloon* b);
void fn_3_B0E4(Balloon* b, CCreature* owner);
void fn_3_B3A4(Balloon* b, CCreature* owner);
void fn_3_B598(Balloon* b, u8 on);
void fn_3_B5C8(Balloon* b, u8 on);
u8 fn_3_B5F8(Balloon* b, u16 c);
int fn_3_B9C0(Balloon* b);
int fn_3_BA28(Balloon* b, int line);
void fn_3_BA9C(Balloon* b);
u16 fn_8001C37C(u16 c, u16 mark); // a character with a voicing mark (main.dol)
u8 fn_3_2D8F8(CCreature* player);
void fn_3_84288();
void fn_3_842C8(const Vec3* pos, u8 a);
extern u16 lbl_3_data_1B298; // the creature in focus (Creature_2.cpp)
extern u8 lbl_3_data_5000;
}

extern CCreature* gLocalPlayer;

// The mFlags bits, loaded from memory (their definitions follow later).
extern const u16 sTyping;
extern const u16 sFlag2;

// A Shift-JIS lead byte, a control code (0xFD, 0xFE) or a whole character.
static inline bool IsLead(u16 c) {
    bool lead = 0;
    if ((c >= 0x81 && c <= 0x9F) || (c >= 0xE0 && c <= 0xEF) || c == 0xFD || c == 0xFE || c >= 0x100) {
        lead = 1;
    }
    return lead;
}

Balloon::Balloon() {
    fn_3_8C00(this);
}

extern "C" void fn_3_8C00(Balloon* b) {
    b->mLogPos = 0;
    b->unk104 = 0;
    b->mName[0] = 0;
    fn_3_8D24(b);
    fn_3_ABF4(b);
    b->Buffer()[0] = 0;
    b->mPending = 0;
    b->mMode = 2;
    b->mFlags = 0;
    b->m198 = 0;
    b->m19A = 0;
    b->mF8 = 0;
    b->unk100 = 0;
    b->mWidth = b->Width();
}

s16 Balloon::Width() {
    return 30;
}

char* Balloon::Buffer() {
    return mBuffer;
}

void Balloon::Clear() {
    mLogPos = 0;
    unk104 = 0;
    fn_3_8D24(this);
    fn_3_ABF4(this);
    Buffer()[0] = 0;
    mPending = 0;
    mMode = 2;
    mFlags = 0;
    m198 = 0;
    m19A = 0;
    unk100 = 0;
}

// Empties the lines.
extern "C" void fn_3_8D24(Balloon* b) {
    for (int i = 0; i < 3; i++) {
        b->SetLineChar(i, 0, 0);
    }
    b->mRestart = 0;
}

void Balloon::SetLineChar(int line, int i, char c) {
    mLines[line][i] = c;
}

char* Balloon::Line(int line) {
    return mLines[line];
}

char* Balloon::LogLine(int line) {
    return mLog[line];
}

// Counts down the shown time and the log's, blinks the wait mark, and
// types on.
extern "C" void fn_3_9D1C(Balloon* b, CCreature* owner) {
    if (b->unk104 && !b->mPending && b->unk100 > 0 && --b->unk100 <= 0) {
        fn_3_8D24(b);
        b->mLogPos = 0;
        fn_3_ABF4(b);
        fn_3_BA9C(b);
    }
    if (b->mLogTimer > 0 && --b->mLogTimer <= 0) {
        fn_3_ADA4(b);
        b->mLogTimer = 300;
    }
    if (b->unk104 && (b->mFlags & 1)) {
        if (--b->mBlink < 0) {
            b->mBlink = 6;
            if (++b->mBlinkFrame > 2) {
                b->mBlinkFrame = 0;
            }
        }
    }
    fn_3_B0E4(b, owner);
}

struct ObjectRange {
    ObjectRange(Camera* area);
    void Next();

    CCreature** mBegin;
    CCreature** mEnd;
    CCreature** mCur;
};

// Updates every creature's balloon.
extern "C" void fn_3_9E24() {
    for (ObjectRange r(&gCamera); r.mCur < r.mEnd;) {
        CCreature* c = *r.mCur;
        r.Next();
        fn_3_9D1C(c->GetBalloon(), c);
    }
}

// Sorts farthest first.
extern "C" int fn_3_A48C(const f32* a, const f32* b) {
    if (*a < *b) {
        return 1;
    }
    if (*a > *b) {
        return -1;
    }
    return 0;
}

// The next character of a message (two bytes for a lead byte or '#').
extern "C" u16 fn_3_A4B8(const char* s, const char** next) {
    u16 c = *(const u8*)s;
    const char* p = s + 1;
    if (IsLead(c) || c == '#') {
        c = (c << 8) | *(const u8*)p;
        p++;
    }
    *next = p;
    return c;
}

#ifdef MODULE_ALONE
// Skips past the next page mark.
extern "C" const char* fn_2_97B8(const char* s) {
    while (*s) {
        u16 c = fn_3_A4B8(s, &s);
        if (c == 0x81A4 || c == 0x81A5) {
            break;
        }
    }
    return s;
}
#endif

void Balloon::Set(const void* message) {
    fn_3_8D24(this);
    fn_3_A580(this, (const char*)message);
}

// Shows a message at once: its characters, and whether it stays.
extern "C" void fn_3_A580(Balloon* b, const char* message) {
    u16 mark = 0;
    const char* next;
    u16 c = fn_3_A4B8(message, &next);
    while (c) {
        if (c == 0x81A1 || c == 0x819A) {
            mark = c;
        } else if (c == 0x81A5 || c == 0x81A4) {
            if (c == 0x81A5) {
                b->mRestart = 1;
            }
        } else if (((c >> 8) & 0xFF) != 0xFE && ((c >> 8) & 0xFF) != 0xFD) {
            b->AddIcon(c);
        }
        c = fn_3_A4B8(next, &next);
    }
    if (mark == 0x819A) {
        b->unk100 = 0;
    } else {
        b->unk100 = 90;
    }
}

// Adds a character, wrapping and scrolling the lines.
void Balloon::AddIcon(u16 c) {
    int col;
    int line;
    unk100 = 0;
    if (mRestart) {
        fn_3_8D24(this);
        mLogPos = 0;
        col = 0;
        line = 0;
        fn_3_ABF4(this);
    } else {
        for (line = 0; line < 2; line++) {
            if (!Line(line + 1)[0]) {
                break;
            }
        }
        char* s = Line(line);
        int width = mWidth;
        char* p = s;
        col = 0;
        for (int k = width; k > 0; k--) {
            if (!*p) {
                break;
            }
            if (*p == '\n') {
                col = 0;
                line++;
                break;
            }
            col++;
            p++;
        }
        if (col >= width || (IsLead(c) && col >= width - 1)) {
            s[col] = 0;
            line++;
            col = 0;
        }
    }
    if (c == '\n') {
        char* l = Line(line);
        if (col != 0) {
            l[col] = '\n';
            col++;
        }
        l[col] = 0;
        return;
    }
    char* at;
    if (c == 0x814A || c == 0x814B || c == 0x81A0) {
        // A voicing mark joins the character before it.
        if (col == 0) {
            at = Line(line - 1);
            if (line > 0) {
                at = fn_3_BA28(this, line - 1) + at - 2;
            } else {
                at = 0;
            }
        } else if (line >= 3) {
            at = Line(2);
            at = fn_3_BA28(this, 2) + at - 2;
        } else {
            at = col + Line(line) - 2;
        }
        if (at) {
            if (!IsLead(*(u16*)at)) {
                while (true) {
                }
            }
            c = fn_8001C37C(*(u16*)at, c);
        }
    } else {
        if (line >= 3) {
            fn_3_AC68(this, Line(0));
            for (int i = 1; i < 3; i++) {
                SetLine(i - 1, Line(i));
            }
            col = 0;
            line--;
        }
        at = Line(line) + col;
    }
    if (at) {
        if (IsLead(c)) {
            *(u16*)at = c;
            at += 2;
        } else if (((c >> 8) & 0xFF) == '#') {
            *(u16*)at = c;
            at += 2;
        } else {
            *at = c;
            at++;
        }
        *at = 0;
        unk104 = 1;
    }
}

void Balloon::SetLine(int line, const char* text) {
    strcpy(mLines[line], text);
}

// Takes the last character back off.
void Balloon::ClearIcon() {
    int line;
    unk100 = 0;
    for (line = 0; line < 2; line++) {
        if (!Line(line + 1)[0]) {
            break;
        }
    }
    char* s = Line(line);
    int width = mWidth;
    char* p = s;
    u8 lead = 0;
    int n = 0;
    while (n < width) {
        if (!*p) {
            break;
        }
        if (IsLead(*p)) {
            lead = 1;
            n++;
            p++;
        } else {
            lead = 0;
        }
        n++;
        p++;
    }
    if (n > 0) {
        int k = n - 1;
        if (lead) {
            k = n - 2;
        }
        if (k < 0) {
            while (true) {
            }
        }
        s[k] = 0;
        s[k + 1] = 0;
    }
}

// Empties the log.
extern "C" void fn_3_ABF4(Balloon* b) {
    for (int i = 0; i < 3; i++) {
        b->SetLogChar(i, 0, 0);
    }
}

void Balloon::SetLogChar(int line, int i, char c) {
    mLog[line][i] = c;
}

// Adds text to the log, as many lines as it takes.
extern "C" void fn_3_AC68(Balloon* b, const char* text) {
    int length = strlen(text);
    int pos = 0;
    while (pos < length) {
        s16 width = b->LogWidth();
        const char* src = text + pos;
        char* dst = b->LogLine(b->mLogPos);
        u16 n = strlen(src);
        if (n <= width) {
            strcpy(dst, src);
        } else {
            u8 lead = 0;
            n = 0;
            for (int k = width; k > 0; k--) {
                *dst = *src++;
                if (lead) {
                    lead = 0;
                } else if (*(u8*)dst >= 0x80) {
                    lead = 1;
                    if (n >= width - 1) {
                        break;
                    }
                }
                n++;
                dst++;
            }
            *dst = 0;
        }
        pos += n;
        b->mLogPos = (b->mLogPos + 1) % 3;
    }
    b->mLogTimer = 300;
}

s16 Balloon::LogWidth() {
    return 30;
}

// Drops the oldest log line.
extern "C" void fn_3_ADA4(Balloon* b) {
    int i = b->mLogPos;
    for (int left = 2; left > 0; left--) {
        if (!b->LogLine(i)[0]) {
            break;
        }
        i = (i + 1) % 3;
    }
    b->SetLogChar(i, 0, 0);
    b->mLogPos = (i + 1) % 3;
}

extern "C" void fn_3_AE54(Balloon* b) {
    fn_3_AE88(b);
    b->unk100 = 90;
}

// Shows the rest of the pending message at once.
extern "C" void fn_3_AE88(Balloon* b) {
    if (b->mPending) {
        fn_3_A580(b, b->mPending);
        b->mPending = 0;
    }
    fn_3_B598(b, 0);
    b->m198 = 0;
}

// The lines joined.
extern "C" void fn_3_AEDC(Balloon* b, char* out) {
    out[0] = 0;
    for (int i = 0; i < 3; i++) {
        if (!b->Line(i)[0]) {
            break;
        }
        strcat(out, b->Line(i));
    }
}

// Starts typing a message (mode 0 talking, 1, 2 free).
extern "C" void fn_3_AF70(Balloon* b, int length, const char* text, int mode, u8 flag2, u8 keep) {
    if (b->mPending) {
        if (mode == 2 && b->mMode != 2) {
            return;
        }
        if (*b->mPending) {
            fn_3_A580(b, b->mPending);
        }
    }
    b->mMode = mode;
    if (!keep) {
        fn_3_8D24(b);
        b->mSpeed = 1;
        b->mLogPos = 0;
        fn_3_ABF4(b);
    }
    char* buffer = b->Buffer();
    if (length >= b->BufferSize()) {
        while (true) {
        }
    }
    strncpy(buffer, text, length);
    buffer[length] = 0;
    b->mFlags = 0;
    fn_3_B5C8(b, flag2);
    b->mPending = buffer;
    b->mWait = 0;
    b->m198 = 0;
    b->mBlink = 6;
    b->mBlinkFrame = 0;
}

s16 Balloon::BufferSize() {
    return 0x78;
}

extern "C" void fn_3_B0A0(Balloon* b) {
    b->mPending = 0;
    b->Set("");
    b->unk104 = 0;
}

// Types the pending message on: control codes, then one character.
extern "C" void fn_3_B0E4(Balloon* b, CCreature* owner) {
    if (!b->mPending) {
        return;
    }
    if (b->mFlags & 1) {
        if (b->mMode == 0) {
            fn_3_B3A4(b, owner);
            return;
        }
        if (b->mMode == 1) {
            return;
        }
    }
    if (b->mWait > 1) {
        b->mWait--;
        return;
    }
    CCreature* me = gLocalPlayer;
    u8 quiet = 0;
    while (true) {
        const char* next;
        u16 c = fn_3_A4B8(b->mPending, &next);
        if (c == 0) {
            if (b->mMode == 0) {
                u16 myId = me->mId;
                u16 id = owner->mId;
                if (NetMsgBegin(0x158)) {
                    NetMsgWriteU16(id);
                    NetMsgWriteU16(myId);
                    NetMsgEnd();
                }
            }
            if (quiet) {
                b->unk100 = 0;
            } else {
                b->unk100 = 90;
            }
            b->mPending = 0;
            return;
        }
        b->mPending = next;
        fn_3_B598(b, 0);
        b->m19A = 0;
        switch (c) {
        case 0x81A1:
            fn_3_8D24(b);
            b->mLogPos = 0;
            fn_3_ABF4(b);
            quiet = 0;
            b->unk104 = 0;
            continue;
        case 0x819A:
            quiet = 1;
            continue;
        case 0x81A5:
            b->mRestart = 1;
        case 0x81A4:
            if (b->mMode != 2) {
                fn_3_B598(b, 1);
                b->mBlink = 6;
                b->mBlinkFrame = 0;
                b->m198 = 0;
                b->mWait = 1;
                if (fn_3_2D8F8(me)) {
                    b->m19A = 90;
                } else {
                    b->m19A = 900;
                }
            }
            b->unk100 = 0;
            return;
        }
        switch (c >> 8) {
        case 0xFD:
            b->mSpeed = b->mWait = c & 0xFF;
            continue;
        case 0xFE:
            b->mWait = c & 0xFF;
            return;
        case '#':
            b->AddIcon(c);
            continue;
        }
        b->AddIcon(c);
        b->mWait = b->mSpeed;
        if (fn_3_B5F8(b, c)) {
            if (lbl_3_data_1B298 == owner->mId) {
                fn_3_84288();
            } else {
                Vec3 pos = owner->GetPosition();
                fn_3_842C8(&pos, lbl_3_data_5000);
            }
        }
        return;
    }
}

#include "game/main/Pad.h"

// Talking: waits for the player to page on (or skip) and tells the host.
extern "C" void fn_3_B3A4(Balloon* b, CCreature* owner) {
    if (!(b->mFlags & 1)) {
        return;
    }
    if (b->mMode != 0) {
        return;
    }
    if (b->m198 > 0) {
        b->m198--;
    }
    if (b->m198 > 0) {
        return;
    }
    CCreature* me = gLocalPlayer;
    PlayerPad pad = *(PlayerPad*)((u8*)me + 0x418);
    u8 fast = fn_3_2D8F8(me);
    if (b->mFlags & 2) {
        if (fast || PadCancelHeld(&pad)) {
            u16 myId = me->mId;
            u16 id = owner->mId;
            if (NetMsgBegin(0x159)) {
                NetMsgWriteU16(id);
                NetMsgWriteU16(myId);
                NetMsgEnd();
            }
            b->m198 = 30;
            return;
        }
    }
    u8 timeout = 0;
    if (b->m19A > 0) {
        b->m19A--;
    }
    if (b->m19A <= 0) {
        timeout = 1;
    }
    if (timeout || PadConfirmHeld(&pad) || (fn_80022DE0(&pad) ? (lbl_8030A138[pad.mPort].mPressed >> 9) & 1 : 0)) {
        u16 myId = me->mId;
        u16 id = owner->mId;
        if (NetMsgBegin(0x158)) {
            NetMsgWriteU16(id);
            NetMsgWriteU16(myId);
            NetMsgEnd();
        }
        b->m198 = 30;
    }
}

extern "C" void fn_3_B598(Balloon* b, u8 on) {
    if (on) {
        b->mFlags |= sTyping;
    } else {
        b->mFlags &= ~1;
    }
}

extern "C" void fn_3_B5C8(Balloon* b, u8 on) {
    if (on) {
        b->mFlags |= sFlag2;
    } else {
        b->mFlags &= ~2;
    }
}

// The characters typing makes no sound for.
static const u16 sSilent[7] = {0x8164, 0x8142, 0x8145, 0x8149, 0x8148, '\r', '\n'};

// Whether a character makes the typing sound.
extern "C" u8 fn_3_B5F8(Balloon* b, u16 c) {
    for (int i = 0; i < 7; i++) {
        if (c == sSilent[i]) {
            return 0;
        }
    }
    return 1;
}

// The name, cut before a split double-byte character.
void Balloon::SetText(const char* name) {
    memcpy(mName, name, 0x14);
    const char* p = name;
    int last = -1;
    for (int i = 0; i < 0x14;) {
        if (IsLead(*(const u8*)p)) {
            last = i;
            p += 2;
            i += 2;
        } else {
            p++;
            i++;
        }
    }
    if (last == 0x13) {
        mName[0x13] = 0;
    }
    mName[0x14] = 0;
}

// The lines in use.
extern "C" int fn_3_B9C0(Balloon* b) {
    int i;
    for (i = 0; i < 3; i++) {
        if (!b->Line(i)[0]) {
            break;
        }
    }
    return i;
}

// A line's length.
extern "C" int fn_3_BA28(Balloon* b, int line) {
    char* s = b->Line(line);
    int max = b->mWidth + 1;
    int n = 0;
    for (int k = max; k > 0; k--) {
        if (!*s) {
            break;
        }
        n++;
        s++;
    }
    if (n == max) {
        while (true) {
        }
    }
    return n;
}

// Hides an empty balloon.
extern "C" void fn_3_BA9C(Balloon* b) {
    if (fn_3_B9C0(b) == 0) {
        b->unk104 = 0;
        b->unk100 = 0;
    }
}

extern const u16 sTyping = 1;
extern const u16 sFlag2 = 2;
