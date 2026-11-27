// The end of a hosted world (server.rel): the god's "end the game" sequence.
// A countdown runs while the master server is told the time left (0x200F);
// at zero the players who have left are dropped, the god zone is closed, the
// world is saved, every client confirms (message 0x169) and, when the world
// is to be repeated, the players are sent home and a new countdown runs
// before the world ends. The dtk unit name comes from SSocketMS's weak
// IsConnected copy. Names are placeholders.
// NONMATCHING: only IsConnected (88%): the original returns bool (srwi), but
// SocketBase.h/CSocket.h declare it u8 (extrwi). With bool in SocketBase.h,
// CSocket.h, SSocketMS.h (and the local declarations in NetMsg.inc,
// CMyPlayer_2.cpp, MIRingGameComment.cpp, CModeGameMoveZone.cpp) the unit
// matches and links (5 files OK), and client CSocket::IsConnected matches too.
#include "types.h"
// SocketBase.h's view of Frame is renamed so that RelFrame.h's FrameText
// (0x120 bytes) can be used.
#define Frame SocketFrame
#include "game/SSocketMS.h"
#undef Frame
#include "game/RelFrame.h"
#include "game/SCreature.h"
#include "game/GodState.h"
#include "game/HostClient.h"
#include "game/BitArray.h"

#define HANG() while (true) {}
#define PLAYER_MAX 0x23

// The host's outgoing message stream (game/HostMsg.h, which clashes with
// SSocketMS.h's block writer).
class HostStream {
public:
    virtual void Unk08();
    virtual void WriteU8(u8 value);
    virtual void WriteU16(u16 value);
    virtual void WriteU32(u32 value);
    virtual void WriteFloat(f32 value);
    virtual void Unk1C();
    virtual void WriteS8(s8 value);
    virtual void WriteS16(s16 value);
    virtual void WriteSize(u32 value); // slot 0x28
};
#define gHostStream lbl_4_bss_55854
#define BeginHostMsg fn_4_6D3A8
#define EndHostMsg fn_4_6D424
extern "C" {
extern HostStream* gHostStream;
u8 BeginHostMsg(u16 id); // nonzero when the message can be written
void EndHostMsg(void);
}
void HostSendEscaped(SPlayer* player);

struct PoolView {
    u8 unk0[4];
    u8* mCells;
    u8 unk8[4];
    int mCellSize;
};

struct PoolIter {
    PoolIter(void* array, int start, int count, int kind);
    void Next();
    void* Get() { return mArray->mCells + mIndex * mArray->mCellSize; }

    PoolView* mArray;
    int unk4;
    int unk8;
    int mEnd;
    int mIndex;
};

// The clients that confirmed the save (message 0x169), by connection ID.
struct ClientBits : BitArray<PLAYER_MAX> {
    ClientBits() { Clear(); }
};

extern u8 gNetObjects[];
extern Client* gCurClient;
extern SSocketMS lbl_4_bss_54548; // the master-server socket (SNetStartupTask.cpp)

extern "C" {
SZone* fn_4_580B0(int map);      // the zone of a map
int fn_4_145F4();                // registered player count
int fn_4_14688();                // the world is open
void fn_4_139B0(const char* text, int a, int b, int c); // a log line (placeholder)
void fn_4_E7648(void* a, SAccountPlayer* player);
void fn_80030E50(int a, int b, int frames); // starts a fade (main.dol)
void fn_8000586C(int a, int b);
extern const int lbl_804D959C; // the countdown window's position (main.dol)
extern const int lbl_804D95A0;
extern int lbl_804605AC;       // the fade state (main.dol)
extern MsWorldRecord lbl_8017C690; // the world record
extern const char* const lbl_4_rodata_26328;
}
int FormatTime(u32 frames, int players);
int FormatTime2(u32 frames);
void LeaveGodZone();
u8 ListsIdle();
void StartSave(void (*done)(int));
void HostAddressAll();
void SetScene17();
void MoveAll(int map, int a, int b, u16 g);
void BagCall110B48(SBag* bag, int a);
void BagDuplicate(SBag* bag, int item);

