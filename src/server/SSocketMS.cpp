// The end of a hosted world (server.rel): the god's "end the game" sequence.
// A countdown runs while the master server is told the time left (0x200F);
// at zero the players who have left are dropped, the god zone is closed, the
// world is saved, every client confirms (message 0x169) and, when the world
// is to be repeated, the players are sent home and a new countdown runs
// before the world ends. The dtk unit name comes from SSocketMS's weak
// IsConnected copy. Names are placeholders.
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
#define BeginHostMsg BeginHostMessage
#define EndHostMsg EndHostMessage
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
SZone* RequestZoneOfMap(int map);      // the zone of a map
int CountAccountPlayers();                // registered player count
int CountConnectedPlayers();                // the connected players
void HostLogLine(const char* text, int a, int b, int c); // a log line (placeholder)
void ForgetTechniquesBut3And4(void* a, SAccountPlayer* player);
void StartLayerFadeBlack(int a, int b, int frames); // starts a fade (main.dol)
void SetNextScene(int a, int b);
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

void CloseWorldEndFrames();
void FinishWorldEnd();
void WaitWorldEndZone();
void TickWorldEndCountdown();
void LeaveWorldEndZone();
void WaitWorldEndListsIdle();
void SaveWorldAtEnd();
void OnWorldEndSaved(int result);
void WaitWorldEndConfirms();
void SendWorldRepeat();
void TickWorldRepeat();
void FadeOutWorldEnd();
void LeaveWorldEndAfterFade();
void OpenWorldEndTimeFrame();
void CloseWorldEndTimeFrame();
void OpenWorldEndWaitFrame();
void CloseWorldEndWaitFrame();
void OnWorldEndDisconnect(void* ctx, int code, u8 flag);
void OnWorldEndTimeReported(void* ctx, int result);

