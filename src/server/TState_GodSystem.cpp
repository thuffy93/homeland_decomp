// The god system's screen machine (server TState_GodSystem; gActingList,
// a GodStateHandler): the world, dungeon and detail screens it switches
// between, the countdown to the world's shutdown (announced every few
// hundred frames, then a save), the autosave, the god's flags and points
// (saved with the world), and the calls it forwards to the current screen
// and to the detail screen's creatures. TState<GodSystem>'s base virtuals
// are here. Names are placeholders.
// NONMATCHING: AddZone/RemoveZone/Remove keep StateS.h's SActingList names
// in symbols.txt for now; TickShutdown/StartShutdown/StartRestart (86-91%):
// register allocation; .data: this unit also emits TStateHandler<GodSystem,
// 200>'s weak RTTI and vtable (the original's are only in GodStateHandler).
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

// A map's info (fn_4_96E40).
struct GodMapInfo {
    u8 unk0[0x12];
    char mName[1];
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

GodStateHandler gActingList;

extern "C" {
int fn_80015538(int a);
void fn_8000C980(void* a, int b);
void fn_4_9D40C(void* a);
u8 fn_4_6D3A8(int a);
void fn_4_6D424(void);
void fn_8001B56C(int value, char* out);
int sprintf(char* out, const char* fmt, ...);
void fn_4_139B0(const char* text, int a, int b, int c);
void fn_4_EB2E8(void* clients);
u8 fn_4_132E8(void);
void fn_80029D50(int screen);
u8 fn_4_14688(void);
void fn_4_6564C(int a, int b);
GodMapInfo* fn_4_96E40(int map);
void fn_8001878C(mpsStream* s, void* data, u32 size);
void* fn_8001983C(void* objects, u16 id);
void fn_8000586C(int a, int b);
GodCreature* fn_4_980C8(u16 id);
void fn_4_97540(GodCreature* c, int a, int b);
void fn_4_97588(GodCreature* c, int a);
void fn_4_975F0(GodCreature* c);
void fn_4_97614(GodCreature* c, int a, int b, int c2);
void fn_4_9765C(GodCreature* c);
void fn_4_976AC(GodCreature* c);
void fn_4_976D0(GodCreature* c);
void fn_4_976F4(GodCreature* c);
void fn_4_97724(GodCreature* c);
void fn_4_97718(GodCreature* c);
void fn_4_97764(GodCreature* c);
void fn_4_99830(GodState* s);
void fn_4_99890(GodState* s, const char* text); // shows a message
void fn_4_99498(GodState* s);
void fn_4_994E4(GodState* s);
void fn_4_99530(GodState* s);
void fn_4_99564(GodState* s);
void fn_4_99598(GodState* s);
void fn_4_995CC(GodState* s);
void fn_4_99600(GodState* s);
void fn_4_99634(GodState* s);
void fn_4_956A4(GodStateHandler* h);
void fn_4_95890(void);
void fn_4_96490(GodStateHandler* h, mpsStream* s);
void fn_4_964F0(GodStateHandler* h, mpsStream* s);
}
void HostAddressAll();
void CloseWhisper(); // unk_09E528
int HostSay(const char* text, bool a, int b);
void HostA0390(int a);
void StartSave(void (*done)(int result));
void GodCursorScreenPos(ScreenPos* out);

extern void* lbl_804D6FB8;
extern int lbl_804D7984;
extern u8 lbl_4_bss_61884[];
extern GodAnnouncer* lbl_4_bss_55854;
extern const char lbl_8017CCB0[];
extern u8 gClientsActive[];
extern const char* lbl_804D96A8;
extern u8 gNetObjects[];
extern const int lbl_4_rodata_266A0[]; // each map's world (0x4D: none)
extern const char lbl_4_rodata_2632C[];
extern const char* const lbl_4_rodata_2636C; // (unk_094DC4's texts)
extern const char* const lbl_4_rodata_26370;
extern CellArray sZones;

void fn_4_956A4(GodStateHandler* h) {
    gActingList.m1BC = fn_80015538(0);
    for (int i = 9; i >= 0; i--) {
        h->mGodFlags[i] = 0;
    }
    h->mOptions = 0;
    h->mPoints = 0;
    h->mOwner = (GodSystem*)&gActingList;
    h->mState = 0;
}

// Opens the world map.
void GodStateHandler::ToWorldView() {
    Change(new (&gActingList) GodStateWorldView);
    mCountdown = 0;
    mDelay = 0;
    mPhase = 0;
    mSaveAtEnd = 0;
    mAutoSave = 0x4650;
    fn_8000C980(lbl_804D6FB8, 0);
}

void TState<GodSystem>::Enter(GodSystem* owner) {
}

void TState<GodSystem>::Exit(GodSystem* owner) {
}

void GodStateHandler::Shutdown() {
    if (mState != 0) {
        mState->Exit((GodSystem*)&gActingList);
    }
    if (mState != 0) {
        mState->Exit(mOwner);
    }
    mState = 0;
    CloseWhisper();
}

// A frame of the god system (a task).
void fn_4_95890(void) {
    fn_4_9D40C(lbl_4_bss_61884);
    if (lbl_804D7984 == 0 && !gActingList.TickShutdown()) {
        gActingList.AutoSave();
        if (gActingList.mState != 0) {
            gActingList.mState->Update(0);
        }
    }
}

static void OnShutdownSaved(int result);
static void OnShutdownFaded(int a, int b, void* data);

// The shutdown countdown (true: the screens stop).
u8 GodStateHandler::TickShutdown() {
    switch (mPhase) {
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
            if (fn_4_6D3A8(0x176)) {
                lbl_4_bss_55854->Countdown(seconds);
                fn_4_6D424();
            }
            char num[0x64];
            char text[0x64];
            fn_8001B56C(seconds, num);
            sprintf(text, "\x82\xa0\x82\xc6 %s\x82\xd1\x82\xe5\x82\xa4\x82\xc5 \x82\xbf\x82\xe3\x82\xa4\x82\xbe\x82\xf1\x82\xb5\x82\xdc\x82\xb7\x81\x42", num, lbl_8017CCB0);
            fn_4_139B0(text, 0, 0, 1);
            break;
        }
        }
        if (mCountdown > 0) {
            mCountdown--;
            if (mCountdown == 0) {
                fn_4_EB2E8(gClientsActive);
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
        if (fn_4_132E8()) {
            StartSave(OnShutdownSaved);
            mPhase = 5;
        }
        return 1;
    case 5:
        return 1;
    case 6:
        fn_80029D50(0x21C);
        mPhase = 7;
        mDelay = 0x1E;
        return 1;
    case 7:
        mDelay--;
        if (mDelay == 0) {
            ((GodState*)gActingList.mState)->FadeOut(OnShutdownFaded);
            mPhase = 8;
        }
        return 1;
    case 8:
        return 0;
    }
    return 0;
}

void GodStateHandler::Draw() {
    if (gActingList.mState != 0) {
        ((GodState*)gActingList.mState)->UpdateTexts();
    }
}

// A zone of the server starts: the god learns of its world (a message the
// first time), and the screen hears of it; the event zones open the detail
// screen.
void GodStateHandler::AddZone(SZone* zone) {
    GodZone* z = (GodZone*)zone;
    int map = z->mMap;
    u32 world = lbl_4_rodata_266A0[map];
    if (world != 0x4D) {
        if (world >= 0x4C) {
            HANG();
        }
        u8* byte = &mGodFlags[world >> 3];
        int bit = 1 << (world & 7);
        if (!(*byte & bit)) {
            int m = z->mMap;
            GodMapInfo* info = fn_4_96E40(map);
            if (m != 0x13 && m != 0xBF && info->mName[0] != 0) {
                char text[0x64];
                sprintf(text, lbl_4_rodata_2632C, info->mName);
                fn_4_139B0(text, 0, 0, 1);
            }
        }
        if (world >= 0x4C) {
            HANG();
        }
        *byte |= bit;
    }
    if (mState != 0) {
        ((GodState*)mState)->OnZoneAdded(zone);
        int m = z->mMap;
        if (m == 0x104 || m == 0x105) {
            GodStateDetailView* s = new (&gActingList) GodStateDetailView;
            if (s != 0 && s->SetZone(z->mMap)) {
                gActingList.Change(s);
            }
        }
    }
}

void GodStateHandler::RemoveZone(SZone* zone) {
    if (mState != 0) {
        ((GodState*)mState)->OnZoneRemoved(zone);
    }
}

void GodStateHandler::Forward0() {
    if (mState != 0) {
        fn_4_99498((GodState*)mState);
    }
}

void GodStateHandler::Forward1() {
    if (mState != 0) {
        fn_4_994E4((GodState*)mState);
    }
}

void GodStateHandler::Forward2() {
    if (mState != 0) {
        fn_4_99530((GodState*)mState);
    }
}

void GodStateHandler::Forward3() {
    if (mState != 0) {
        fn_4_99564((GodState*)mState);
    }
}

void GodStateHandler::Forward4() {
    if (mState != 0) {
        fn_4_99598((GodState*)mState);
    }
}

void GodStateHandler::Forward5() {
    if (mState != 0) {
        fn_4_995CC((GodState*)mState);
    }
}

void GodStateHandler::Forward6() {
    if (mState != 0) {
        fn_4_99600((GodState*)mState);
    }
}

void GodStateHandler::Forward7() {
    if (mState != 0) {
        fn_4_99634((GodState*)mState);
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
        fn_4_99890((GodState*)mState, lbl_4_rodata_26370);
        return;
    }
    mPhase = 1;
    mSaveAtEnd = 1;
    HostA0390(4);
    if (fn_4_14688()) {
        mCountdown = 0x708;
    } else {
        mCountdown = 0x96;
    }
    mAutoSave = -1;
    if (((GodState*)gActingList.mState)->GetId() != 1) {
        gActingList.Change(new (&gActingList) GodStateWorldView);
    }
}

void GodStateHandler::CancelShutdown() {
    if (mPhase == 1) {
        mPhase = 0;
        mCountdown = 0;
        HostAddressAll();
        if (fn_4_6D3A8(0x177)) {
            fn_4_6D424();
        }
        HostSay(lbl_804D96A8, 1, 0);
    }
}

void GodStateHandler::ResetShutdown() {
    mPhase = 0;
    mCountdown = 0;
}

// Whether a zone has an event going on.
u8 GodStateHandler::AnyEventZone() {
    for (CellArray::Iterator it = CellArray::Iterator(&sZones); !it.IsEnd(); it.Next()) {
        if (((GodZone*)it.Get())->m524 != 0) {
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
    fn_4_6564C(0x96, 0);
    if (((GodState*)gActingList.mState)->GetId() != 1) {
        gActingList.Change(new (&gActingList) GodStateWorldView);
    }
}

static void OnShutdownSaved(int result) {
    gActingList.mPhase = 6;
}

void GodStateHandler::ClearAutoSave() {
    mAutoSave = 0;
}

static void OnAutoSaved(int result);

void GodStateHandler::AutoSave() {
    if (mAutoSave > 0) {
        mAutoSave--;
    }
    if (mAutoSave == 0 && fn_4_132E8()) {
        fn_4_99830((GodState*)mState);
        StartSave(OnAutoSaved);
        mAutoSave = 0x4650;
    }
}

static void OnAutoSaved(int result) {
}

static void OnShutdownFaded(int a, int b, void* data) {
    fn_8000586C(0xB, 0);
}

void fn_4_96490(GodStateHandler* h, mpsStream* s) {
    s->WriteData(&h->mOptions, 1);
    s->WriteU32(h->mPoints);
    s->WriteData(h->mGodFlags, 0xA);
}

void fn_4_964F0(GodStateHandler* h, mpsStream* s) {
    fn_8001878C(s, &h->mOptions, 1);
    s->ReadU32((u32*)&h->mPoints);
    fn_8001878C(s, h->mGodFlags, 0xA);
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
    if (fn_4_132E8()) {
        StartSave(OnAutoSaved);
        return;
    }
    fn_4_99890((GodState*)mState, lbl_4_rodata_2636C);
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
u8 GodStateHandler::IsDetailOf(u16 id) {
    if (mState == 0) {
        return 0;
    }
    if (((GodState*)mState)->GetId() != 3) {
        return 0;
    }
    u8* obj = (u8*)fn_8001983C(gNetObjects, id);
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
        GodCreature* c = fn_4_980C8(id);
        if (c != 0) {
            fn_4_97540(c, a, b);
        }
    }
}

void GodStateHandler::CreatureCall1(int a, u16 id) {
    if (IsDetailOf(id)) {
        GodCreature* c = fn_4_980C8(id);
        if (c != 0) {
            fn_4_97588(c, a);
        }
    }
}

void GodStateHandler::CreatureCall2(u16 id) {
    if (IsDetailOf(id)) {
        GodCreature* c = fn_4_980C8(id);
        if (c != 0) {
            fn_4_975F0(c);
        }
    }
}

void GodStateHandler::CreatureCall3(int a, int b, int c2, u16 id) {
    if (IsDetailOf(id)) {
        GodCreature* c = fn_4_980C8(id);
        if (c != 0) {
            fn_4_97614(c, a, b, c2);
        }
    }
}

void GodStateHandler::CreatureCall4(u16 id) {
    if (IsDetailOf(id)) {
        GodCreature* c = fn_4_980C8(id);
        if (c != 0) {
            fn_4_9765C(c);
        }
    }
}

void GodStateHandler::CreatureCall5(u16 id) {
    if (IsDetailOf(id)) {
        GodCreature* c = fn_4_980C8(id);
        if (c != 0) {
            fn_4_976AC(c);
        }
    }
}

void GodStateHandler::CreatureCall6(u16 id) {
    if (IsDetailOf(id)) {
        GodCreature* c = fn_4_980C8(id);
        if (c != 0) {
            fn_4_976D0(c);
        }
    }
}

void GodStateHandler::CreatureCall7(u16 id) {
    if (IsDetailOf(id)) {
        GodCreature* c = fn_4_980C8(id);
        if (c != 0) {
            fn_4_976F4(c);
        }
    }
}

void GodStateHandler::Remove(u16 id) {
    if (IsDetailOf(id)) {
        GodCreature* c = fn_4_980C8(id);
        if (c != 0) {
            fn_4_97724(c);
        }
    }
}

void GodStateHandler::CreatureCall9(u16 id) {
    if (IsDetailOf(id)) {
        GodCreature* c = fn_4_980C8(id);
        if (c != 0) {
            fn_4_97718(c);
        }
    }
}

void GodStateHandler::CreatureCall10(u16 id) {
    if (IsDetailOf(id)) {
        GodCreature* c = fn_4_980C8(id);
        if (c != 0) {
            fn_4_97764(c);
        }
    }
}

void TState<GodSystem>::Update(GodSystem* owner) {
}
