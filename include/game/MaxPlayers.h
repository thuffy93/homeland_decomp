#ifndef GAME_MAXPLAYERS_H
#define GAME_MAXPLAYERS_H

// The most players a world holds: 35 online (client, server), 18 in the
// single-player module.
#ifdef MODULE_ALONE
#define MAX_PLAYERS 18
#else
#define MAX_PLAYERS 35
#endif

#endif
