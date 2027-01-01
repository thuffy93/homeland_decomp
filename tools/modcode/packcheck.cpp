// Added to client.rel and server.rel by tools/packcheck.py: only players with the same mods
// as the host's can join. The first byte of the messages that join (0x103) and return (0x105)
// is 1 for direct IP and 0 for a lobby server, and the host turns away who has it different.
// Its other seven bits, always 0 in the original, carry the pack's number.
#include "types.h"

extern "C" extern const u8 gPackNumber; // 1 to 127

#ifdef MODULE_CLIENT
u8 NetMsgBegin(u16 id);
void NetMsgWriteU8(u8 value);

static u8 sFirst; // the next byte is a message's first

extern "C" u8 PackMsgBegin(u16 id) {
    sFirst = 1;
    return NetMsgBegin(id);
}

extern "C" void PackMsgWriteU8(u8 value) {
    if (sFirst) {
        sFirst = 0;
        value |= gPackNumber << 1;
    }
    NetMsgWriteU8(value);
}
#endif

#ifdef MODULE_SERVER
void PsRead_0103(u8* p);
void PsRead_0105(u8* p);

// Leaves the original's byte if the number is ours, or else one that no host has.
static void CheckPack(u8* p) {
    *p = *p >> 1 == gPackNumber ? *p & 1 : 0xFF;
}

extern "C" void PackRead103(u8* p) {
    PsRead_0103(p);
    CheckPack(p);
}

extern "C" void PackRead105(u8* p) {
    PsRead_0105(p);
    CheckPack(p);
}
#endif