static inline Client* AccountOf(void* player) {
    return *(Client**)((u8*)player + 0x4EC);
}

const u8 kFrameClosed = 0x40; // Frame::mFlags: closed

extern "C" {
int lbl_4_bss_53FAC;        // the phase (0: none)
static SSocketMS* sSocket;
int lbl_4_bss_53FB4;
static s8 sRepeat;          // the world is to be repeated
static int sTime;           // frames left
static int sReportTime;     // frames to the next 0x200F
static SZone* sZone;
static ClientBits sConfirmed;
static Frame* sTimeFrame;
static Frame* sWaitFrame;
s8 lbl_4_bss_53FD8; // the world end failed (SModeGame.cpp)
static int sLeftTime;

void fn_4_65A64();
void fn_4_64D3C();
void fn_4_64F2C();
void fn_4_64F6C();
void fn_4_65244();
void fn_4_65270();
void fn_4_652A4();
void fn_4_652F0(int result);
void fn_4_65344();
void fn_4_65690();
void fn_4_65758();
void fn_4_65834();
void fn_4_65870();
void fn_4_65930();
void fn_4_659A0();
void fn_4_659D8();
void fn_4_65A2C();
void fn_4_6519C(void* ctx, int code, u8 flag);
void fn_4_651E0(void* ctx, int result);

void fn_4_64CA8() {
    lbl_4_bss_53FAC = 0;
    lbl_4_bss_53FB4 = 0;
    sRepeat = 0;
    sTime = 0;
    sReportTime = 0;
    sZone = 0;
    sConfirmed.Clear();
    sTimeFrame = 0;
    sWaitFrame = 0;
    sSocket = &lbl_4_bss_54548;
    sReportTime = sSocket->GetUnk144Seconds();
    lbl_4_bss_53FD8 = 0;
    sLeftTime = 0;
}

void fn_4_64D3C() {
    fn_4_65A64();
    fn_4_64CA8();
}

void fn_4_64D60() {
    switch (lbl_4_bss_53FAC) {
    case 1:
        fn_4_64F2C();
        break;
    case 3:
        fn_4_64F6C();
        break;
    case 4:
        fn_4_65244();
        break;
    case 5:
        fn_4_65270();
        break;
    case 6:
        fn_4_652A4();
        break;
    case 8:
        fn_4_65344();
        break;
    case 9:
        fn_4_65690();
        break;
    case 10:
        fn_4_65758();
        break;
    case 11:
        fn_4_65834();
        break;
    case 12:
        fn_4_65870();
        break;
    case 0:
    case 2:
    case 7:
        break;
    }
}

void fn_4_64DF0() {
    fn_4_64CA8();
    sZone = fn_4_580B0(0x102);
    if (sZone == 0) {
        HANG();
    }
    sZone->Load();
    lbl_4_bss_53FB4 = 1;
    lbl_4_bss_53FAC = 1;
}

void fn_4_64E48(int time) {
    if (lbl_4_bss_53FAC == 2 || lbl_4_bss_53FAC == 3) {
        if (sSocket->IsConnected()) {
            sTime = time;
            lbl_4_bss_53FAC = 3;
            sSocket->SetDisconnectCallback(0, (void*)fn_4_6519C);
            gActingList.Forward2();
            sSocket->Request200F(0, 0, sTime, (s8)fn_4_14688(), (s8)fn_4_145F4());
        } else {
            fn_4_64D3C();
        }
    }
}

}

bool SSocketMS::IsConnected() {
    return mState == 5;
}

