// mpsGameObject (server.rel, the network library): the base of the game's
// message sink; its data callbacks run the connection that called back.
#include "types.h"
#define MPSCOMM_STATES_DECL_ONLY
#include "game/mpsServerSystem.h"

#pragma readonly_strings on

// ---- the game object -------------------------------------------------------------

int mpsGameObject::OnLinkData(u8* data, u16 size, u32 kind, void* msg) {
    if (kind == 1) {
        gServerSystem->RunLink();
        return 1;
    }
    return 0;
}

int mpsGameObject::OnClientData(u16 id, u8* data, u16 size, u32 kind, void* msg) {
    if (kind == 1) {
        gServerSystem->RunClient(id);
        return 1;
    }
    return 0;
}

