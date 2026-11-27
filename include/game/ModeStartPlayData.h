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

class FramePlayDataInfo;
class Menu;
class MenuFix;
class MenuSelectPlayData;
class mpsStream;
struct MemoryCardFile;

// One play data's summary.
struct PlayDataSlot {
    /* 0x0 */ int mHours;
    /* 0x4 */ int mMins;
    /* 0x8 */ int m8;
    /* 0xC */ u16 mC;
};

class ModeStartSelectPlayData : public Mode {
public:
    ModeStartSelectPlayData() : Mode(2) {}
    virtual ~ModeStartSelectPlayData() {}
    virtual void Enter();
    virtual void Exit();
    virtual void Update();
    virtual void Draw();

    void Reset();
    void Finish(int next);
    void Next();
    void CloseInfo();
    static void OnRestore(int result);
    static void OnFind(int result, MemoryCardFile* files, int count);
    static void OnLoad(int result, mpsStream* s);
    static int OnSelect(void* user, MenuSelectPlayData* menu, int sel);
    static int OnAskErase(void* user, int choice);
    static int OnNew(void* user, MenuSelectPlayData* menu, int sel);
    static int OnOptions(void* user, MenuSelectPlayData* menu, int sel);
    static int OnNetwork(void* user, MenuSelectPlayData* menu, int sel);
    static int OnCancel(void* user, MenuSelectPlayData* menu);
    static int OnCardMenu(void* user, MenuFix* menu, int sel);
    static int OnCardMenuCancel(void* user, MenuFix* menu);
    static void OnErase(int result);
    static void OnFormat(int result);
    static int OnOption(void* user, MenuFix* menu, int sel);
    static int OnOptionCancel(void* user, MenuFix* menu);
    static int OnConfirm(void* user, int choice);

    /* 0x410 */ int mStep;
    /* 0x414 */ int mNext;   // 0: load, 1: create, 2: network
    /* 0x418 */ int mCount;  // files on the card
    /* 0x41C */ int mSel;
    /* 0x420 */ int mPrevSel;
    /* 0x424 */ int mLoaded; // summaries read so far
    /* 0x428 */ u8 m428;
    /* 0x429 */ u8 m429;
    /* 0x42A */ s8 mCreate;
    /* 0x42C */ PlayDataSlot mSlots[10];
    /* 0x4CC */ Menu* mMenu;
    /* 0x4D0 */ FramePlayDataInfo* mInfo;
};

class ModeStartCreatePlayData : public Mode {
public:
    ModeStartCreatePlayData(u8 save);
    virtual ~ModeStartCreatePlayData();
    virtual void Enter();
    virtual void Exit();
    virtual void Update();
    virtual void Draw();

    /* 0x410 */ u8 unk410[0x4DC - 0x410];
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