void ResetWorldEnd() {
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

void FinishWorldEnd() {
    CloseWorldEndFrames();
    ResetWorldEnd();
}

void UpdateWorldEnd() {
    switch (lbl_4_bss_53FAC) {
    case 1:
        WaitWorldEndZone();
        break;
    case 3:
        TickWorldEndCountdown();
        break;
    case 4:
        LeaveWorldEndZone();
        break;
    case 5:
        WaitWorldEndListsIdle();
        break;
    case 6:
        SaveWorldAtEnd();
        break;
    case 8:
        WaitWorldEndConfirms();
        break;
    case 9:
        SendWorldRepeat();
        break;
    case 10:
        TickWorldRepeat();
        break;
    case 11:
        FadeOutWorldEnd();
        break;
    case 12:
        LeaveWorldEndAfterFade();
        break;
    case 0:
    case 2:
    case 7:
        break;
    }
}

void PrepareWorldEnd() {
    ResetWorldEnd();
    sZone = RequestZoneOfMap(0x102);
    if (sZone == 0) {
        HANG();
    }
    sZone->Load();
    lbl_4_bss_53FB4 = 1;
    lbl_4_bss_53FAC = 1;
}

void StartWorldEndCountdown(int time) {
    if (lbl_4_bss_53FAC == 2 || lbl_4_bss_53FAC == 3) {
        if (sSocket->IsConnected()) {
            sTime = time;
            lbl_4_bss_53FAC = 3;
            sSocket->SetDisconnectCallback(0, (void*)OnWorldEndDisconnect);
            gActingList.mHandler.Forward2();
            sSocket->Request200F(0, 0, sTime, (s8)CountConnectedPlayers(), (s8)CountAccountPlayers());
        } else {
            FinishWorldEnd();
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

void WaitWorldEndZone() {
    if (ZoneLoaded(sZone)) {
        lbl_4_bss_53FAC = 2;
    }
}

void TickWorldEndCountdown() {
    if (--sTime > 0) {
        OpenWorldEndTimeFrame();
        int code = FormatTime(sTime, CountAccountPlayers());
        sTimeFrame->SetCode(code);
        if (sReportTime > 0 && --sReportTime == 0) {
            sSocket->Request200F(0, (MsResultCallback)OnWorldEndTimeReported, sTime, (s8)CountConnectedPlayers(), (s8)CountAccountPlayers());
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
    sSocket->Request200F(0, (MsResultCallback)OnWorldEndTimeReported, 0, (s8)CountConnectedPlayers(), (s8)CountAccountPlayers());
    CloseWorldEndTimeFrame();
    gActingList.mHandler.Forward3();
    lbl_4_bss_53FAC = 4;
}

void OnWorldEndDisconnect(void* ctx, int code, u8 flag) {
    if (flag) {
        lbl_4_bss_53FAC = 13;
    } else {
        FinishWorldEnd();
        lbl_4_bss_53FD8 = 1;
    }
}

void OnWorldEndTimeReported(void* ctx, int result) {
    if (result == 0) {
        sReportTime = sSocket->GetUnk144Seconds();
    } else {
        sSocket->OnError(0x409);
    }
}

void LeaveWorldEndZone() {
    LeaveGodZone();
    lbl_4_bss_53FAC = 5;
}

void WaitWorldEndListsIdle() {
    if (ListsIdle()) {
        lbl_4_bss_53FAC = 6;
    }
}

void SaveWorldAtEnd() {
    StartSave(OnWorldEndSaved);
    HostAddressAll();
    if (BeginHostMsg(0x2E7)) {
        EndHostMsg();
    }
    lbl_4_bss_53FAC = 7;
}

void OnWorldEndSaved(int result) {
    if (lbl_4_bss_53FAC != 13) {
        if (result == 0) {
            lbl_4_bss_53FAC = 8;
            OpenWorldEndWaitFrame();
        } else {
            FinishWorldEnd();
            lbl_4_bss_53FD8 = 1;
        }
    }
}

void WaitWorldEndConfirms() {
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
    FinishWorldEnd();
}

// Message 0x169: the client has saved.
void Recv169() {
    sConfirmed.Set(gCurClient->mId, 1);
}

// Message 0x168: a client asks for the time left.
void Recv168() {
    if (lbl_4_bss_53FAC == 3 && gCurClient->mPlayer != 0) {
        HostSendEscaped((SPlayer*)gCurClient->mPlayer);
        int time = sTime;
        if (BeginHostMsg(0x2E6)) {
            gHostStream->WriteSize(time);
            EndHostMsg();
        }
    }
}

void StartWorldClearEnd() {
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
        ForgetTechniquesBut3And4(p->m490, p);
    }
    lbl_4_bss_53FAC = 9;
}

void CancelWorldRepeat() {
    if (sRepeat) {
        sRepeat = 0;
        sTime = 0;
        CloseWorldEndTimeFrame();
    }
}

void SendWorldRepeat() {
    if (ListsIdle()) {
        if (sRepeat) {
            sTime = 18000;
        }
        gActingList.mHandler.Forward6();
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

void TickWorldRepeat() {
    if (sRepeat) {
        if (--sTime > 0) {
            OpenWorldEndTimeFrame();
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
    if (lbl_4_bss_53FAC == 10 && CountConnectedPlayers() == 0) {
        HostLogLine(lbl_4_rodata_26328, 0, 0, 1);
        lbl_4_bss_53FAC = 11;
    }
    if (lbl_4_bss_53FAC == 11) {
        gActingList.mHandler.Forward7();
    }
}

void FadeOutWorldEnd() {
    CloseWorldEndTimeFrame();
    StartLayerFadeBlack(0, 0, 5);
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

void LeaveWorldEndAfterFade() {
    if (!Fading(lbl_804605AC)) {
        if (sRepeat) {
            SetScene17();
        } else {
            SetNextScene(11, 0);
        }
        FinishWorldEnd();
    }
}

void OpenWorldEndTimeFrame() {
    if (sTimeFrame == 0) {
        sTimeFrame = new FrameText((s16)lbl_804D959C, (s16)lbl_804D95A0, "");
    }
}

void CloseWorldEndTimeFrame() {
    if (sTimeFrame != 0) {
        sTimeFrame->mFlags |= kFrameClosed;
        sTimeFrame = 0;
    }
}

void OpenWorldEndWaitFrame() {
    if (sWaitFrame == 0) {
        sWaitFrame = new FrameText("\x82\xB5\x82\xCE\x82\xE7\x82\xAD\x82\xA8\x91\xD2\x82\xBF\x82\xAD\x82\xBE\x82\xB3\x82\xA2");
    }
}

void CloseWorldEndWaitFrame() {
    if (sWaitFrame != 0) {
        sWaitFrame->mFlags |= kFrameClosed;
        sWaitFrame = 0;
    }
}

void CloseWorldEndFrames() {
    CloseWorldEndTimeFrame();
    CloseWorldEndWaitFrame();
}
}

