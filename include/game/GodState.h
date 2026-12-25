#ifndef GAME_GODSTATE_H
#define GAME_GODSTATE_H

#include "types.h"
#include "game/TState.h"
#include "game/TStateHandler.h"
#include "game/common.h"
#include "game/CCreature.h"
#include "game/ZonePools.h"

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

struct GodZone;
class GodCreature;
class GodSystem; // the owner type of the screens (the handler passes itself)


// The god system's screen machine (gActingList; TState_GodSystem.cpp emits
// its vtable and implicit destructor).
class GodStateHandler : public TStateHandler<GodSystem, 200> {
public:
    GodStateHandler() {
        int i = 10;
        while (i-- > 0) {
            mGodFlags[i] = 0;
        }
        mOptions = 0;
    }

    void ToWorldView();
    void Shutdown();
    u8 TickShutdown();
    void Draw();
    void AddZone(class SZone* zone);
    void RemoveZone(class SZone* zone);
    void Forward0(class SCreature* player); // a player joined (placeholder)
    void Forward1(class SCreature* player); // a player left (placeholder)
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
    s8 AnyEventZone();
    void StartRestart();
    void ClearAutoSave();
    void AutoSave();
    void SetFlag(s16 i);
    void ClearFlag(s16 i);
    bool HasFlag(s16 i);
    void SaveNow();
    int AddPoints(int n);
    bool IsDetailOf(u16 id);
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
    /* 0x1BC */ int mMenuStack;
};
// The god system. The handler is its first member: the original's implicit
// destructor tests for null once for each of the two.
class GodSystem {
public:
    /* 0x000 */ GodStateHandler mHandler;
};
extern GodSystem gActingList; // lbl_4_bss_59AB0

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
    virtual void SetCursor(ScreenPos* pos) = 0;
    virtual int GetId();                   // fn_4_96000
    virtual void ShowLabel(const char* text, ScreenPos at); // fn_4_993A8 (placeholder)
    virtual void Cancel() {}               // fn_4_9A018

    void Tick(); // fn_4_98EB8
    // Fades the screen out, then calls done (fn_4_992F8).
    void FadeOut(void (*done)(int a, int b, void* data));
    u8 TickFade();                 // while fading
    void OnPlayerJoined(class SCreature* player);
    void OnPlayerLeft(class SCreature* player);
    void MenusOn2();
    void MenusOff3();
    void MenusOn4();
    void MenusOff5();
    void MenusOn6();
    void MenusOff7();
    int GameMenuMode();            // 0: none, 1-3: MenuGodGame's mode
    int MenuKind();                // 0: none, 1: the god menu, 2: the start countdown
    void OpenMenuIfIdle(GodSystem* owner);
    void OpenMenu();
    void CloseMenus();
    void ShowHint(const char* text);
    void HideHint();
    void OpenCommandMenu();
    void OnCommandMenuClosed();
    void HandleShortcuts();
    void OpenCountdownMenu();

    /* 0x04 */ Frame* mFrame;   // the picked thing's name (FrameGodNameText)
    /* 0x08 */ class FrameText* mMessage;
    /* 0x0C */ class FrameText* mHint;
    /* 0x10 */ Frame* mPanel;
    /* 0x14 */ s16 mMessageTimer;         // frames the message stays
    /* 0x16 */ u8 unk16[0x18 - 0x16];
    /* 0x18 */ class GodPanel* mPicked;
    /* 0x1C */ s8 mNext;        // the fade's frames left (placeholder name)
    /* 0x20 */ void (*mFadeDone)(int a, int b, void* data);
    /* 0x24 */ s8 mMenusOn;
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
    virtual void SetCursor(ScreenPos* pos); // fn_4_9A300
    virtual int GetId();                   // fn_4_9A318
};

// A dungeon's map (GodStateDungeonView.cpp).
class GodStateDungeonView : public GodState {
public:
    GodStateDungeonView() {}

    virtual void Enter(GodSystem* owner);  // fn_4_9A414
    virtual void Exit(GodSystem* owner);   // fn_4_9A5C0
    virtual void GetCursor(ScreenPos* out);      // fn_4_9A624
    virtual void SetCursor(ScreenPos* pos); // fn_4_9A63C
    virtual int GetId();                   // fn_4_9A654
    virtual void Cancel();                 // fn_4_9A4C8
};

// Something the god view shows on a map (GodPanel.cpp; its memory is a
// CellArray, lbl_4_bss_59E88).
class GodPanel {
public:
    /* 0x0 */ s8 mBlink; // drawn highlighted this frame
    u8 unk1[3];
    /* 0x4 */ // vtable (data members are declared first)

    GodPanel();          // fn_4_96F48
    virtual ~GodPanel(); // fn_4_96F58
    virtual const char* Label() = 0;                 // its name, or 0
    virtual u8 HitTest(ScreenPos* at) = 0;
    virtual void Draw() = 0;
    virtual void DrawBalloon();                      // fn_4_97024: nothing
    virtual void GetPos(ScreenPos* out) = 0; // where it is on the map

    static void* operator new(u32 size); // fn_4_96FA0
    static void operator delete(void* p); // fn_4_96FCC
};

