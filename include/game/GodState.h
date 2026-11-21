#ifndef GAME_GODSTATE_H
#define GAME_GODSTATE_H

#include "types.h"
#include "game/TState.h"
#include "game/TStateHandler.h"

// The god system (server only): the god's view of the world, a state
// machine over GodState screens (the world map, a dungeon, a zone's detail
// view, ...). gActingList is the one instance. Placeholder names; the
// GodState base is the dtk "MenuRing" unit (0x98D44-0x9A144, its vtable
// lbl_4_data_110BC), TState<GodSystem>'s empty virtuals are TState_GodSystem's.

class Frame;
struct PlayerPad;

struct ScreenPos {
    s16 x, y;
};

class GodSystem; // the owner type of the screens (the handler passes itself)

// The god system's screen machine (gActingList; GodStateHandler.cpp has
// its vtable and destructor).
class GodStateHandler : public TStateHandler<GodSystem, 200> {
public:
    GodStateHandler() {
        for (int i = 9; i >= 0; i--) {
            mGodFlags[i] = 0;
        }
        mOptions = 0;
    }
    virtual ~GodStateHandler(); // GodStateHandler.cpp

    void ToWorldView();
    void Shutdown();
    u8 TickShutdown();
    void Draw();
    void AddZone(class SZone* zone);
    void RemoveZone(class SZone* zone);
    void Forward0();
    void Forward1();
    void Forward2();
    void Forward3();
    void Forward4();
    void Forward5();
    void Forward6();
    void Forward7();
    void GetCursor(ScreenPos* out);
    void GetScreenCursor(ScreenPos* out);
    class GodZone* CurrentZone();
    class SCreature* CurrentPicked(); // the detail screen's picked creature
    void StartShutdown();
    void CancelShutdown();
    void ResetShutdown();
    u8 AnyEventZone();
    void StartRestart();
    void ClearAutoSave();
    void AutoSave();
    void SetFlag(s16 i);
    void ClearFlag(s16 i);
    bool HasFlag(s16 i);
    void SaveNow();
    int AddPoints(int n);
    u8 IsDetailOf(u16 id);
    class GodState* Find(int id); // fn_4_98BF4
    void CreatureCall0(int a, int b, u16 id);
    void CreatureCall1(int a, u16 id);
    void CreatureCall2(u16 id);
    void CreatureCall3(int a, int b, int c, u16 id);
    void CreatureCall4(u16 id);
    void CreatureCall5(u16 id);
    void CreatureCall6(u16 id);
    void CreatureCall7(u16 id);
    void Remove(u16 id);
    void CreatureCall9(u16 id);
    void CreatureCall10(u16 id);

    /* 0x19C */ u8 mGodFlags[10];  // 0x4C bits
    /* 0x1A6 */ s8 mOptions;       // 5 bits
    /* 0x1A8 */ s16 mCountdown;    // frames to the shutdown
    /* 0x1AA */ s16 mDelay;
    /* 0x1AC */ u8 mSaveAtEnd;
    /* 0x1B0 */ int mPhase;
    /* 0x1B4 */ int mAutoSave;     // frames to the next autosave (-1: off)
    /* 0x1B8 */ int mPoints;       // 0..100000
    /* 0x1BC */ int m1BC;
};
extern GodStateHandler gActingList; // lbl_4_bss_59AB0

// A screen of the god system.
class GodState : public TState<GodSystem> {
public:
    // A screen's memory in the handler's free buffer (fn_4_9668C).
    static void* operator new(u32 size, GodStateHandler* handler);

    GodState() {}

    virtual void Update(GodSystem* owner); // fn_4_98FE0
    virtual void Enter(GodSystem* owner);  // fn_4_98D44
    virtual void Exit(GodSystem* owner);   // fn_4_98E14
    virtual void OnZoneAdded(class SZone* zone);   // fn_4_99470
    virtual void OnZoneRemoved(class SZone* zone); // fn_4_99494
    virtual void UpdateTexts();            // fn_4_992D4
    virtual void GetCursor(ScreenPos* out) = 0;
    virtual void SetCursor(const ScreenPos* pos) = 0;
    virtual int GetId();                   // fn_4_96000
    virtual void ShowLabel(void* obj, ScreenPos at); // fn_4_993A8 (placeholder)
    virtual void Cancel();                 // fn_4_9A018

