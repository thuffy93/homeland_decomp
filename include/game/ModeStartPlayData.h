#ifndef GAME_MODESTARTPLAYDATA_H
#define GAME_MODESTARTPLAYDATA_H

// start.rel's play-data modes: the select menu (mode 2,
// ModeStartSelectPlayData.cpp), loading a save file (mode 4,
// ModeStartLoadPlayData.cpp) and creating one (ModeStartCreatePlayData.cpp).
// Each runs a small step machine from Update. Names are placeholders.
#include "game/Mode.h"
#include "game/PackDiscLoader.h"
#include "game/main/Pad.h"

typedef void (*CardCallback)(int result);

extern "C" {
extern char gSaveFileName[0x20];             // the save file name
void LoadSystemSave(CardCallback cb);          // loads the save file (main.dol)
void LoadCardNetConfig(CardCallback cb);          // (main.dol)
void SetNextScene(int mode, int a);          // starts a main.dol scene
void ShowMessageBox(const char* text, int priority, void* arg, void (*cb)(void* arg)); // shows a message
void CloseMessageBox(int priority, u8 runCallback); // closes the message
void ShowSystemMessage(void* log, const char* text, int a); // adds a line to the message log
extern void* gSystemMessageFrame;                  // the message log
void DeleteAllMenus();
void DeleteUserFrames();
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
    /* 0x8 */ int mNotFirstPlay;
    /* 0xC */ u16 mPlayerKind;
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
    /* 0x428 */ u8 mAnyNotFirstPlay;
    /* 0x429 */ u8 mAnyStoryDone;
    /* 0x42A */ s8 mCreate;
    /* 0x42C */ PlayDataSlot mSlots[10];
    /* 0x4CC */ Menu* mMenu;
    /* 0x4D0 */ FramePlayDataInfo* mInfo;
};

struct SceneModel;
struct SceneModelGroup;
class FrameText;
class MenuStack;

// Creating a play data (mode 3): pick a boy or a girl in a 3D scene, enter
// a name (checked against the names already on the card), confirm, then
// write the new save file and start the game.
class ModeStartCreatePlayData : public Mode {
public:
    ModeStartCreatePlayData(u8 save);
    virtual ~ModeStartCreatePlayData() {}
    virtual void Enter();
    virtual void Exit();
    virtual void Update();
    virtual void Draw();

    void Step();
    void Setup();
    void Teardown();
    void Input();
    void SetAnims();
    void UpdateScene();
    void Confirm();
    void ResetFiles();
    void Retry();
    void Leave(int next);
    void CloseName();
    void DrawName();
    static void OnLoaded(int result);
    static void OnKeyboard(int result);
    static void OnCreated(int result);
    static int OnAnswer(void* user, int choice);
    static void OnFind(int result, MemoryCardFile* files, int count);
    static void OnRead(int result, mpsStream* s);
    static void OnErrorClosed(void* arg);

    /* 0x410 */ MenuStack* mStack;
    /* 0x414 */ SceneModel* mChars[2];
    /* 0x41C */ SceneModelGroup* mAnims[2];
    /* 0x424 */ SceneModel* mStands[2];
    /* 0x42C */ SceneModel* mCamera;
    /* 0x430 */ SceneModel* mLights[5];
    /* 0x444 */ SceneModel* mStage;
    /* 0x448 */ FrameText* mText;
    /* 0x44C */ FrameText* mNameText;
    /* 0x450 */ f32 mCamTarget[3];
    /* 0x45C */ f32 mCamDistance;
    /* 0x460 */ f32 mCamFov;
    /* 0x464 */ f32 mCamPitch;
    /* 0x468 */ f32 mCamYaw;
    /* 0x46C */ f32 mSlide;  // 0: boy, 1: girl
    /* 0x470 */ f32 mNameFade;
    /* 0x474 */ int mResult;
    /* 0x478 */ int mStep;
    /* 0x47C */ int mNext;   // 0: the game, 1: back to the select mode
    /* 0x480 */ PackDiscLoader mLoader;
    /* 0x48C */ PlayerPad mPad;
    /* 0x494 */ int mGender;
    /* 0x498 */ s16 mDim;
    /* 0x49A */ s16 mDimStep;
    /* 0x49C */ s8 mReady;
    /* 0x49D */ s8 mSave;
    /* 0x49E */ s8 mShowName;
    /* 0x49F */ s8 mDone;
    /* 0x4A0 */ char mFileName[0x20];
    /* 0x4C0 */ char mName[0x10];
    /* 0x4D0 */ int mFileCount;
    /* 0x4D4 */ int mFileIndex;
    /* 0x4D8 */ int m4D8;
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
