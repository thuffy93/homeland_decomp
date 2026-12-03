// The host's text messages to the clients (alone unk_0A07F0, server
// unk_013804): a line of text (message 0x171) to everyone, one player or a
// zone, a clear (0x173) and a number (0x174). The server also shows each
// line in its own message log and, if asked, in the god's charge sheet; the
// alone host can hand a line to the player's message window and start a
// script thread when it is read. Functions other than HostSay keep their
// address names, as the host sources call them. Placeholder names.
#include "types.h"
#include "game/SCreature.h"
#include "game/StateS.h"
#include "game/HostMsg.h"
#include "game/common.h"

#ifdef MODULE_SERVER
#define fn_2_A0888 fn_4_138F8
#define fn_2_A0920 fn_4_139B0
#define fn_2_A0924 fn_4_13A20
#define fn_2_A09BC fn_4_13AD8
#define fn_2_A09F0 fn_4_13B40
#define fn_2_A0A24 fn_4_13B74
#define fn_2_A0ABC fn_4_13C48
#define fn_2_A0B54 fn_4_13D00
#define fn_2_A0B58 fn_4_13D34
#define fn_2_A0BD8 fn_4_13D38
#define fn_2_A0C2C fn_4_13D98
#define fn_2_A0C80 fn_4_13DF8
#define lbl_2_bss_49B0C lbl_4_bss_30FC
#define lbl_2_bss_49B10 lbl_4_bss_3100
#define lbl_2_bss_49B14 lbl_4_bss_3104
#endif

class FrameSystemMessage;
struct ChargeSheet;
struct ScriptObj;

extern "C" {
u32 strlen(const char* s);
int fn_8000C7D8(FrameSystemMessage* frame, const char* text, int color, u8 log); // shows a line (main.dol)
void fn_8000C9AC(FrameSystemMessage* frame, void (*onDone)(), int a, int b, int c); // waits for the player (main.dol)
extern FrameSystemMessage* lbl_804D6FB8; // the message window (main.dol)
extern int lbl_804D6DA4;                 // nonzero: two players (main.dol)
}
void HostAddressAll();
ScriptObj* ScriptFind(void* table, int id);
void ScriptObjStart(ScriptObj* obj);
#ifdef MODULE_SERVER
// AddSheetLine(ChargeSheet*, u16, const char*), called with the length
// unnarrowed.
extern "C" void AddSheetLine__FP11ChargeSheetUsPCc(ChargeSheet* sheet, int len, const char* text);
#define AddSheetLine AddSheetLine__FP11ChargeSheetUsPCc
extern u8 gGodChargeSheet[];
#endif

// The script manager as this file sees it (placeholder).
struct ScriptManagerView {
    /* 0x000 */ void* mThreads;
    /* 0x004 */ int mThread;
    /* 0x008 */ u8 unk8[0x244 - 0x8];
    /* 0x244 */ int m244;
};
extern ScriptManagerView* gScriptManager;

void* lbl_2_bss_49B0C; // the script thread to start (0: none)
int lbl_2_bss_49B10;
u8 lbl_2_bss_49B14;    // (a script builtin reads it)

#ifdef MODULE_SERVER
// The stream as this file's callers see it: the colour goes to WriteU16
// unnarrowed.
class HostStreamView {
public:
    virtual void Unk08();
    virtual void WriteU8(u8 value);
    virtual void WriteU16(int value);
};
#endif

static inline void HostWriteText(const char* text, u32 size, int color) {
    HostWriteSize(size);
    HostWriteData((void*)text, size);
#ifdef MODULE_SERVER
    ((HostStreamView*)gHostStream)->WriteU16(color);
#else
    HostWriteS16(color);
#endif
}

// A line to everyone (and, on the server, to its log and maybe the sheet).
void HostSay(const char* text, bool sheet, int color) {
#ifdef MODULE_SERVER
    u32 size;
#endif
    u32 len = strlen(text);
    HostAddressAll();
    if (BeginHostMsg(0x171)) {
#ifdef MODULE_SERVER
        size = len + 1;
#else
        u32 size = len + 1;
#endif
        HostWriteText(text, size, color);
        EndHostMsg();
    }
#ifdef MODULE_SERVER
    if (sheet) {
        AddSheetLine((ChargeSheet*)gGodChargeSheet, len, text);
    }
    fn_8000C7D8(lbl_804D6FB8, text, color, 1);
#endif
}

