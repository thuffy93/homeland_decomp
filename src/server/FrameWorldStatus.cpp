// The hosted world's status window (server; RTTI "FrameWorldStatus"): its
// name, the play time, the players, the password and the guidance count.
// Placeholder names.
// NONMATCHING: Draw (96%): the sprintf arguments are set up in another
// order: the original moves each PlayTime result to r4 before the % 60 and
// builds the format address in r0. Batch 60 tried seconds/minutes as locals
// in every order, `%=` in place, both calls inside the sprintf (96.0, seconds
// then gets r29 as in the original), a Mod60 inline, a fmt local, autowrap.
#include "types.h"
#include "game/main/Frame.h"

// The host units' unreferenced file statics (as in SerLoaderLinear).
static u32 sRed = 0xA40025FF;
static u32 sYellow = 0xFFD63FFF;
static u32 sGreen = 0x67CC67FF;
static u8 sUnkC = 1;
static f64 sUnk10 = 3.0;
static f64 sUnk18 = 0.5;

// The world's record (SSocketMS.h's MsWorldRecord, whose header clashes
// with Frame.h).
struct WorldRecord {
    /* 0x00 */ s16 location;
    /* 0x02 */ char password[0x11];
};

struct PlayTime {
    int GetHours();
    int GetMinutes();
    int GetSeconds();
};
extern PlayTime lbl_4_bss_2F20; // the play time

extern "C" {
int sprintf(char* out, const char* format, ...);
extern TextColor lbl_804D5C8C;
extern char lbl_8017CCD0[];      // the world's name
extern WorldRecord lbl_8017C690; // the world's record
extern int lbl_804D6DB8;         // the guidance count
int fn_4_145F4();
int fn_4_14688();
}

static const char* sLabels[5] = {
    "\x82\xC8\x82\xDC\x82\xA6\x81" "F",                         // name:
    "\x82\xAF\x82\xA2\x82\xA9\x82\xB6\x82\xA9\x82\xF1\x81" "F", // play time:
    "\x82\xC9\x82\xF1\x82\xB8\x82\xA4\x81" "F",                 // players:
    "\x82\xA0\x82\xA2\x82\xB1\x82\xC6\x82\xCE\x81" "F",         // password:
    "\x82\xDD\x82\xBF\x82\xD1\x82\xAB\x82\xB7\x82\xA4\x81" "F", // guidance:
};

static const char sTimeFormat[] = "%02d\x82\xB6\x82\xA9\x82\xF1 %02d\x82\xD3\x82\xF1 %02d\x82\xD1\x82\xE5\x82\xA4";
static const char sNone[] = "\x82\xC8\x82\xB5";

class FrameWorldStatus : public Frame {
public:
    FrameWorldStatus();
    virtual void Update();
    virtual void Draw();
};

FrameWorldStatus::FrameWorldStatus() {
    Init(0x82, 0x23, 0, 0x17C, 0x80, 0);
}

void FrameWorldStatus::Update() {}

void FrameWorldStatus::Draw() {
    char buf[0x100];
    BeginDraw();
    int y = 8;
    for (int i = 0; i < 5; i++) {
        DrawText(8, y, sLabels[i], lbl_804D5C8C, 0x14);
        y += 0x17;
    }
    DrawText(0x8C, 8, lbl_8017CCD0, lbl_804D5C8C, 0x14);
    PlayTime* time = &lbl_4_bss_2F20;
    int hours = time->GetHours();
    if (hours > 99) {
        hours = 99;
    }
    int seconds = time->GetSeconds() % 60;
    sprintf(buf, sTimeFormat, hours, time->GetMinutes() % 60, seconds);
    DrawText(0x8C, 0x1F, buf, lbl_804D5C8C, 0x14);
    int max = fn_4_145F4();
    sprintf(buf, "%2d/%2d", fn_4_14688(), max);
    DrawText(0x8C, 0x36, buf, lbl_804D5C8C, 0x14);
    WorldRecord* world = &lbl_8017C690;
    const char* password = (s8)world->password[0] ? world->password : sNone;
    DrawText(0x8C, 0x4D, password, lbl_804D5C8C, 0x14);
    sprintf(buf, "%d", lbl_804D6DB8);
    DrawText(0x8C, 0x64, buf, lbl_804D5C8C, 0x14);
}
