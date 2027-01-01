// The god system's screen machine (server TState_GodSystem; gActingList,
// whose GodStateHandler does the work): the world, dungeon and detail screens it switches
// between, the countdown to the world's shutdown (announced every few
// hundred frames, then a save), the autosave, the god's flags and points
// (saved with the world), and the calls it forwards to the current screen
// and to the detail screen's creatures. TState<GodSystem>'s base virtuals
// are here. Names are placeholders.
#include "types.h"
#include "game/common.h"
#include "game/GodState.h"
#include "game/main/CellArray.h"

#define HANG() while (true) {}

class SZone;
class mpsStream {
public:
    void WriteData(void* data, u32 size);
    void WriteU32(u32 v);
    void ReadU32(u32* v);
};


// The announcer (slot 0x28: the seconds left).
class GodAnnouncer {
public:
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual void Countdown(int seconds);
};

GodSystem gActingList;

u8 HostA0280();

extern "C" {
int MenuStackForPlayer(int a);
void ClearSystemMessages(void* a);
u8 BeginHostMessage(int a);
void EndHostMessage(void);
void FormatFullWidthNumber(int value, char* out);
int sprintf(char* out, const char* fmt, ...);
void HostLogLine(const char* text, int a, int b, int c);
void MpsDisconnectAllClients(void* clients);
void StopSound(int screen);
int CountConnectedPlayers(void);
void CancelWorldRepeat(void); // SSocketMS.cpp
void StreamReadRaw(mpsStream* s, void* data, u32 size);
void* ObjArrayFindById(void* objects, u16 id);
void SetNextScene(int a, int b);
void GodShowMessage(GodState* s, const char* text); // shows a message
void InitGodSystem(GodStateHandler* h);
void UpdateGodSystemTask(void);
void SaveGodSystem(GodStateHandler* h, mpsStream* s);
void LoadGodSystem(GodStateHandler* h, mpsStream* s);
}
void HostAddressAll();
void CloseWhisper(); // GodMiracles
// Sends the god's log to a player (GodLogSender).
class SAccountPlayer;
struct GodLogSender {
    void Start(SAccountPlayer* player);
    void Tick();
    u8 unk0[8];
};
extern GodLogSender gGodLogSender;
int HostSay(const char* text, bool a, int b);
void HostA0390(int a);
void StartSave(void (*done)(int result));
void GodCursorScreenPos(ScreenPos* out);

extern void* gSystemMessageFrame;
extern int gMemoryCardOp;
extern GodAnnouncer* gHostStream;
extern const char gSaveFileName[];
class mpsPlayerServerSystem;
extern mpsPlayerServerSystem* gClientsActive; // SNetStartupTask.cpp
extern const char* gMsgShutdownCancelled;
extern u8 gNetObjects[];
extern const int gMapAreaTile[]; // each map's world (0x4D: none)
extern const char* const gMsgZoneOpened[];
extern const char* const gMsgCantSaveNow; // (GodTexts's texts)
extern const char* const gMsgCantSuspendDuringEvent;
extern CellArray sZones;

void InitGodSystem(GodStateHandler* h) {
    gActingList.mHandler.mMenuStack = MenuStackForPlayer(0);
    int i = 10;
    while (i-- > 0) {
        h->mGodFlags[i] = 0;
    }
    h->mOptions = 0;
    h->mPoints = 0;
    h->mOwner = &gActingList;
    h->mState = 0;
}

// Opens the world map.
void GodStateHandler::ToWorldView() {
    Change(new (&gActingList.mHandler) GodStateWorldView);
    mCountdown = 0;
    mDelay = 0;
    mPhase = 0;
    mSaveAtEnd = 0;
    mAutoSave = 0x4650;
    ClearSystemMessages(gSystemMessageFrame);
}

void TState<GodSystem>::Enter(GodSystem* owner) {
}

void TState<GodSystem>::Exit(GodSystem* owner) {
}

void GodStateHandler::Shutdown() {
    if (mState != 0) {
        mState->Exit(&gActingList);
    }
    if (mState != 0) {
        mState->Exit(mOwner);
    }
    mState = 0;
    CloseWhisper();
}

// A frame of the god system (a task).
void UpdateGodSystemTask(void) {
    gGodLogSender.Tick();
    if (gMemoryCardOp == 0 && !gActingList.mHandler.TickShutdown()) {
        gActingList.mHandler.AutoSave();
        if (gActingList.mHandler.mState != 0) {
            gActingList.mHandler.mState->Update(&gActingList);
        }
    }
}

static void OnShutdownSaved(int result);
static void OnShutdownFaded(int a, int b, void* data);

