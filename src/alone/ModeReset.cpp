// Mode that tears the game down and resets the console.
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
}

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
    lbl_2_bss_46944.fn_2_14B4();
    lbl_2_bss_46944.fn_2_923BC();
    lbl_2_bss_4687C.fn_2_14B4();
    lbl_2_bss_4687C.fn_2_92170();
    fn_80029A04(5);
    fn_80029DE0();
}

void ModeReset::Exit() {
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
        mStep = 3;
    case 3:
        Exit();
        break;
    }
    TaskManager* process = &lbl_2_bss_46944;
    process->Run();
}

void ModeReset::Draw() {
    TaskManager* draw = &lbl_2_bss_4687C;
    draw->Run();
}
