// Mode that tears the game down and resets the console.
// Shared by all four RELs; each src/<module>/ModeReset.cpp includes this file
// with MODULE_<NAME> defined.
#include "game/Mode.h"
#include "game/TaskManager.h"

extern "C" {
void OSResetSystem(int reset, u32 resetCode, int forceMenu);
void fn_80029A04(int);
void fn_80029DE0(void);
void fn_80028AA8(void);
void fn_8001B09C(void);
void fn_80031240(int);
void fn_80031268(void);
extern int lbl_804605AC;
#if defined(MODULE_START)
void fn_1_7594(void);
u8 fn_1_75B4(void);
#elif defined(MODULE_CLIENT)
void fn_3_74360(void); // CNetStartupTask.cpp
#elif defined(MODULE_SERVER)
void fn_4_69EDC(void); // SNetStartupTask.cpp
#endif
}

#if defined(MODULE_SERVER)
// Empty inline function from a shared header whose single kept copy lands at
// the start of this TU in server.rel (referenced by unrelated vtables).
extern "C" void fn_4_B4C(void) {}
#endif

class ModeReset : public Mode {
public:
    ModeReset(bool hotReset);
    virtual ~ModeReset() {}
    virtual void Enter();
    virtual void Exit();
    virtual void Update();
    virtual void Draw();

    /* 0x410 */ int mStep;
    /* 0x414 */ s8 mHotReset;
};

ModeReset::ModeReset(bool hotReset) : Mode(9) {
    mHotReset = hotReset;
}

void ModeReset::Enter() {
    mStep = 1;
    gTaskProcessManager.MarkAllEntries();
    gTaskProcessManager.SetupResetTasks();
    gTaskDrawManager.MarkAllEntries();
    gTaskDrawManager.SetupResetTasks();
#if defined(MODULE_START)
    fn_1_7594();
#endif
    fn_80029A04(5);
    fn_80029DE0();
}

void ModeReset::Exit() {
#if defined(MODULE_CLIENT)
    fn_3_74360();
#elif defined(MODULE_SERVER)
    fn_4_69EDC();
#endif
    fn_80028AA8();
    fn_8001B09C();
    if (mHotReset) {
        OSResetSystem(1, 0, 1);
    }
    OSResetSystem(0, 0, 0);
}

void ModeReset::Update() {
    switch (mStep) {
    case 1:
        if (lbl_804605AC != 1 && lbl_804605AC != 8) {
            fn_80031240(5);
        }
        mStep = 2;
    case 2:
        if (lbl_804605AC == 8) {
            break;
        }
        fn_80031268();
#if defined(MODULE_START)
        if (fn_1_75B4()) {
            mStep = 3;
        }
#else
        mStep = 3;
#endif
    case 3:
        Exit();
        break;
    }
    TaskManager* process = &gTaskProcessManager;
    process->Run();
}

void ModeReset::Draw() {
    TaskManager* draw = &gTaskDrawManager;
    draw->Run();
}
