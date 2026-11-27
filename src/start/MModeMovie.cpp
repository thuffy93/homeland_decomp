// The movie mode (start.rel, mode 8): plays one of the HVQM4 movies (the
// opening, title, staff roll, ending or top) through the movie player
// (unk_0062EC.cpp), then waits for the disc to be ready and starts the next
// movie or the play-data select mode. Names are placeholders.
#include "types.h"
#include "game/Mode.h"
#include "game/TaskManager.h"
#include "game/main/Pad.h"
extern "C" int OSGetResetButtonState(void);

#define HANG() while (true) {}

struct DVDFileInfo {
    u8 data[0x3C];
};
s32 DiscOpen(const char* path, DVDFileInfo* info);
s32 DiscReadAsync(DVDFileInfo* info, void* buf, s32 size, s32 offset, void (*callback)(s32, DVDFileInfo*));
s32 DiscClose(DVDFileInfo* info);
s32 DiscGetDriveStatus();
void SetManualSwap();
void SetRetraceSwap();
void SetNextMode(Mode* mode);

extern "C" {
void fn_80030964(int a);
void fn_80030E50(int a, int b, int frames); // starts a fade (main.dol)
void fn_8000586C(int a, int b);
void fn_80023C10(s32 status); // reports the drive status (main.dol)
void* fn_800182A8(int heap, u32 size); // allocates from a heap (main.dol)
}
static inline void* HeapAlloc(int heap, u32 size) { return fn_800182A8(heap, size); }
extern "C" {
void fn_80018378(void* p);             // frees to the game heap (main.dol)
extern int lbl_804D6D48;               // how the game was booted (main.dol)
extern u8 lbl_804D78C5;
// The movie player (unk_0062EC.cpp).
s8 fn_1_737C(const char* path, u8 loop); // opens and starts a movie
void fn_1_7238(int frames);                // fades the sound out
void fn_1_74C4();                          // stops the sound
void fn_1_74F0();                          // closes the movie
u8 fn_1_7550();                            // the movie has ended
}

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

class MModeMovie : public Mode {
public:
    MModeMovie(int movie);
    virtual ~MModeMovie() {}
    virtual void Enter();
    virtual void Exit();
    virtual void Update();
    virtual void Draw();
    void UpdatePlay();
    void UpdateLoad();

    /* 0x410 */ int mMovie;
    /* 0x414 */ int mStep; // 0: playing, 1: loading the next one
    /* 0x418 */ s16 mFade;
    /* 0x41A */ u8 unk41A[0x41E - 0x41A];
    /* 0x41E */ s16 mWait;
    /* 0x420 */ s8 mSkip;
};

#pragma readonly_strings on
// The string pool has "movie/op.h4m" first, so a function naming it came
// before the table. Nothing references it, and the REL link strips it.
void MModeMoviePlayOpening() {
    fn_1_737C("movie/op.h4m", 0);
}

static const char* sPaths[5] = {
    "movie/title.h4m", "movie/op.h4m", "movie/staff.h4m", "movie/te.h4m", "movie/top.h4m",
};
#pragma readonly_strings reset
static u16 sDelay = 90; // frames before the movie can be skipped
static const s8 sLoop[5] = {0, 0, 0, 0, 0};

MModeMovie::MModeMovie(int movie) : Mode(8) {
    if ((u32)movie >= 5) {
        HANG();
    }
    mMovie = movie;
}

void MModeMovie::Enter() {
    fn_80030964(0);
    fn_1_737C(sPaths[mMovie], (bool)sLoop[mMovie]);
    SetManualSwap();
    mStep = 0;
    mSkip = 0;
    gTaskProcessManager.MarkAllEntries();
    gTaskDrawManager.MarkAllEntries();
    gTaskProcessManager.SetupResetTasks();
    gTaskDrawManager.SetupResetTasks();
    gTaskProcessManager.SetState(0, 1);
    gTaskDrawManager.SetState(1, 1);
    lbl_804D78C5 = 0;
}

void MModeMovie::Exit() {
    gTaskProcessManager.SetState(0, 2);
    gTaskDrawManager.SetState(1, 2);
    SetRetraceSwap();
    fn_1_74F0();
    lbl_804D78C5 = 1;
}

void MModeMovie::Update() {
    switch (mStep) {
    case 0:
        UpdatePlay();
        break;
    case 1:
        UpdateLoad();
        break;
    case 2:
        break;
    }
    TaskManager* tasks = &gTaskProcessManager;
    tasks->Execute();
}

void MModeMovie::Draw() {
    TaskManager* tasks = &gTaskDrawManager;
    tasks->Execute();
}

void MModeMovie::UpdatePlay() {
    static s8 sEnding = 0;
    PlayerPad pad = {0};
    if (sDelay != 0) {
        sDelay--;
        return;
    }
    if (PadButtonsHeld(&pad, 0x1F70)) {
        mSkip = 1;
    }
    if (mSkip || fn_1_7550()) {
        if (!sEnding) {
            fn_80030E50(0, 0, 30);
            sEnding = 1;
            mFade = 30;
            fn_1_7238(30);
        }
    }
    if (!sEnding) {
        return;
    }
    mFade--;
    if (mFade == 3) {
        fn_1_74C4();
    }
    if (mFade < 0 && fn_1_7550()) {
        sEnding = 0;
        if (!mSkip) {
            SetRetraceSwap();
            fn_1_74F0();
            mStep = 1;
            mWait = 0;
            switch (mMovie) {
            case 0:
                mMovie = 4;
                return;
            case 4:
                mMovie = 1;
                return;
            case 1:
                mMovie = 4;
                return;
            }
        }
        switch (lbl_804D6D48) {
        case 5:
            fn_8000586C(11, 1);
            break;
        default:
            SetNextMode(new ModeStartSelectPlayData());
            break;
        }
    }
}

void MModeMovie::UpdateLoad() {
    DVDFileInfo info;
    mWait++;
    if (mWait < 10) {
        return;
    }
    fn_80030964(0);
    if (!DiscOpen(sPaths[mMovie], &info)) {
        return;
    }
    void* buf = HeapAlloc(4, 100);
    DiscReadAsync(&info, buf, 0x20, 0, 0);
    s32 status;
    do {
        if (OSGetResetButtonState()) {
            fn_80018378(buf);
            DiscClose(&info);
            return;
        }
        status = DiscGetDriveStatus();
    } while (status == 1);
    fn_80018378(buf);
    DiscClose(&info);
    fn_80023C10(status);
    switch (status) {
    case -1:
    case 4:
    case 5:
    case 6:
    case 11:
        return;
    }
    if (fn_1_737C(sPaths[mMovie], (bool)sLoop[mMovie])) {
        sDelay = 90;
        SetManualSwap();
        mStep = 0;
    }
}
