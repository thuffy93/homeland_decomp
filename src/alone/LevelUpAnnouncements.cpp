// The level-up announcements (alone): up to five creatures that levelled
// up are queued; when the game is idle each is shown in the message log a
// line at a time (its name and new level, the raised statuses, the new
// techniques), then the log closes after half a second. Placeholder names.
#include "types.h"
#include "game/CCreature.h"
#include "game/common.h"

extern "C" {
int ItemFormat(char* buf, int size, const char* fmt, ...); // Item.cpp
void PushSystemMessage(void* log, const char* text, int a); // adds a line
void ClearSystemMessages(void* log);                          // closes the log
void SetSystemMessageCallback(void* log, void (*onDone)(), int a, int b, int c); // waits for the player
extern void* gSystemMessageFrame;   // the message log
extern const char* const gMsgLearnedTechnique; // "learnt %s"
extern const char* const gMsgSomeoneLevelUp; // "%s is now level %d"
// The status lines (string pointers defined in ClientTexts.cpp's .rodata).
extern const char* const gMsgLevelUpLife; // life
extern const char* const gMsgLevelUpPow; // power
extern const char* const gMsgLevelUpForce; // force
extern const char* const gMsgLevelUpAgility; // agility ("subayasa")
extern const char* const gMsgLevelUpMind; // mind ("kashikosa")
extern const char* const gMsgSomeoneLearnedTechnique; // "%s learnt %s"
}
const char* AbioName(int id);
void SetModeUpdateType(u8 type);
extern u8 gModeUpdateType;
extern CCreature* gLocalPlayer;
extern CCreature* gSubPlayer;

struct LevelUpInfo {
    /* 0x00 */ s16 mLife;
    /* 0x02 */ s16 mPower;
    /* 0x04 */ s16 mForce;
    /* 0x06 */ s16 mMind;
    /* 0x08 */ s16 mAgility;
    /* 0x0C */ int mTechCount;
    /* 0x10 */ u8 mTechs[0x30];
};

class CLevelUpCreature : public CCreature {
public:
    void GetLevelUp(LevelUpInfo* out, u8 from, u8 to);
};

struct LevelUp {
    bool operator==(const LevelUp& o) const {
        return mCreature == o.mCreature && mFrom == o.mFrom && mTo == o.mTo;
    }

    CCreature* mCreature;
    u8 mFrom;
    u8 mTo;
};

// The queue.
struct LevelUpList {
    int Find(LevelUp e) const {
        for (int i = 0; i < mCount; i++) {
            if (mItems[i] == e) {
                return i;
            }
        }
        return -1;
    }
    void Add(LevelUp e) {
        if (Find(e) < 0 && mCount < 5) {
            mItems[mCount++] = e;
        }
    }

    LevelUpList() : mCount(0) {}

    LevelUp mItems[5];
    int mCount;
};

// A walk over the queue that keeps the count it started with; stepping
// and reading check bounds.
struct LevelUpCursor {
    LevelUpCursor(const LevelUpList* list) : mList(list), mIndex(0), mCount(list->mCount) {}
    bool IsEnd() const { return mIndex >= mCount; }
    const LevelUp& operator*() const {
        if (mIndex < 0 || mIndex >= mCount) {
            while (true) {
            }
        }
        return mList->mItems[mIndex];
    }
    void operator++() {
        if (mIndex >= mCount) {
            while (true) {
            }
        }
        mIndex++;
    }

    const LevelUpList* mList;
    int mIndex;
    int mCount;
};

static int sState; // 0 idle, 1 next line, 2 waiting, 3 closing
static LevelUpList sList;
static int sIndex;
static int sLine;
static int sTimer;

static inline void SetLocked(u8 locked) {
    *(u8*)(*(u8**)((u8*)gLocalPlayer + 0x6E8) + 0x84) = locked;
}

extern "C" {
void StartLevelUpLog();
void OnLevelUpLineDone();
void ShowNextLevelUpLine();
void CloseLevelUpLog();
u8 LevelUpLineText(char* out, int index, int line);
u8 PlayerLevelUpLine(char* out, CCreature* c, u8 from, u8 to, int line);
u8 SecondPlayerLevelUpLine(char* out, CCreature* c, u8 from, u8 to, int line);
}

// A frame (alone CModeGame).
extern "C" void UpdateLevelUpLog() {
    switch (sState) {
    case 0:
        StartLevelUpLog();
        break;
    case 1:
        ShowNextLevelUpLine();
        break;
    case 3:
        CloseLevelUpLog();
        break;
    }
}

