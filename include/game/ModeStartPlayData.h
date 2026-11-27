#ifndef GAME_MODESTARTPLAYDATA_H
#define GAME_MODESTARTPLAYDATA_H

// start.rel's play-data modes: the select menu (mode 2,
// ModeStartSelectPlayData.cpp), loading a save file (mode 4,
// ModeStartLoadPlayData.cpp) and creating one (ModeStartCreatePlayData.cpp).
// Each runs a small step machine from Update. Names are placeholders.
#include "game/Mode.h"

typedef void (*CardCallback)(int result);

extern "C" {
extern char lbl_8017CCB0[0x20];             // the save file name (main.dol)
void fn_800062A4(CardCallback cb);          // loads the save file (main.dol)
void fn_80006EC4(CardCallback cb);          // (main.dol)
void fn_8000586C(int mode, int a);          // starts a main.dol scene
void fn_8000D6C4(const char* text, int priority, void* arg, void (*cb)(void* arg)); // shows a message
void fn_8000D984(int priority, u8 runCallback); // closes the message
void fn_8000C728(void* log, const char* text, int a); // adds a line to the message log
extern void* lbl_804D6FB8;                  // the message log
void fn_80009644();
void fn_8000A0E4();
}
void SetNextMode(Mode* mode);

class ModeStartSelectPlayData : public Mode {
public:
    ModeStartSelectPlayData() : Mode(2) {}
    virtual ~ModeStartSelectPlayData();
    virtual void Enter();
    virtual void Exit();
    virtual void Update();
    virtual void Draw();

    /* 0x410 */ u8 unk410[0x4D4 - 0x410];
};

class ModeStartLoadPlayData : public Mode {
public:
    ModeStartLoadPlayData();
    virtual ~ModeStartLoadPlayData() {}
    virtual void Enter();
    virtual void Exit();
    virtual void Update();
    virtual void Draw();

    void Load();
    void Read();
    void Done();
    void AskErase();
    void Erase();
    static void OnLoad(int result);
    static void OnRead(int result);
    static int OnAnswer(void* user, int choice);
    static void OnErase(int result);

    /* 0x410 */ int mStep;
};

#endif