// The shutdown countdown (true: the screens stop).
u8 GodStateHandler::TickShutdown() {
    int phase;
    do {
    phase = mPhase;
    switch (phase) {
    case 1: {
        if (AnyEventZone()) {
            CancelShutdown();
            return 1;
        }
        switch (mCountdown) {
        case 150:
        case 300:
        case 600:
        case 900:
        case 1200:
        case 1500:
        case 1800: {
            u32 seconds = (u32)mCountdown / 30;
            HostAddressAll();
            if (BeginHostMessage(0x176)) {
                gHostStream->Countdown(seconds);
                EndHostMessage();
            }
            char num[0x64];
            char text[0xC8];
            FormatFullWidthNumber(seconds, num);
            sprintf(text, "\x82\xa0\x82\xc6 %s\x82\xd1\x82\xe5\x82\xa4\x82\xc5 \x82\xbf\x82\xe3\x82\xa4\x82\xbe\x82\xf1\x82\xb5\x82\xdc\x82\xb7\x81\x42", num, gSaveFileName);
            HostLogLine(text, 0, 0, 1);
            break;
        }
        }
        if (mCountdown > 0) {
            mCountdown--;
            if (mCountdown == 0) {
                MpsDisconnectAllClients(gClientsActive);
                if (mSaveAtEnd) {
                    mPhase = 4;
                } else {
                    mPhase = 8;
                }
            }
        }
        return 1;
    }
    case 4:
        if (HostA0280()) {
            StartSave(OnShutdownSaved);
            mPhase = 5;
        }
        return 1;
    case 5:
        return 1;
    case 6:
        StopSound(0x21C);
        mPhase = 7;
        mDelay = 0x1E;
        return 1;
    case 7:
        mDelay--;
        if (mDelay == 0) {
            ((GodState*)gActingList.mHandler.mState)->FadeOut(OnShutdownFaded);
            mPhase = 8;
        }
        return 1;
    case 8:
        return 0;
    }
    } while (mPhase != phase);
    return 0;
}

void GodStateHandler::Draw() {
    if (gActingList.mHandler.mState != 0) {
        ((GodState*)gActingList.mHandler.mState)->UpdateTexts();
    }
}

// A zone of the server starts: the god learns of its world (a message the
// first time), and the screen hears of it; the event zones open the detail
// screen.
static inline bool GodFlagGet(GodStateHandler* h, u32 i) {
    if (i >= 0x4C) {
        HANG();
    }
    return ((1 << (i & 7)) & (s8)h->mGodFlags[i >> 3]) != 0;
}
static inline bool GodFlagOn(GodStateHandler* h, u32 i) {
    if (i >= 0x4C) {
        HANG();
    }
    return GodFlagGet(h, i);
}
static inline void GodFlagSet(GodStateHandler* h, u32 i) {
    if (i >= 0x4C) {
        HANG();
    }
    h->mGodFlags[i >> 3] |= 1 << (i & 7);
}
// Identity inline: passing a value through it changes MWCC's register allocation (docs/guides/permuter.md).
template <class T> static inline T ReadRef(T& v) { return v; }
void GodStateHandler::AddZone(SZone* zone) {
    GodZone* z = (GodZone*)zone;
    int map = ReadRef(z->mMap);
    int world = gMapAreaTile[map];
    if (world != 0x4D) {
        bool on = GodFlagOn(this, world);
        if (!on) {
            const GodAreaInfo* info = GodMapArea(map);
            int m = z->mMap;
            if (m != 0x13 && m != 0xBF && info->mName[0] != 0) {
                char text[0x64];
                sprintf(text, gMsgZoneOpened[0], info->mName);
                HostLogLine(text, 0, 0, 1);
            }
        }
        GodFlagSet(this, world);
    }
    if (mState != 0) {
        ((GodState*)mState)->OnZoneAdded(zone);
        int m = z->mMap;
        if (m == 0x104 || m == 0x105) {
            GodStateDetailView* s = new (&gActingList.mHandler) GodStateDetailView;
            if (s != 0 && s->SetZone(z->mMap)) {
                GodStateHandler* h = &gActingList.mHandler;
                h->Change(s);
            }
        }
    }
}

void GodStateHandler::RemoveZone(SZone* zone) {
    if (mState != 0) {
        ((GodState*)mState)->OnZoneRemoved(zone);
    }
}

void GodStateHandler::Forward0(SCreature* player) {
    if (mState != 0) {
        ((GodState*)mState)->OnPlayerJoined(player);
    }
}

void GodStateHandler::Forward1(SCreature* player) {
    if (mState != 0) {
        ((GodState*)mState)->OnPlayerLeft(player);
    }
}

void GodStateHandler::Forward2() {
    if (mState != 0) {
        ((GodState*)mState)->MenusOn2();
    }
}