// Starts showing the queue when the game is idle.
extern "C" void StartLevelUpLog() {
    if (sList.mCount == 0) {
        return;
    }
    if (gModeUpdateType != 0) {
        return;
    }
    char text[0x100];
    *(u8*)(*(u8**)((u8*)gLocalPlayer + 0x6E8) + 0x84) = 0;
    if (gSubPlayer) {
        *(u8*)(*(u8**)((u8*)gSubPlayer + 0x6E8) + 0x84) = 0;
    }
    ((u8*)gSystemMessageFrame)[0x2A] = 0;
    SetModeUpdateType(4);
    sIndex = 0;
    sLine = 0;
    LevelUpLineText(text, 0, 0);
    PushSystemMessage(gSystemMessageFrame, text, 1);
    sLine++;
    SetSystemMessageCallback(gSystemMessageFrame, OnLevelUpLineDone, 0, 2, 0);
    sState = 2;
}

extern "C" void OnLevelUpLineDone() {
    sState = 1;
}

// The next line (or the next creature).
extern "C" void ShowNextLevelUpLine() {
    char text[0x100];
    if (LevelUpLineText(text, sIndex, sLine)) {
        PushSystemMessage(gSystemMessageFrame, text, 1);
        sLine++;
    } else {
        sLine = 0;
        sIndex++;
        if (LevelUpLineText(text, sIndex, 0)) {
            PushSystemMessage(gSystemMessageFrame, text, 1);
            sLine++;
        } else {
            sTimer = 30;
            sState = 3;
            return;
        }
    }
    SetSystemMessageCallback(gSystemMessageFrame, OnLevelUpLineDone, 0, 2, 0);
    sState = 2;
}

// Closes the log and unlocks the players.
extern "C" void CloseLevelUpLog() {
    if (sTimer-- > 0) {
        return;
    }
    ClearSystemMessages(gSystemMessageFrame);
    if (gModeUpdateType == 4) {
        SetModeUpdateType(0);
    }
    ((u8*)gSystemMessageFrame)[0x2A] = 1;
    if (gLocalPlayer) {
        *(u8*)(*(u8**)((u8*)gLocalPlayer + 0x6E8) + 0x84) = 1;
    }
    if (gSubPlayer) {
        *(u8*)(*(u8**)((u8*)gSubPlayer + 0x6E8) + 0x84) = 1;
    }
    sList.mCount = 0;
    sState = 0;
}

// The text of a queued creature's line.
extern "C" u8 LevelUpLineText(char* out, int index, int line) {
    LevelUpCursor it(&sList);
    for (int i = 0; !it.IsEnd(); ++it, i++) {
        if (i == index) {
            LevelUp e = *it;
            if (e.mCreature->mType == 0x4011) {
                return PlayerLevelUpLine(out, e.mCreature, e.mFrom, e.mTo, line);
            }
            if (e.mCreature->mType == 0x4013) {
                return SecondPlayerLevelUpLine(out, e.mCreature, e.mFrom, e.mTo, line);
            }
            break;
        }
    }
    return 0;
}

struct StatusLine {
    s32 mValue;
    const char* mFormat;
};

// A player's lines: its new level, the raised statuses, the new techniques.
extern "C" u8 PlayerLevelUpLine(char* out, CCreature* c, u8 from, u8 to, int line) {
    LevelUpInfo info;
    ((CLevelUpCreature*)c)->GetLevelUp(&info, from, to);
    if (line-- == 0) {
        ItemFormat(out, 0xFF, gMsgSomeoneLevelUp, c->GetName(), to);
        return 1;
    }
    StatusLine lines[5] = {
        {info.mLife, gMsgLevelUpLife},  {info.mPower, gMsgLevelUpPow},
        {info.mForce, gMsgLevelUpForce}, {info.mMind, gMsgLevelUpMind},
        {info.mAgility, gMsgLevelUpAgility},
    };
    for (int i = 0; i < 5; i++) {
        if (lines[i].mValue != 0 && line-- == 0) {
            ItemFormat(out, 0xFF, lines[i].mFormat, lines[i].mValue);
            return 1;
        }
    }
    for (int i = 0; i < info.mTechCount; i++) {
        if (line-- == 0) {
            ItemFormat(out, 0xFF, gMsgLearnedTechnique, AbioName(info.mTechs[i]));
            return 1;
        }
    }
    return 0;
}

// The second player's lines: its new level, then the new techniques.
extern "C" u8 SecondPlayerLevelUpLine(char* out, CCreature* c, u8 from, u8 to, int line) {
    LevelUpInfo info;
    ((CLevelUpCreature*)c)->GetLevelUp(&info, from, to);
    if (line-- == 0) {
        ItemFormat(out, 0xFF, gMsgSomeoneLevelUp, c->GetName(), to);
        return 1;
    }
    for (int i = 0; i < info.mTechCount; i++) {
        if (line-- == 0) {
            ItemFormat(out, 0xFF, gMsgSomeoneLearnedTechnique, c->GetName(), AbioName(info.mTechs[i]));
            return 1;
        }
    }
    return 0;
}

// Queues a level-up (CMyPlayer_2, CNetPlayer); a repeat is ignored.
extern "C" void QueueLevelUp(CCreature* c, u8 from, u8 to) {
    LevelUp e;
    e.mCreature = c;
    e.mFrom = from;
    e.mTo = to;
    sList.Add(e);
}
