// The config menu's bind permission switch (client): who may bind with
// the player (anyone, bond partners, no one), drawn with arrows, moved
// left and right, and sent to the host (0x153). Placeholder names.
// NONMATCHING: draft.
#include "types.h"
#include "game/RelMenu.h"
#include "game/NetMsg.h"
#include "game/main/Pad.h"
#include "game/common.h"

extern "C" {
char* strcpy(char* dst, const char* src);
char* strcat(char* dst, const char* src);
int fn_8002DF28(s16 x, s16 y, int color, const char* format, ...);
extern u8 lbl_804D6E02;                     // the setting (main.dol)
extern const char* const lbl_3_rodata_26F18; // the switch's label
extern const char* lbl_804D95B8;            // "  " (no arrow)
extern const char* lbl_804D95BC;            // the left arrow
extern const char* lbl_804D95C0;            // the right arrow
extern const char* lbl_804D95D8;            // the space after it
}

static char sAnyone[16] = "\x82\xbe\x82\xea\x82\xc5\x82\xe0\x82\x6e\x82\x6a";
static char sBond[16] = "\x82\xab\x82\xb8\x82\xc8\x82\xcc\x82\xd0\x82\xc6";
static char sNoOne[16] = "\x82\xbe\x82\xea\x82\xc9\x82\xe0\x83\x5f\x83\x81";
static const char* sNames[3] = {sAnyone, sBond, sNoOne};

static int sValue;
static void* sUser;

extern "C" void fn_3_730C4(void* user) {
    int value = lbl_804D6E02;
    sUser = user;
    sValue = value;
}

extern "C" void fn_3_730E4(void* menu, void* user, int index, const MenuPoint* pos) {
    fn_8002DF28(pos->x, pos->y, 0, lbl_3_rodata_26F18);
    char text[0x80];
    strcpy(text, sValue ? lbl_804D95BC : lbl_804D95B8);
    strcat(text, lbl_804D95D8);
    strcat(text, sNames[sValue]);
    strcat(text, sValue == 2 ? lbl_804D95B8 : lbl_804D95C0);
    fn_8002DF28(pos->x + 0xAA, pos->y, 0, text);
}

extern "C" void fn_3_731F4(void* menu, void* user, int index, int dir) {
    switch (dir) {
    case 1:
    case 2:
        if (sValue < 2) {
            int next = 2;
            if (sValue == 0) {
                next = 1;
            }
            sValue = next;
            fn_80029D18(4);
        }
        break;
    case 3:
    case 4:
        if (sValue > 0) {
            sValue = (sValue == 2) ? 1 : 0;
            fn_80029D18(4);
        }
        break;
    }
}

extern "C" void fn_3_73290() {
    u8 value = sValue;
    lbl_804D6E02 = value;
    u16 id = *(u16*)sUser;
    if (NetMsgBegin(0x153)) {
        NetMsgWriteU16(id);
        NetMsgWriteU8(value);
        NetMsgEnd();
    }
}