void GodStateHandler::Forward3() {
    if (mState != 0) {
        ((GodState*)mState)->MenusOff3();
    }
}

void GodStateHandler::Forward4() {
    if (mState != 0) {
        ((GodState*)mState)->MenusOn4();
    }
}

void GodStateHandler::Forward5() {
    if (mState != 0) {
        ((GodState*)mState)->MenusOff5();
    }
}

void GodStateHandler::Forward6() {
    if (mState != 0) {
        ((GodState*)mState)->MenusOn6();
    }
}

void GodStateHandler::Forward7() {
    if (mState != 0) {
        ((GodState*)mState)->MenusOff7();
    }
}

void GodStateHandler::GetCursor(ScreenPos* out) {
    if (mState == 0) {
        out->x = 0x140;
        out->y = 0xF0;
        return;
    }
    ((GodState*)mState)->GetCursor(out);
}

void GodStateHandler::GetScreenCursor(ScreenPos* out) {
    if (mState == 0) {
        out->x = 0x140;
        out->y = 0xF0;
        return;
    }
    if (((GodState*)mState)->GetId() == 3) {
        GodCursorScreenPos(out);
        return;
    }
    ((GodState*)mState)->GetCursor(out);
}

int GodState::GetId() {
    return 0;
}

GodZone* GodStateHandler::CurrentZone() {
    GodStateDetailView* s = (GodStateDetailView*)Find(3);
    if (s != 0) {
        return s->Zone();
    }
    return 0;
}

SCreature* GodStateHandler::CurrentPicked() {
    GodStateDetailView* s = (GodStateDetailView*)Find(3);
    if (s != 0) {
        return (SCreature*)s->PickedValue();
    }
    return 0;
}

// The world shuts down (with a save at the end).
void GodStateHandler::StartShutdown() {
    if (AnyEventZone()) {
        GodShowMessage((GodState*)mState, gMsgCantSuspendDuringEvent);
        return;
    }
    mPhase = 1;
    mSaveAtEnd = 1;
    HostA0390(4);
    if (CountConnectedPlayers()) {
        mCountdown = 0x708;
    } else {
        mCountdown = 0x96;
    }
    mAutoSave = -1;
    if (((GodState*)gActingList.mHandler.mState)->GetId() != 1) {
        GodStateHandler* h = &gActingList.mHandler;
        h->Change(new (h) GodStateWorldView);
    }
}

void GodStateHandler::CancelShutdown() {
    if (mPhase == 1) {
        mPhase = 0;
        mCountdown = 0;
        HostAddressAll();
        if (BeginHostMessage(0x177)) {
            EndHostMessage();
        }
        HostSay(gMsgShutdownCancelled, 1, 0);
    }
}

void GodStateHandler::ResetShutdown() {
    mPhase = 0;
    mCountdown = 0;
}

// Whether a zone has an event going on.
s8 GodStateHandler::AnyEventZone() {
    for (CellArrayIterator3 it = CellArrayIterator3(&sZones); !it.IsEnd(); it.Next()) {
        if (((GodZone*)it.Get())->mEventOn != 0) {
            return 1;
        }
    }
    return 0;
}

// The world restarts (no save).
void GodStateHandler::StartRestart() {
    mPhase = 1;
    mSaveAtEnd = 0;
    mCountdown = 0x96;
    mAutoSave = -1;
    CancelWorldRepeat();
    if (((GodState*)gActingList.mHandler.mState)->GetId() != 1) {
        GodStateHandler* h = &gActingList.mHandler;
        h->Change(new (h) GodStateWorldView);
    }
}

static void OnShutdownSaved(int result) {
    gActingList.mHandler.mPhase = 6;
}

void GodStateHandler::ClearAutoSave() {
    mAutoSave = 0;
}

static void OnAutoSaved(int result);

void GodStateHandler::AutoSave() {
    if (mAutoSave > 0) {
        mAutoSave--;
    }
    if (mAutoSave == 0 && HostA0280()) {
        ((GodState*)mState)->CloseMenus();
        StartSave(OnAutoSaved);
        mAutoSave = 0x4650;
    }
}

static void OnAutoSaved(int result) {
}

static void OnShutdownFaded(int a, int b, void* data) {
    SetNextScene(0xB, 0);
}

void SaveGodSystem(GodStateHandler* h, mpsStream* s) {
    s->WriteData(&h->mOptions, 1);
    s->WriteU32(h->mPoints);
    s->WriteData(h->mGodFlags, 0xA);
}

void LoadGodSystem(GodStateHandler* h, mpsStream* s) {
    StreamReadRaw(s, &h->mOptions, 1);
    s->ReadU32((u32*)&h->mPoints);
    StreamReadRaw(s, h->mGodFlags, 0xA);
}

