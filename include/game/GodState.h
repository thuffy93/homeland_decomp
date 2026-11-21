#ifndef GAME_GODSTATE_H
#define GAME_GODSTATE_H

#include "types.h"
#include "game/TState.h"

// The god system (server only): the god's view of the world, a state
// machine over GodState screens (the world map, a dungeon, a zone's detail
// view, ...). gActingList is the one instance. Placeholder names; the
// GodState base is the dtk "MenuRing" unit (0x98D44-0x9A144, its vtable
// lbl_4_data_110BC), TState<GodSystem>'s empty virtuals are TState_GodSystem's.

class GodSystem;
class Frame;

struct ScreenPos {
    s16 x, y;
};

class GodSystem {
public:
    // The current screen changes: the old one exits, the new one enters.
    void Change(TState<GodSystem>* state) {
        if (state && mCurrent == state) {
            while (true) {
            }
        }
        if (mCurrent) {
            mCurrent->Exit(mOwner);
        }
        mCurrent = state;
        if (mCurrent) {
            mCurrent->Enter(mOwner);
        }
    }

    /* 0x00 */ TState<GodSystem>* mCurrent;
    /* 0x04 */ GodSystem* mOwner;
    /* 0x08 */ u8 unk8[0x1C0 - 8];
};
extern GodSystem gActingList; // lbl_4_bss_59AB0

extern "C" void* fn_4_9668C(u32 size, GodSystem* system); // a screen's memory in the system's buffer

// A screen of the god system.
class GodState : public TState<GodSystem> {
public:
    static void* operator new(u32 size, GodSystem* system) {
        return fn_4_9668C(size, system);
    }

    GodState() {}

    virtual void Update(GodSystem* owner); // fn_4_98FE0
    virtual void Enter(GodSystem* owner);  // fn_4_98D44
    virtual void Exit(GodSystem* owner);   // fn_4_98E14
    virtual void V14();                    // fn_4_99470
    virtual void V18();                    // fn_4_99494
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
    /* 0x08 */ u8 unk8[0x1C - 8];
    /* 0x1C */ u8 mNext; // what Cancel leads to
    /* 0x1D */ u8 unk1D[0x28 - 0x1D];
};

// The world map (GodStateWorldView.cpp).
class GodStateWorldView : public GodState {
public:
    GodStateWorldView() {}

    virtual void Enter(GodSystem* owner);  // fn_4_9A144
    virtual void Exit(GodSystem* owner);   // fn_4_9A230
    virtual void V14();                    // fn_4_9A278
    virtual void V18();                    // fn_4_9A2C8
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

#endif
