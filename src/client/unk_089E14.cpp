// The master-server session sequence (MsConnect, placeholder name): connect
// to the master server, follow the 0x2009 redirect, log in, then run the
// requests the game has queued. Protocol notes: docs/NETWORK.md.
//
// NONMATCHING: 49/50 functions match. Open:
// - On2012 (91.4%): the original has all five reply fields in registers of
//   their own (r0, r3, r5, r6, r7), so `result` and `reply` are still live
//   when d and e are loaded; our struct copy goes two at a time. Best is
//   99.3% (r0 and r4 reused for d and e), with locals for all the fields but
//   d, or for c and e only; not kept, it is an arbitrary choice.
//   Not it: every load order times every store order of five locals; Set()
//   inlines by value or const&, a constructor, operator=, a copy, a temporary;
//   nested structs; int/s32/u32/enum fields and locals; const self or reply,
//   a reference; other forms of the test; the opt_* and scheduling pragmas.
// The code is in src/shared/MsConnect.inc, shared with the server's
// unk_0E1864.cpp.
#define MS_SHOW_MESSAGE fn_3_42EC
#define MS_SHOW_GUIDANCE ShowErrorGuidance
#define MS_ANNOUNCE_TITLE lbl_3_rodata_92F8

#include "shared/MsConnect.inc"
