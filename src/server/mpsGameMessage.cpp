// mpsGameMessage (server.rel, the network library; its RTTI name): a message with
// the player it is from in its header.
// Functions are in the reverse of their address order (-inline deferred). Placeholder names.
#include "types.h"
#define MPSCOMM_STATES_DECL_ONLY
#include "game/mpsServerSystem.h"

#pragma readonly_strings on

mpsGameMessage::mpsGameMessage() {
    mFrom = 0xFFFF;
}

mpsGameMessage::~mpsGameMessage() {}

u8 mpsGameMessage::Clear() {
    mFrom = 0xFFFF;
    return mpsMessage::Clear();
}

u32 mpsGameMessage::HeaderSize() {
    return 4;
}

void mpsGameMessage::WriteHeader(mtStreamOutputBuffer* out) {
    out->Write(mFrom);
    mpsMessage::WriteHeader(out);
}