// A world map area's or dungeon's record (0x30 bytes).
struct GodAreaInfo {
    /* 0x00 */ s16 mX; // on the world map (0, 0: not shown)
    /* 0x02 */ s16 mY;
    /* 0x04 */ s16 mKind; // the marker (2: a town, placeholder)
    /* 0x06 */ s16 mZone; // -1: none
    /* 0x08 */ s16 mLinks[5]; // the tiles it has lines to
    /* 0x12 */ char mName[0x1E];
};

// The god view's map records (GodMapRecords; placeholder names).
void GodMapBounds(int map, ScreenPos* min, ScreenPos* max, ScreenPos* size);
u32 GodMapValue(int map);            // 0xFFFFFFFF for no map
s16 GodMapKind(int map);             // its area tile's marker kind (4: none)
const GodAreaInfo* GodMapArea(int map);

// An area's or a dungeon's mark on the world map (GodAreaTile.cpp).
class GodAreaTile : public GodPanel {
public:
    GodAreaTile(int area);     // fn_4_978F4
    GodAreaTile(u32 dungeon);  // fn_4_9795C (placeholder overload)
    virtual ~GodAreaTile();
    virtual const char* Label();
    virtual u8 HitTest(ScreenPos* at);
    virtual void Draw();
    virtual void GetPos(ScreenPos* out);

    int GetZone(); // the callers take an int

    /* 0x08 */ const GodAreaInfo* mInfo;
    /* 0x0C */ s16 mTile;
    /* 0x0E */ s8 mIsArea;
};

// A line between two area tiles on the world map (GodLine.cpp, from the
// cells of GodLineManager.cpp).
struct GodLine {
    GodLine(GodAreaTile* from, GodAreaTile* to) : mFrom(from), mTo(to) {}
    static void* operator new(u32 size);
    static void operator delete(void* p);

    void Draw();
    bool Links(GodAreaTile* a, GodAreaTile* b); // in either direction
    bool Touches(GodAreaTile* tile);

    /* 0x0 */ GodAreaTile* mFrom;
    /* 0x4 */ GodAreaTile* mTo;
};
extern TCellArray<GodLine> gGodLines;
void GodLinesInit();
void GodLinesRelease();
void AddLine(GodAreaTile* from, GodAreaTile* to);
void DrawLines();
GodLine* FindLine(GodAreaTile* a, GodAreaTile* b);

// The panels (GodPanelManager, "GodPanelManager"): their cells and the draw
// list, front first.
extern TCellArray<GodPanel> gGodPanels;
extern GodPanel* gGodDrawList[0x4C];
void GodPanelsInit();
void GodPanelsRelease();
GodAreaTile* ShowZoneTile(GodZone* zone);
GodAreaTile* ShowMapTile(int map);
GodAreaTile* ShowTile(int tile);
GodAreaTile* ShowDungeonTile(u32 dungeon);
GodCreature* ShowCreature(class SCreature* c);
GodAreaTile* FindTile(int tile);
GodAreaTile* FindZoneTile(GodZone* zone);
GodAreaTile* FindMapTile(int map);
GodCreature* FindCreaturePanel(u16 id);
GodPanel* PanelAt(ScreenPos* at);
void UpdatePanels();
void GodPanels97FC4(class SZone* zone); // a zone came up (nothing)
void DrawPanels();
void AddLines(GodAreaTile* tile);  // to its linked tiles
void RemoveLines(GodAreaTile* tile);
void ShowPanel(GodPanel* p); // to the front
void HidePanel(GodPanel* p);

// A creature's speech balloon on the god view.
class GodBalloon : public Balloon {
public:
    GodBalloon() {}
};

// A creature as the god view shows it (GodCreature.cpp): its balloon and a
// position that follows the creature.
class GodCreature : public GodPanel {
public:
    GodCreature(class SCreature* creature); // fn_4_9710C
    virtual ~GodCreature();
    virtual const char* Label();
    virtual u8 HitTest(ScreenPos* at);
    virtual void Draw();
    virtual void DrawBalloon();
    virtual void GetPos(ScreenPos* out);

    u16 GetId();
    void Update();
    void Say(const void* msg, int unused);
    void SetIcons(const u16* ids); // 0xFFFF: a line break (placeholder)
    void Balloon8FC8();
    void Show(const void* msg, int a, int b);
    void Open();
    void Balloon923C();
    void Balloon9270();
    void Balloon93F4();
    void ClearTimer();
    void Close();
    void Clear();

    /* 0x008 */ GodBalloon mBalloon;
    /* 0x1AC */ class SCreature* mCreature;
    /* 0x1B0 */ Vec2 mPos;
    /* 0x1B8 */ Vec2 mDelta; // the last step
    /* 0x1C0 */ u16 mId;
};

// A server zone as the god system reads it (SZone; only these fields).
struct GodZone {
    u8 unk0[0x104];
    /* 0x104 */ int mMap;
    u8 unk108[0x510 - 0x108];
    /* 0x510 */ int mState; // 3: active
    u8 unk514[0x524 - 0x514];
    /* 0x524 */ int mEventOn; // an event goes on
};

// A zone's detail screen (GodStateDetailView.cpp; id 3).
class GodStateDetailView : public GodState {
public:
    virtual void Update(GodSystem* owner);
    virtual void Enter(GodSystem* owner);
    virtual void Exit(GodSystem* owner);
    virtual void UpdateTexts();
    virtual void GetCursor(ScreenPos* out);
    virtual void SetCursor(ScreenPos* pos);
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
    void SetTarget(ScreenPos* pos, int value);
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