extern "C" {
static inline bool ZoneLoaded(SZone* zone) {
    return zone->mState >= 2 && zone->mState <= 3;
}

void fn_4_64F2C() {
    if (ZoneLoaded(sZone)) {
        lbl_4_bss_53FAC = 2;
    }
}

void fn_4_64F6C() {
    if (--sTime > 0) {
        fn_4_65930();
        int code = FormatTime(sTime, fn_4_145F4());
        sTimeFrame->SetCode(code);
        if (sReportTime > 0 && --sReportTime == 0) {
            sSocket->Request200F(0, (MsResultCallback)fn_4_651E0, sTime, (s8)fn_4_14688(), (s8)fn_4_145F4());
        }
        return;
    }
    sTime = 0;
    if (++sLeftTime >= 750) {
        sLeftTime = 750;
        PoolIter it = PoolIter(gNetObjects, 0, PLAYER_MAX, 0x8011);
        for (; it.mIndex < it.mEnd; it.Next()) {
            SAccountPlayer* p = (SAccountPlayer*)it.Get();
            if (AccountOf(p) == 0) {
                p->SetLeft();
            }
        }
    }
    PoolIter it = PoolIter(gNetObjects, 0, PLAYER_MAX, 0x8011);
    for (; it.mIndex < it.mEnd; it.Next()) {
        u8* p = (u8*)it.Get();
        if (p[0x48] != 0) {
            return;
        }
        if (AccountOf(p) == 0) {
            return;
        }
    }
    sSocket->Request200F(0, (MsResultCallback)fn_4_651E0, 0, (s8)fn_4_14688(), (s8)fn_4_145F4());
    fn_4_659A0();
    gActingList.Forward3();
    lbl_4_bss_53FAC = 4;
}

void fn_4_6519C(void* ctx, int code, u8 flag) {
    if (flag) {
        lbl_4_bss_53FAC = 13;
    } else {
        fn_4_64D3C();
        lbl_4_bss_53FD8 = 1;
    }
}

void fn_4_651E0(void* ctx, int result) {
    if (result == 0) {
        sReportTime = sSocket->GetUnk144Seconds();
    } else {
        sSocket->OnError(0x409);
    }
}

void fn_4_65244() {
    LeaveGodZone();
    lbl_4_bss_53FAC = 5;
}

void fn_4_65270() {
    if (ListsIdle()) {
        lbl_4_bss_53FAC = 6;
    }
}

void fn_4_652A4() {
    StartSave(fn_4_652F0);
    HostAddressAll();
    if (BeginHostMsg(0x2E7)) {
        EndHostMsg();
    }
    lbl_4_bss_53FAC = 7;
}

void fn_4_652F0(int result) {
    if (lbl_4_bss_53FAC != 13) {
        if (result == 0) {
            lbl_4_bss_53FAC = 8;
            fn_4_659D8();
        } else {
            fn_4_64D3C();
            lbl_4_bss_53FD8 = 1;
        }
    }
}

void fn_4_65344() {
    PoolIter it = PoolIter(gNetObjects, 0, PLAYER_MAX, 0x8011);
    for (; it.mIndex < it.mEnd; it.Next()) {
        Client* a = AccountOf(it.Get());
        if (a != 0) {
            u16 id = a->mId;
            if (id >= PLAYER_MAX) {
                HANG();
            }
            if (!sConfirmed.Get(id)) {
                return;
            }
        }
    }
    fn_4_64D3C();
}

// Message 0x169: the client has saved.
void fn_4_65428() {
    sConfirmed.Set(gCurClient->mId, 1);
}

// Message 0x168: a client asks for the time left.
void fn_4_6546C() {
    if (lbl_4_bss_53FAC == 3 && gCurClient->mPlayer != 0) {
        HostSendEscaped((SPlayer*)gCurClient->mPlayer);
        int time = sTime;
        if (BeginHostMsg(0x2E6)) {
            gHostStream->WriteSize(time);
            EndHostMsg();
        }
    }
}

void fn_4_654F8() {
    if (lbl_4_bss_53FAC != 0) {
        HANG();
    }
    lbl_4_bss_53FB4 = 2;
    sRepeat = lbl_8017C690.repeat;
    MoveAll(0x102, 0, 0, 0);
    PoolIter it = PoolIter(gNetObjects, 0, PLAYER_MAX, 0x8011);
    for (; it.mIndex < it.mEnd; it.Next()) {
        SAccountPlayer* p = (SAccountPlayer*)it.Get();
        p->SetHome(0x102, 0, "\x82\xCD\x82\xB1\x82\xD4\x82\xCB", 0);
        BagCall110B48(p->GetBag(), 1);
        BagDuplicate(p->GetBag(), 0x91);
        fn_4_E7648(p->m490, p);
    }
    lbl_4_bss_53FAC = 9;
}

void fn_4_6564C() {
    if (sRepeat) {
        sRepeat = 0;
        sTime = 0;
        fn_4_659A0();
    }
}

void fn_4_65690() {
    if (ListsIdle()) {
        if (sRepeat) {
            sTime = 18000;
        }
        gActingList.Forward6();
        HostAddressAll();
        s8 repeat;
        int time = sTime;
        repeat = sRepeat;
        if (BeginHostMsg(0x2E8)) {
            gHostStream->WriteS8(repeat);
            gHostStream->WriteSize(time);
            EndHostMsg();
        }
        lbl_4_bss_53FAC = 10;
    }
}

void fn_4_65758() {
    if (sRepeat) {
        if (--sTime > 0) {
            fn_4_65930();
            int code = FormatTime2(sTime);
            sTimeFrame->SetCode(code);
        } else {
            HostAddressAll();
            if (BeginHostMsg(0x2E9)) {
                EndHostMsg();
            }
            lbl_4_bss_53FAC = 11;
        }
    }
    if (lbl_4_bss_53FAC == 10 && fn_4_14688() == 0) {
        fn_4_139B0(lbl_4_rodata_26328, 0, 0, 1);
        lbl_4_bss_53FAC = 11;
    }
    if (lbl_4_bss_53FAC == 11) {
        gActingList.Forward7();
    }
}

void fn_4_65834() {
    fn_4_659A0();
    fn_80030E50(0, 0, 5);
    lbl_4_bss_53FAC = 12;
}

static inline u8 Fading45(int s) {
    u8 r = 1;
    if (!((u32)(s - 4) <= 1)) {
        r = 0;
    }
    return r;
}
static inline u8 Fading6(int s) {
    u8 r = 1;
    if (!Fading45(s) && s != 6) {
        r = 0;
    }
    return r;
}
static inline u8 Fading7(int s) {
    u8 r = 1;
    if (!Fading6(s) && s != 7) {
        r = 0;
    }
    return r;
}
static inline u8 Fading(int s) {
    u8 r = 1;
    if (!Fading7(s) && s != 8) {
        r = 0;
    }
    return r;
}

void fn_4_65870() {
    if (!Fading(lbl_804605AC)) {
        if (sRepeat) {
            SetScene17();
        } else {
            fn_8000586C(11, 0);
        }
        fn_4_64D3C();
    }
}

void fn_4_65930() {
    if (sTimeFrame == 0) {
        sTimeFrame = new FrameText((s16)lbl_804D959C, (s16)lbl_804D95A0, "");
    }
}

void fn_4_659A0() {
    if (sTimeFrame != 0) {
        sTimeFrame->mFlags |= kFrameClosed;
        sTimeFrame = 0;
    }
}

void fn_4_659D8() {
    if (sWaitFrame == 0) {
        sWaitFrame = new FrameText("\x82\xB5\x82\xCE\x82\xE7\x82\xAD\x82\xA8\x91\xD2\x82\xBF\x82\xAD\x82\xBE\x82\xB3\x82\xA2");
    }
}

void fn_4_65A2C() {
    if (sWaitFrame != 0) {
        sWaitFrame->mFlags |= kFrameClosed;
        sWaitFrame = 0;
    }
}

void fn_4_65A64() {
    fn_4_659A0();
    fn_4_65A2C();
}
}

