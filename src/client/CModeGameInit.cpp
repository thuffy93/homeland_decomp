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
#define STATE_BODY(size)                                                       \
    virtual void Draw();                                                       \
    virtual int GetStatus();                                                   \
    u8 unk[size - 0xC];

class CModeStateInit : public ModeState {
public:
    CModeStateInit(Mode* owner);
    STATE_BODY(0xD0)
};

class CModeStateSelectWorld : public ModeState {
public:
    CModeStateSelectWorld(Mode* owner);
    int GetSelectedWorld();
    STATE_BODY(0xE8)
};

class CModeStateInputServerIP : public ModeState {
public:
    CModeStateInputServerIP(Mode* owner);
    STATE_BODY(0x30)
};

class CModeStateWorldIn : public ModeState {
public:
    CModeStateWorldIn(Mode* owner, int world);
    CModeStateWorldIn(Mode* owner);
    STATE_BODY(0xE0)
};

class CModeStateLoginServer : public ModeState {
public:
    CModeStateLoginServer(Mode* owner);
    STATE_BODY(0x28)
};

class UnkD6FB8;

extern "C" {
extern int lbl_804D6D48; // boot mode
extern UnkD6FB8* lbl_804D6FB8;
extern u8 lbl_804D6DCC; // nonzero: connect by typed-in server IP
void fn_8000586C(int, int);
void fn_8000C980(UnkD6FB8*);
void StartLoadingScreen(int);
void fn_8002D19C(void);
// CNetStartupTask.cpp
void fn_3_74820(CModeGameInit* ctx, void (*callback)(CModeGameInit*, bool));
void fn_3_74868(void);
void fn_3_74918(void);
}

#define HANG() while (true) {}

inline int IsDirectIPMode() {
    return lbl_804D6DCC;
}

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
    fn_8000C980(lbl_804D6FB8);
    fn_3_74820(this, OnNetStartup);
    switch (lbl_804D6D48) {
    case 14:
        if (!IsDirectIPMode()) {
            StartLoadingScreen(6);
        } else {
            StartLoadingScreen(9);
        }
        ChangeState(new (this) CModeStateInit(this));
        break;
    case 15:
        if (!IsDirectIPMode()) {
            StartLoadingScreen(8);
        } else {
            StartLoadingScreen(11);
        }
        ChangeState(new (this) CModeStateInit(this));
        break;
    }
    mStep = 0;
}

void CModeGameInit::Exit() {
    fn_8002D19C();
    fn_3_74868();
}

void CModeGameInit::Update() {
    switch (mStep) {
    case 0:
        if (mState != NULL) {
            mState->Update();
        }
        switch (lbl_804D6D48) {
        case 14:
            UpdateFlowA();
            break;
        case 15:
            UpdateFlowB();
            break;
        case 16:
            break;
        }
        if (mState != NULL && mState->GetStatus() == 2) {
            switch (lbl_804D6D48) {
            case 11:
                fn_8000586C(2, 0);
                break;
            default:
                fn_8000586C(11, 0);
                break;
            }
        }
        break;
    case 1:
        fn_3_74918();
        break;
    case 2:
        fn_8000586C(11, 0);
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
        case 0:
            fn_8002D19C();
            if (!IsDirectIPMode()) {
                ChangeState(new (this) CModeStateSelectWorld(this));
            } else {
                ChangeState(new (this) CModeStateInputServerIP(this));
            }
            break;
        case 1: {
            StartLoadingScreen(7);
            int world = ((CModeStateSelectWorld*)state)->GetSelectedWorld();
            ChangeState(new (this) CModeStateWorldIn(this, world));
            break;
        }
        case 3:
            StartLoadingScreen(10);
            ChangeState(new (this) CModeStateWorldIn(this));
            break;
        case 2:
            ChangeState(new (this) CModeStateLoginServer(this));
            break;
        case 4:
            SetNextMode(new CModeGame());
            break;
        }
    }
    state = mState;
    if (state->GetStatus() == 2 && state->mId == 2) {
        fn_8002D19C();
        if (!IsDirectIPMode()) {
            ChangeState(new (this) CModeStateSelectWorld(this));
        } else {
            ChangeState(new (this) CModeStateInputServerIP(this));
        }
    }
}

void CModeGameInit::UpdateFlowB() {
    ModeState* state = mState;
    if (state->GetStatus() == 1) {
        switch (state->mId) {
        case 0:
            if (!IsDirectIPMode()) {
                ChangeState(new (this) CModeStateLoginServer(this));
            } else {
                ChangeState(new (this) CModeStateInputServerIP(this));
            }
            break;
        case 3:
            StartLoadingScreen(12);
            ChangeState(new (this) CModeStateLoginServer(this));
            break;
        case 4:
            SetNextMode(new CModeGame());
            break;
        }
    }
}

void CModeGameInit::OnNetStartup(CModeGameInit* self, bool ok) {
    if (ok) {
        self->mStep = 1;
    } else {
        self->mStep = 2;
    }
}
