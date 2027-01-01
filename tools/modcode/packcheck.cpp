// Added to client.rel and server.rel by tools/packcheck.py: only players with the same mods
// as the host's can join. The first byte of the messages that join (0x103) and return (0x105)
// is 1 for direct IP and 0 for a lobby server, and the host turns away who has it different.
// Its other seven bits, always 0 in the original, carry a number of the pack, so that the
// original refuses it, and is refused, without knowing about packs. Seven bits are too few to
// tell all packs apart, so the whole fingerprint follows at the end of the message, where the
// original's reader ignores it.
#include "types.h"

extern "C" extern const u8 gPackNumber; // 1 to 127
extern "C" extern const u32 gPackPrint; // never 0

#ifdef MODULE_CLIENT
u8 NetMsgBegin(u16 id);
void NetMsgWriteU8(u8 value);
void NetMsgWriteU32(u32 value);
void NetMsgEnd();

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

extern "C" void PackMsgEnd() {
    NetMsgWriteU32(gPackPrint);
    NetMsgEnd();
}
#endif

#ifdef MODULE_SERVER
#include "game/mtStream.h"

extern "C" mtNetStreamInputBuffer* sCurMsg; // the message being read
void PsRead_0103(u8* p);
void PsRead_0105(u8* p);

// Leaves the original's byte if the pack is ours, or else one that no host has.
static void CheckPack(u8* p) {
    unsigned int print = 0;
    // Reading past the end would make the library drop the connection without an answer.
    if (sCurMsg->mPos + sizeof(print) <= sCurMsg->mSize) {
        sCurMsg->Read(print);
    }
    *p = *p >> 1 == gPackNumber && print == gPackPrint ? *p & 1 : 0xFF;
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
