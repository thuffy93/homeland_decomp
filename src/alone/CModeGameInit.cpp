#include "game/CModeGameInit.h"
#include "game/ModeState.h"
#include "game/TaskManager.h"

void SetNextMode(Mode* mode);

class CModeGame : public Mode {
public:
    CModeGame();
    virtual void Enter();
    virtual void Exit();
    virtual void Update();
    virtual void Draw();

    /* 0x410 */ u8 unk410[0x10];
};

// States created by CModeGameInit; only their constructors are needed here.
#define DECLARE_STATE(name, size)                                              \
    class name : public ModeState {                                            \
    public:                                                                    \
        name(Mode* owner);                                                     \
        virtual void Draw();                                                   \
        virtual int GetStatus();                                               \
        u8 unk[size - 0xC];                                                    \
    };

DECLARE_STATE(SModeStateInit, 0x24)
DECLARE_STATE(CModeStateLoginServer, 0x28)
DECLARE_STATE(SModeStateAloneWorldCreate, 0x5C)
DECLARE_STATE(CModeStateInit, 0x24)
DECLARE_STATE(SModeStateWorldContinue, 0x10)

class UnkD6FB8;

extern "C" {
extern int gScene; // the current scene number
extern UnkD6FB8* gSystemMessageFrame;
void SetNextScene(int, int);
void ClearSystemMessages(UnkD6FB8*);
void StartLoadingScreen(int);
void EndLoadingScreen(void);
}

#define HANG() while (true) {}

CModeGameInit* CModeGameInit::sInstance;

CModeGameInit::CModeGameInit(int resume) : Mode(10) {
    sInstance = this;
    mResume = resume;
}

void CModeGameInit::Enter() {
    gTaskProcessManager.MarkAllEntries();
    gTaskProcessManager.SetupGameTasks();
    gTaskDrawManager.MarkAllEntries();
    gTaskDrawManager.SetupGameTasks();
    ClearSystemMessages(gSystemMessageFrame);
    if (mResume == 0) {
        int n;
        switch (gScene) {
        case 9:
            n = 1;
            break;
        case 10:
            n = 2;
            break;
        case 11:
            n = 3;
            break;
        case 12:
            n = 4;
            break;
        case 13:
            n = 5;
            break;
        default:
            HANG();
        }
        StartLoadingScreen(n);
        ChangeState(new (this) SModeStateInit(this));
    } else {
        ChangeState(new (this) CModeStateLoginServer(this));
    }
    mStep = 0;
}

void CModeGameInit::Exit() {
    EndLoadingScreen();
}

void CModeGameInit::Update() {
    switch (mStep) {
    case 0:
        if (mState != NULL) {
            mState->Update();
        }
        switch (gScene) {
        case 9:
        case 11:
        case 12:
            UpdateFlowA();
            break;
        case 10:
        case 13:
            UpdateFlowB();
            break;
        }
        if (mState != NULL && mState->GetStatus() == 2) {
            switch (gScene) {
            case 11:
                SetNextScene(2, 0);
                break;
            default:
                SetNextScene(11, 0);
                break;
            }
        }
        break;
    case 2:
        SetNextScene(11, 0);
        break;
    }
    TaskManager* process = &gTaskProcessManager;
    process->Execute();
}

void CModeGameInit::Draw() {
    ModeState::DrawCurrent(&mState);
    TaskManager* draw = &gTaskDrawManager;
    draw->Execute();
}

void CModeGameInit::UpdateFlowA() {
    ModeState* state = mState;
    if (state->GetStatus() == 1) {
        switch (state->mId) {
        case 5:
            ChangeState(new (this) SModeStateAloneWorldCreate(this));
            break;
        case 6:
            ChangeState(new (this) CModeStateInit(this));
            break;
        case 0:
            ChangeState(new (this) CModeStateLoginServer(this));
            break;
        case 4:
            SetNextMode(new CModeGame());
            break;
        }
    }
}

void CModeGameInit::UpdateFlowB() {
    ModeState* state = mState;
    if (state->GetStatus() == 1) {
        switch (state->mId) {
        case 5:
            ChangeState(new (this) SModeStateWorldContinue(this));
            break;
        case 8:
            ChangeState(new (this) CModeStateInit(this));
            break;
        case 0:
            ChangeState(new (this) CModeStateLoginServer(this));
            break;
        case 4:
            SetNextMode(new CModeGame());
            break;
        }
    }
}
