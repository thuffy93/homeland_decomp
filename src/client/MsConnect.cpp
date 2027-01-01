// The master-server session sequence (MsConnect, placeholder name): connect
// to the master server, follow the 0x2009 redirect, log in, then run the
// requests the game has queued. Protocol notes: docs/game/network.md.
// The code is in src/shared/net/MsConnect.inc, shared with the server's
// MsConnect.cpp.
#define MS_SHOW_MESSAGE OpenMessageDialog
#define MS_SHOW_REWARDS ShowRewardDialog
#define MS_ANNOUNCE_TITLE lbl_3_rodata_92F8

#include "shared/net/MsConnect.inc"
