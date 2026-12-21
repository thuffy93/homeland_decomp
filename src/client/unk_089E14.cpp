// The master-server session sequence (MsConnect, placeholder name): connect
// to the master server, follow the 0x2009 redirect, log in, then run the
// requests the game has queued. Protocol notes: docs/NETWORK.md.
//
// NONMATCHING draft: 43/50 functions match. Open differences:
// - Start (and the server's StartNoAnnounce): the epilogue's `addi r11` is
//   scheduled earlier. Not it: chained or copied callback stores, the
//   direct-IP flag read directly.
// - On2012: the original loads every reply field before storing (struct
//   copy vs. our interleaved copy). Not it: field-by-field copies, a
//   temporary copy, reading the copy back.
// - OnMatchingServer: register choice (reply->result is loaded first).
// - State2011 (98.1%): the iterator with SModeStateWorldClear's shape (a
//   destructor) puts it on the stack. Left: the original's Get() reloads i
//   but reuses the loop test's count (SModeStateWorldClear WaitLeft has the
//   same miss). Not it: At(int) vs At(const int&), const HasNext/Get, a
//   while loop, `ring->count > i`, a u32 index, a Count() getter.
// - StateJoin, State2007, StateRejoin: the original loads the
//   u16 token (SavedWorld.token, Pending2007.b) before the s32 next to it.
//   Any widening of that one argument matches all three ((int) cast, an int
//   local, `& 0xFFFF`), but the call with the u16 member mToken must not be
//   widened, so the callee's prototype is not it (CSocketMS::JoinWorld has no
//   clrlwi either). Not it: s16 or u32 fields, locals of the field types,
//   a SavedWorld* alias, a callback local.
// The code is in src/shared/MsConnect.inc, shared with the server's
// unk_0E1864.cpp.
#define MS_SHOW_MESSAGE fn_3_42EC
#define MS_SHOW_GUIDANCE ShowErrorGuidance
#define MS_ANNOUNCE_TITLE lbl_3_rodata_92F8

#include "shared/MsConnect.inc"
