#ifndef GAME_CAMERAOFS_H
#define GAME_CAMERAOFS_H

// gCamera's layout differs by module: alone keeps 0x30 creature slots
// (0x12 for players), the client 0x41 (0x23), so alone's fields from +0x104
// on sit 0x44 lower. CAM_OFS turns a client offset into this module's.
#ifdef MODULE_ALONE
#define CAM_OFS(o) ((o) >= 0x104 ? (o) - 0x44 : (o))
#define CAM_PLAYER_SLOTS 0x12
#else
#define CAM_OFS(o) (o)
#define CAM_PLAYER_SLOTS 0x23
#endif

#endif