void GodStateHandler::SetFlag(s16 i) {
    if ((u32)i >= 5) {
        HANG();
    }
    (&mOptions)[(u32)i >> 3] |= 1 << (i & 7);
}

void GodStateHandler::ClearFlag(s16 i) {
    if ((u32)i >= 5) {
        HANG();
    }
    (&mOptions)[(u32)i >> 3] &= ~(1 << (i & 7));
}

bool GodStateHandler::HasFlag(s16 i) {
    if ((u32)i >= 5) {
        HANG();
    }
    return ((1 << (i & 7)) & (&mOptions)[(u32)i >> 3]) != 0;
}

void GodStateHandler::SaveNow() {
    if (HostA0280()) {
        StartSave(OnAutoSaved);
        return;
    }
    GodShowMessage((GodState*)mState, gMsgCantSaveNow);
}

int GodStateHandler::AddPoints(int n) {
    mPoints += n;
    if (mPoints > 100000) {
        mPoints = 100000;
    } else if (mPoints < 0) {
        mPoints = 0;
    }
    return mPoints;
}

void* GodState::operator new(u32 size, GodStateHandler* handler) {
    if (size > 200) {
        HANG();
    }
    u8* buf = handler->mBuffers[0];
    if ((u8*)handler->mState == buf) {
        return handler->mBuffers[1];
    }
    return buf;
}

// Whether the detail screen shows the zone a net object is in.
bool GodStateHandler::IsDetailOf(u16 id) {
    if (mState == 0) {
        return 0;
    }
    if (((GodState*)mState)->GetId() != 3) {
        return 0;
    }
    u8* obj = (u8*)ObjArrayFindById(gNetObjects, id);
    if (obj == 0) {
        return 0;
    }
    GodStateDetailView* s = (GodStateDetailView*)Find(3);
    if (s == 0) {
        return 0;
    }
    GodZone* zone = s->Zone();
    if (zone == 0) {
        return 0;
    }
    GodZone* at = *(GodZone**)(obj + 0x110);
    if (at == 0) {
        return 0;
    }
    return zone->mMap == at->mMap;
}

void GodStateHandler::CreatureCall0(int a, int b, u16 id) {
    if (IsDetailOf(id)) {
        GodCreature* c = FindCreaturePanel(id);
        if (c != 0) {
            c->Say((const void*)a, b);
        }
    }
}

void GodStateHandler::CreatureCall1(int a, u16 id) {
    if (IsDetailOf(id)) {
        GodCreature* c = FindCreaturePanel(id);
        if (c != 0) {
            c->SetIcons((const u16*)a);
        }
    }
}

void GodStateHandler::CreatureCall2(u16 id) {
    if (IsDetailOf(id)) {
        GodCreature* c = FindCreaturePanel(id);
        if (c != 0) {
            c->Balloon8FC8();
        }
    }
}

void GodStateHandler::CreatureCall3(int a, int b, int c2, u16 id) {
    if (IsDetailOf(id)) {
        GodCreature* c = FindCreaturePanel(id);
        if (c != 0) {
            c->Show((const void*)a, b, c2);
        }
    }
}

void GodStateHandler::CreatureCall4(u16 id) {
    if (IsDetailOf(id)) {
        GodCreature* c = FindCreaturePanel(id);
        if (c != 0) {
            c->Open();
        }
    }
}

void GodStateHandler::CreatureCall5(u16 id) {
    if (IsDetailOf(id)) {
        GodCreature* c = FindCreaturePanel(id);
        if (c != 0) {
            c->Balloon923C();
        }
    }
}

void GodStateHandler::CreatureCall6(u16 id) {
    if (IsDetailOf(id)) {
        GodCreature* c = FindCreaturePanel(id);
        if (c != 0) {
            c->Balloon9270();
        }
    }
}

void GodStateHandler::CreatureCall7(u16 id) {
    if (IsDetailOf(id)) {
        GodCreature* c = FindCreaturePanel(id);
        if (c != 0) {
            c->Balloon93F4();
        }
    }
}

void GodStateHandler::Remove(u16 id) {
    if (IsDetailOf(id)) {
        GodCreature* c = FindCreaturePanel(id);
        if (c != 0) {
            c->Close();
        }
    }
}

void GodStateHandler::CreatureCall9(u16 id) {
    if (IsDetailOf(id)) {
        GodCreature* c = FindCreaturePanel(id);
        if (c != 0) {
            c->ClearTimer();
        }
    }
}

void GodStateHandler::CreatureCall10(u16 id) {
    if (IsDetailOf(id)) {
        GodCreature* c = FindCreaturePanel(id);
        if (c != 0) {
            c->Clear();
        }
    }
}

void TState<GodSystem>::Update(GodSystem* owner) {
}
