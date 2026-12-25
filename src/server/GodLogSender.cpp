// Sending the god's message log to a player (server): a snapshot of the
// log, then its lines a few at a time as the player's socket has room
// (messages 0x256 start, 0x257 a line, 0x258 done or refused). One player
// at a time. Names are placeholders.
#include "types.h"
#include "game/common.h"
#include "game/SCreature.h"
#include "game/HostMsg.h"
#include "game/main/Sheet.h"

extern "C" {
void* memcpy(void* dst, const void* src, unsigned long n);
unsigned long strlen(const char* s);
u32 ClientSendRoom(void* socket); // the socket's free output room
}
void HostSendEscaped(SPlayer* player);

// The god's log (GodChargeSheet.cpp).
class GodChargeSheet : public ChargeSheet {
public:
    virtual const char* GetLine(int i);
    virtual char* GetEntry(int i);
    virtual int GetCapacity();
    virtual void SetTag(int i, u16 tag);
    virtual u16 GetTag(int i);

    /* 0x0008 */ char mEntries[500][0x3B];
};
extern GodChargeSheet gGodChargeSheet;

struct GodLogSender {
    GodLogSender();
    void Start(SAccountPlayer* player);
    void Tick();

    /* 0x0 */ u16 mTo;    // the player's ID (0xFFFF: none)
    /* 0x2 */ s16 mPos;   // the next line
    /* 0x4 */ s16 mCount; // the log's line count
    /* 0x6 */ s16 mLines; // the lines to send
};

GodLogSender::GodLogSender() {
    mTo = 0xFFFF;
}

GodLogSender gGodLogSender;
char gGodLogLines[500][0x3B]; // the snapshot

void GodLogSender::Start(SAccountPlayer* player) {
    s16 n;
    GodChargeSheet* sheet = &gGodChargeSheet;
    bool empty = sheet->mHead == 0;
    if (mTo != 0xFFFF || empty) {
        HostSendEscaped(player);
        u16 id = player->mId;
        if (BeginHostMsg(0x258)) {
            HostWriteU16(id);
            HostWriteS8(0);
            HostWriteS16(0);
            EndHostMsg();
        }
        return;
    }
    mLines = sheet->mHead;
    HostSendEscaped(player);
    u16 id = player->mId;
    n = mLines;
    if (BeginHostMsg(0x256)) {
        HostWriteU16(id);
        HostWriteS16(n);
        EndHostMsg();
    }
    mTo = player->mId;
    mCount = sheet->mCount;
    memcpy(gGodLogLines, gGodChargeSheet.mEntries, mLines * 0x3B);
    mPos = 0;
}

// The locals are declared up front: this order gives the original registers.
void GodLogSender::Tick() {
    SAccountPlayer* player;
    int room;
    int n;
    int i;
    u16 id;
    s16 count;
    s16 len;
    u16 to;
    char* line;
    void* socket;
    if (mTo == 0xFFFF) {
        return;
    }
    socket = 0;
    player = FindPlayer(mTo);
    if (player != 0) {
        socket = player->mClient;
    }
    if (socket == 0 || player == 0) {
        mTo = 0xFFFF;
        return;
    }
    room = ClientSendRoom(socket) - 0x800;
    if (room < 0x3B) {
        return;
    }
    n = room / 0x3B;
    for (i = 0; i < n; i++) {
        HostSendEscaped(player);
        line = gGodLogLines[mPos];
        len = strlen(line) + 1;
        id = mTo;
        if (BeginHostMsg(0x257)) {
            HostWriteU16(id);
            HostWriteS16(len);
            HostStreamWriteData(gHostStream, line, len, 0, 2);
            EndHostMsg();
        }
        mPos++;
        if (mPos >= mLines) {
            HostSendEscaped(player);
            count = mCount;
            to = mTo;
            if (BeginHostMsg(0x258)) {
                HostWriteU16(to);
                HostWriteS8(1);
                HostWriteS16(count);
                EndHostMsg();
            }
            mTo = 0xFFFF;
            return;
        }
    }
}
