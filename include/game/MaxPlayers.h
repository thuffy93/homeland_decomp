#ifndef GAME_MAXPLAYERS_H
#define GAME_MAXPLAYERS_H

// The most players a world holds: 35 online (client, server), 18 in the
// single-player module. An area holds up to CAMERA_SLOTS creatures (the
// camera keeps a slot for each, the players' slots first).
#ifdef MODULE_ALONE
#define MAX_PLAYERS 18
#define CAMERA_SLOTS 0x30
#else
#define MAX_PLAYERS 35
#define CAMERA_SLOTS 0x41
#endif

#endif
