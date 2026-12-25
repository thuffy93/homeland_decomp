// The master-server session sequence (MsConnect, placeholder name): connect
// to the master server, follow the 0x2009 redirect, log in, then run the
// requests the game has queued. Protocol notes: docs/NETWORK.md.
// The code is in src/shared/MsConnect.inc, shared with the server's
// unk_0E1864.cpp.
#define MS_SHOW_MESSAGE OpenMessageDialog
#define MS_SHOW_GUIDANCE ShowErrorGuidance
#define MS_ANNOUNCE_TITLE lbl_3_rodata_92F8

#include "shared/MsConnect.inc"
