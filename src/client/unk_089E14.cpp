// The master-server session sequence (MsConnect, placeholder name): connect
// to the master server, follow the 0x2009 redirect, log in, then run the
// requests the game has queued. Protocol notes: docs/NETWORK.md.
//
// NONMATCHING draft: 37/50 functions match. Open differences:
// - StateConnect, StateJoin, State2007, StateRejoin: the original evaluates
//   the call's arguments right to left (struct/global loads before the
//   callback address); local temps and &cb did not change ours.
// - Start/StartJoin: the epilogue's `addi r11` is scheduled earlier.
// - OnJoin, On2012: the original loads every reply field before storing
//   (struct copy vs. our interleaved copy).
// - OnLogin, OnMatchingServer, OnRelogin, OnRejoin, State2011: register
//   choice / reloads of reply->result.
// - State2011: in the original the StatIter lives on the stack (its address
//   is taken somewhere) and Get() reloads i but reuses the loop test's
//   count; a dead `StatIter* p = &it;` gets 0.93, so the real shape differs.
// The server's unk_0E1864.cpp is the same code with module differences, so
// this should become a shared src/shared/*.inc once it matches.
#define MS_SHOW_MESSAGE fn_3_42EC
#define MS_SHOW_GUIDANCE fn_3_43BC
#define MS_ANNOUNCE_TITLE lbl_3_rodata_92F8

#include "shared/MsConnect.inc"