extern "C" {

// A line to one player.
void fn_2_A0888(SPlayer* player, const char* text, int color) {
    HostSendEscaped(player);
    u32 size = strlen(text) + 1;
    if (BeginHostMsg(0x171)) {
        HostWriteText(text, size, color);
        EndHostMsg();
    }
}

// A line for the host's own log (nothing in alone).
void fn_2_A0920(const char* text, bool sheet, int color) {
#ifdef MODULE_SERVER
    if (sheet) {
        AddSheetLine((ChargeSheet*)gGodChargeSheet, strlen(text), text);
    }
    fn_8000C7D8(lbl_804D6FB8, text, color, 1);
#endif
}

// A line to a zone.
void fn_2_A0924(SZone* zone, const char* text, int color) {
    zone->Touch();
    u32 size = strlen(text) + 1;
    if (BeginHostMsg(0x171)) {
        HostWriteText(text, size, color);
        EndHostMsg();
    }
}

// Clears one player's text.
void fn_2_A09BC(SPlayer* player) {
    HostSendEscaped(player);
    if (BeginHostMsg(0x173)) {
        EndHostMsg();
    }
}

#ifdef MODULE_SERVER
// Clears a zone's text.
void fn_4_13B0C(SZone* zone) {
    zone->Touch();
    if (BeginHostMsg(0x173)) {
        EndHostMsg();
    }
}
#endif

// Clears everyone's text.
void fn_2_A09F0() {
    HostAddressAll();
    if (BeginHostMsg(0x173)) {
        EndHostMsg();
    }
}

// A line to everyone (and the server's log).
void fn_2_A0A24(const char* text, int color) {
    u32 len = strlen(text);
    HostAddressAll();
    if (BeginHostMsg(0x171)) {
        u32 size = len + 1;
        HostWriteText(text, size, color);
        EndHostMsg();
    }
#ifdef MODULE_SERVER
    fn_8000C7D8(lbl_804D6FB8, text, color, 1);
#endif
}

// A line to one player (a second entry point).
void fn_2_A0ABC(SPlayer* player, const char* text, int color) {
    HostSendEscaped(player);
    u32 size = strlen(text) + 1;
    if (BeginHostMsg(0x171)) {
        HostWriteText(text, size, color);
        EndHostMsg();
    }
}

// A line for the server's log only (nothing in alone).
void fn_2_A0B54(const char* text, int color) {
#ifdef MODULE_SERVER
    fn_8000C7D8(lbl_804D6FB8, text, color, 1);
#endif
}

#ifndef MODULE_SERVER
void fn_2_A0CD4();
#endif

// Shows a message in the player's window and starts a script thread when
// it is read (alone only; the server cannot).
void fn_2_A0B58(int a, int b) {
#ifdef MODULE_SERVER
    while (true) {
    }
#else
    if (lbl_804D6DA4) {
        while (true) {
        }
    }
    ScriptManagerView* sm = gScriptManager;
    lbl_2_bss_49B0C = sm->mThreads;
    lbl_2_bss_49B10 = sm->mThread;
    sm->m244 = 2;
    fn_8000C9AC(lbl_804D6FB8, fn_2_A0CD4, 0, a, b);
#endif
}

// A number to one player.
void fn_2_A0BD8(SPlayer* player, u32 value) {
    HostSendEscaped(player);
    if (BeginHostMsg(0x174)) {
        HostWriteSize(value);
        EndHostMsg();
    }
}

// A number to a zone.
void fn_2_A0C2C(SZone* zone, u32 value) {
    zone->Touch();
    if (BeginHostMsg(0x174)) {
        HostWriteSize(value);
        EndHostMsg();
    }
}

// A number to everyone.
void fn_2_A0C80(u32 value) {
    HostAddressAll();
    if (BeginHostMsg(0x174)) {
        HostWriteSize(value);
        EndHostMsg();
    }
}

#ifndef MODULE_SERVER
// The window was read: starts the saved script thread.
void fn_2_A0CD4() {
    if (lbl_2_bss_49B0C) {
        ScriptObj* obj = ScriptFind(lbl_2_bss_49B0C, lbl_2_bss_49B10);
        if (obj) {
            ScriptObjStart(obj);
        }
        lbl_2_bss_49B0C = 0;
    }
}
#endif

}