    void Tick(); // fn_4_98EB8
    // Fades the screen out, then calls done (fn_4_992F8).
    void FadeOut(void (*done)(int a, int b, void* data));

    /* 0x04 */ Frame* mFrame;
    /* 0x08 */ u8 unk8[0x14 - 8];
    /* 0x14 */ s16 m14;
    /* 0x16 */ u8 unk16[0x1C - 0x16];
    /* 0x1C */ u8 mNext; // what Cancel leads to
    /* 0x1D */ u8 unk1D[0x28 - 0x1D];
};

// The world map (GodStateWorldView.cpp).
class GodStateWorldView : public GodState {
public:
    GodStateWorldView() {}

    virtual void Enter(GodSystem* owner);  // fn_4_9A144
    virtual void Exit(GodSystem* owner);   // fn_4_9A230
    virtual void OnZoneAdded(class SZone* zone);   // fn_4_9A278
    virtual void OnZoneRemoved(class SZone* zone); // fn_4_9A2C8
    virtual void GetCursor(ScreenPos* out);      // fn_4_9A2E8
    virtual void SetCursor(const ScreenPos* pos); // fn_4_9A300
    virtual int GetId();                   // fn_4_9A318
};

// A dungeon's map (GodStateDungeonView.cpp).
class GodStateDungeonView : public GodState {
public:
    GodStateDungeonView() {}

    virtual void Enter(GodSystem* owner);  // fn_4_9A414
    virtual void Exit(GodSystem* owner);   // fn_4_9A5C0
    virtual void GetCursor(ScreenPos* out);      // fn_4_9A624
    virtual void SetCursor(const ScreenPos* pos); // fn_4_9A63C
    virtual int GetId();                   // fn_4_9A654
    virtual void Cancel();                 // fn_4_9A4C8
};

// A creature as the god view keeps it (GodCreature.cpp).
class GodCreature {
public:
    /* 0x000 */ u16 mId;
    u8 unk2[2];
    /* 0x004 */ // vtable (data members are declared first)
    virtual void V08(int a);
    virtual void* Label();

    u8 unk8[0x1AC - 8];
    /* 0x1AC */ int m1AC;
    /* 0x1B0 */ f32 mX;
    /* 0x1B4 */ f32 mY;
    /* 0x1B8 */ f32 mDX;
    /* 0x1BC */ f32 mDY;
};

// A server zone as the god system reads it (SZone; only these fields).
struct GodZone {
    u8 unk0[0x104];
    /* 0x104 */ int mMap;
    u8 unk108[0x510 - 0x108];
    /* 0x510 */ int mState; // 3: active
    u8 unk514[0x524 - 0x514];
    /* 0x524 */ int m524; // an event goes on
};

// A zone's detail screen (GodStateDetailView.cpp; id 3).
class GodStateDetailView : public GodState {
public:
    virtual void Update(GodSystem* owner);
    virtual void Enter(GodSystem* owner);
    virtual void Exit(GodSystem* owner);
    virtual void UpdateTexts();
    virtual void GetCursor(ScreenPos* out);
    virtual void SetCursor(const ScreenPos* pos);
    virtual int GetId();
    virtual void Cancel();

    void Start();
    void Frame1(GodSystem* owner);
    u8 Scroll(GodSystem* owner, PlayerPad* pad);
    void UpdateMarks(u16* marks);
    GodZone* Zone();
    int PickedValue();
    u8 SetZone(int zone);
    void FocusOn(u16* id);
    void SetTarget(const ScreenPos* pos, int value);
    void PickNext(u8 sound);

    /* 0x28 */ int mPhase; // 0: loading, 1: waiting, 2: shown
    /* 0x2C */ int mZone;
    /* 0x30 */ GodCreature* mPicked;
    /* 0x34 */ u16 mPickedId;
    /* 0x36 */ u16 mMarks[0x41];
    /* 0xB8 */ Frame* mCountText;
    /* 0xBC */ Frame* mWarnText;
    /* 0xC0 */ u16* mFocus;
    /* 0xC4 */ u8 mC4;
    /* 0xC5 */ s8 mFollowing;
};

#endif
