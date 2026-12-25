// The config menu's bind permission switch (client): who may bind with
// the player (anyone, bond partners, no one), drawn with arrows, moved
// left and right, and sent to the host (0x153). Placeholder names.
#include "types.h"
#include "game/RelMenu.h"
#include "game/NetMsg.h"
#include "game/main/Pad.h"
#include "game/common.h"

extern "C" {
char* strcpy(char* dst, const char* src);
char* strcat(char* dst, const char* src);
int PrintfFontText(s16 x, s16 y, int color, const char* format, ...);
extern u8 gBindPermission;                     // the setting (main.dol)
extern const char* const gMsgStayFriendLabel; // the switch's label
extern const char* gMsgNoArrow;            // "  " (no arrow)
extern const char* gMsgLeftArrow;            // the left arrow
extern const char* gMsgRightArrow;            // the right arrow
extern const char* gMsgArrowGap;            // the space after it
}

static char sAnyone[16] = "\x82\xbe\x82\xea\x82\xc5\x82\xe0\x82\x6e\x82\x6a";
static char sBond[16] = "\x82\xab\x82\xb8\x82\xc8\x82\xcc\x82\xd0\x82\xc6";
static char sNoOne[16] = "\x82\xbe\x82\xea\x82\xc9\x82\xe0\x83\x5f\x83\x81";
static const char* sNames[3] = {sAnyone, sBond, sNoOne};

static int sValue;
static void* sUser;

extern "C" void InitBindSwitch(void* user) {
    sValue = gBindPermission;
    sUser = user;
}

extern "C" void DrawBindSwitch(void* menu, void* user, int index, const MenuPoint* pos) {
    PrintfFontText(pos->x, pos->y, 0, gMsgStayFriendLabel);
    char text[0x80];
    strcpy(text, sValue ? gMsgLeftArrow : gMsgNoArrow);
    strcat(text, gMsgArrowGap);
    strcat(text, sNames[sValue]);
    strcat(text, sValue != 2 ? gMsgRightArrow : gMsgNoArrow);
    PrintfFontText(pos->x + 0xAA, pos->y, 0, text);
}

extern "C" void MoveBindSwitch(void* menu, void* user, int index, int dir) {
    switch (dir) {
    case 1:
    case 2:
        if (sValue < 2) {
            int next = 2;
            if (sValue == 0) {
                next = 1;
            }
            sValue = next;
            PlaySystemSound(4);
        }
        break;
    case 3:
    case 4:
        if (sValue > 0) {
            sValue = (sValue == 2) ? 1 : 0;
            PlaySystemSound(4);
        }
        break;
    }
}

extern "C" void ApplyBindSwitch() {
    u8 value = sValue;
    gBindPermission = value;
    u16 id = *(u16*)sUser;
    if (NetMsgBegin(0x153)) {
        NetMsgWriteU16(id);
        NetMsgWriteU8(value);
        NetMsgEnd();
    }
}
