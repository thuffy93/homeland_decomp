// The play-data select mode (start.rel, mode 2): find this game's files on
// the memory card in slot A, load each one's summary (name, play time) and
// list them; then load the chosen one (ModeStartLoadPlayData), create a new
// one (ModeStartCreatePlayData), or open the card and network menus. Names
// are placeholders.
#include "game/ModeStartPlayData.h"
#include "game/ModeReset.h"
#include "game/R3Text.h"
#include "game/TaskManager.h"
#include "game/RelMenu.h"
#include "game/main/MemoryCard.h"

#define HANG() while (true) {}

class mpsStream;

extern "C" {
void* memcpy(void* dst, const void* src, unsigned long n);
char* strcpy(char* dst, const char* src);
int sprintf(char* s, const char* format, ...);
MenuStack* MenuStackForPlayer(int player);
void MemoryCardStartRemove(const char* name, CardCallback cb); // removes a save file
void MemoryCardStartFind(const char* name, MemoryCardStateFind::Callback cb); // lists the save files
void MemoryCardStartLoad(const char* name, int slot, void (*cb)(int result, mpsStream* s)); // reads a save file
void MemoryCardStartFormat(CardCallback cb);   // formats the card
u8 IsMemoryCardReady(s32 chan);            // a card is in the slot
u8 HasRoomForSaveFile(s32 bytes);           // the card has room for bytes
u8 ReadSystemSave(mpsStream* s);        // reads the save data's summary
void SetSaveFileName(const char* name);  // picks the save file
void ResetSystemSave();
void ResetSystemSaveAndKeyboard();
void FadeLayerOut(int i, s16 duration);
void SetTextureOverlay(int texture);
void StartLayerFadeBlack(int a, int b, int frames); // starts a fade
extern int gScreenLayers;             // the fade state
extern s8 gMemoryCardEnabled;              // a card is in use
extern s32 gMemoryCardChannel;             // the card channel
extern const char gSaveFilePrefix[0x10]; // "ホームランド" (r3: "HomeLand")
extern s8 gCardReportSaved;              // a successful save shows "Adventure has been saved"
extern volatile int gNotFirstPlay;
extern u16 gSavedPlayerKind;
extern u8 gStoryProgress;
extern u8 gBuildType;
extern const char* gMsgNoMemoryCardWarning;     // "no memory card"
extern const char* gMsgMemoryCardFull;     // "not enough room (%d blocks)"
extern const char* gMsgMemoryCardBroken;
extern const char* gMsgPlayingWithoutSave;
extern const char* gMsgSaveVersionDiffers;     // the data is from another ROM version; erase it?
extern const char* gMsgSaveDamaged;     // the data is damaged; erase it?
// The title menu's texts (TitleMenuTexts.cpp).
extern const char* const gMsgTitleNewGame[1]; // "はじめから あそぶ" (r3: "New Game")
extern const char* const gMsgTitleNetwork[1];
extern const char* const gMsgTitleNetworkSetup[1];
extern const char* const gMsgTitleConnectionTest[1];
extern const char* const gMsgTitleCredits[1];
extern const char* const gMsgAskNetworkSettings[1];
}

class PlayTime {
public:
    s64 GetMinutes();
    int GetHours();

    /* 0x00 */ u8 _00[0x18];
};
extern PlayTime gSavePlayTime; // the play time clock (main.dol)

void BGMPlay(int track, u8 volume, int fade);
void BGMFadeOut(int fade);
void Reboot();
const char* SaveGetName();
extern Mode* gCurrentMode;

// The play-data info window (FramePlayDataInfo_2.cpp).
class FramePlayDataInfo : public Frame {
public:
    FramePlayDataInfo();
    virtual ~FramePlayDataInfo() {}
    virtual void Update();
    virtual void Draw();
    void Set(int hours, int mins, int a, u16 b);

    /* 0x18 */ u8 unk18[0x28 - 0x18];
};

template <class T, class M>
struct TMenuFixItem {
    const char* mLabel;
    int (*mHandler)(T* user, M* menu, int sel);
};

template <class T, class M>
struct TMenuFixDesc {
    /* 0x00 */ MenuGrid mGrid;
    /* 0x0C */ const TMenuFixItem<T, M>* mItems;
    /* 0x10 */ int (*mCancel)(T* user, M* menu);
};

class MenuSelectPlayData : public Menu {
public:
    MenuSelectPlayData(const MenuPoint& pos, void* user, MenuStack* stack,
                       const TMenuFixDesc<void, MenuSelectPlayData>* desc);

    /* 0x10 */ u8 unk10[0x78 - 0x10];
};

class MenuFix : public Menu {
public:
    MenuFix(const MenuPoint& pos, void* user, MenuStack* stack, const TMenuFixDesc<void, MenuFix>* desc);

    /* 0x10 */ u8 unk10[0x28 - 0x10];
};

// The menu frame as start.rel's code sees it: there, SetCursor (slot 0x18)
// is not inline (RelMenu.h's inline one would emit a weak copy here).
class MenuFrameView : public Frame {
public:
    virtual void SetCursor(int cursor);
};

#define CUR ((ModeStartSelectPlayData*)gCurrentMode)

static struct {
    u8 mColors[3][4];
    u8 mFlag;
    f64 mA;
    f64 mB;
} sUnused = {{{0xA4, 0x00, 0x25, 0xFF}, {0xFF, 0xD6, 0x3F, 0xFF}, {0x67, 0xCC, 0x67, 0xFF}}, 1, 3.0, 0.5};

static MenuPoint sPos = MenuPoint(40, 40);
static TMenuFixItem<void, MenuSelectPlayData> sItems[15];
static TMenuFixDesc<void, MenuSelectPlayData> sDesc = {{0, 20, 56, 16, 0, 0}, sItems,
                                                      ModeStartSelectPlayData::OnCancel};

static const TMenuFixItem<void, MenuFix> sCardItems[3] = {
    {R3_TEXT("スロットＡをしらべる", "Check memory card SlotA"), ModeStartSelectPlayData::OnCardMenu},
    {R3_TEXT("メモリーカードをへんしゅうする", "Edit this memory card\0\0\0\0\0\0\0\0\0"),
     ModeStartSelectPlayData::OnCardMenu},
    {R3_TEXT("メモリーカードなしで　はじめる", "Start without saving data\0\0\0\0\0"),
     ModeStartSelectPlayData::OnCardMenu},
};
static const TMenuFixDesc<void, MenuFix> sCardDesc = {{3, 20, 476, 85, 3, 1}, sCardItems,
                                                      ModeStartSelectPlayData::OnCardMenuCancel};

static MenuPoint sOptionsPos = MenuPoint(280, 120);
static TMenuFixItem<void, MenuFix> sOptionItems[2] = {
    {gMsgTitleNetworkSetup[0], ModeStartSelectPlayData::OnOption},
    {gMsgTitleConnectionTest[0], ModeStartSelectPlayData::OnOption},
};
static const TMenuFixDesc<void, MenuFix> sOptionsDesc = {{2, 20, 196, 62, 2, 1}, sOptionItems,
                                                         ModeStartSelectPlayData::OnOptionCancel};
static const u8 sFrameHidden[1] = {0x40};

inline void ModeStartSelectPlayData::CloseInfo() {
    if (mInfo) {
        mInfo->mFlags |= sFrameHidden[0];
        mInfo = 0;
    }
}

static MenuPoint sConfirmPos = MenuPoint(280, 280);
static MenuPoint sAskPos = MenuPoint(80, 120);
static const char* sAskErase[2] = {
    R3_TEXT("データをけしてもよろしいですか？", "Is it OK to erase this data?\0\0\0\0\0\0"),
    R3_TEXT("ほんとうにデータをけしてもよろしいですか？",
            "Are you sure about erasing this data?\0\0\0\0\0"),
};

static MemoryCardFile sFiles[10];
static char sNames[10][0x21];
static s64 sLatest;

void ModeStartSelectPlayData::Enter() {
    gTaskProcessManager.MarkAllEntries();
    gTaskProcessManager.SetupGameTasks();
    gTaskDrawManager.MarkAllEntries();
    gTaskDrawManager.SetupGameTasks();
    gTaskDrawManager.SetState(0, 1);
    mStep = 0;
    mAnyNotFirstPlay = 0;
    mAnyStoryDone = 0;
    mCreate = 1;
    ResetSystemSaveAndKeyboard();
    Reset();
    mMenu = 0;
    gMemoryCardEnabled = 1;
    if (gScreenLayers != 0) {
        FadeLayerOut(0, 30);
    }
    SetTextureOverlay(14);
}

void ModeStartSelectPlayData::Exit() {
    mMenu = 0;
    DeleteAllMenus();
    DeleteUserFrames();
    SetTextureOverlay(0xFFFF);
}

void ModeStartSelectPlayData::Reset() {
    mCount = 0;
    mLoaded = 0;
    sLatest = -1;
    mSel = -1;
    mPrevSel = -1;
}

static inline u8 Fading45(int s) {
    u8 r = 1;
    if (!((u32)(s - 4) <= 1)) {
        r = 0;
    }
    return r;
}
static inline u8 Fading6(int s) {
    u8 r = 1;
    if (!Fading45(s) && s != 6) {
        r = 0;
    }
    return r;
}
static inline u8 Fading7(int s) {
    u8 r = 1;
    if (!Fading6(s) && s != 7) {
        r = 0;
    }
    return r;
}
static inline u8 Fading(int s) {
    u8 r = 1;
    if (!Fading7(s) && s != 8) {
        r = 0;
    }
    return r;
}

void ModeStartSelectPlayData::Update() {
    switch (mStep) {
    case 0:
        Reset();
        BGMPlay(13, 100, 0);
        if (IsMemoryCardReady(gMemoryCardChannel)) {
            MemoryCardStartFind(gSaveFilePrefix, ModeStartSelectPlayData::OnFind);
            mStep = 1;
        } else {
            mStep = 11;
        }
        break;
    case 2:
        mLoaded = 0;
        mStep = 4;
        break;
    case 3:
        mStep = 6;
        break;
    case 4:
        MemoryCardStartLoad(sFiles[mLoaded].mName, 0, ModeStartSelectPlayData::OnLoad);
        gCardReportSaved = 1;
        mStep = 5;
        break;
    case 6:
        LoadCardNetConfig(ModeStartSelectPlayData::OnRestore);
        mStep = 7;
        break;
    case 8: {
        int n;
        for (n = 0; n < mCount; n++) {
            if (n < 10) {
                sItems[n].mLabel = sNames[n];
                sItems[n].mHandler = ModeStartSelectPlayData::OnSelect;
            }
        }
        if (n > 0) {
            sItems[n].mLabel = "";
            sItems[n].mHandler = 0;
            n++;
        }
        if (mCount < 10) {
            sItems[n].mLabel = gMsgTitleNewGame[0];
            sItems[n].mHandler = ModeStartSelectPlayData::OnNew;
            n++;
        }
        sItems[n].mLabel = gMsgTitleNetwork[0];
        sItems[n].mHandler = ModeStartSelectPlayData::OnOptions;
        n++;
        if (gBuildType) {
            sItems[n].mLabel = gMsgTitleCredits[0];
            sItems[n].mHandler = ModeStartSelectPlayData::OnNetwork;
            n++;
        }
        if (n > 15) {
            HANG();
        }
        sDesc.mGrid.Set(n, n, 1, 8, 20);
        mMenu = new MenuSelectPlayData(sPos, this, MenuStackForPlayer(0), &sDesc);
        if (mSel != -1) {
            ((MenuFrameView*)mMenu->mFrame)->SetCursor(mSel);
        }
        mStep = 9;
        break;
    }
    case 9:
        mSel = mMenu->mFrame->mCursor;
        if (mSel != mPrevSel) {
            if (mSel < mLoaded) {
                if (!mInfo) {
                    mInfo = new FramePlayDataInfo();
                }
                mInfo->Set(mSlots[mSel].mHours, mSlots[mSel].mMins, mSlots[mSel].mNotFirstPlay, mSlots[mSel].mPlayerKind);
            } else {
                CloseInfo();
            }
        }
        mPrevSel = mSel;
        break;
    case 10:
        SetSaveFileName(sFiles[mSel].mName);
        Finish(0);
        break;
    case 11:
        if (IsMemoryCardReady(gMemoryCardChannel)) {
            if (HasRoomForSaveFile(0x3A000)) {
                mCreate = 1;
                Finish(1);
            } else {
                char text[0xD0];
                sprintf(text, gMsgMemoryCardFull, 29);
                ShowMessageBox(text, 2, 0, 0);
                mStep = 16;
            }
        } else {
            ShowMessageBox(gMsgNoMemoryCardWarning, 2, 0, 0);
            mStep = 16;
        }
        break;
    case 12:
        BGMFadeOut(30);
        SetNextScene(20, 0);
        break;
    case 14:
        BGMFadeOut(30);
        Reboot();
        break;
    case 15:
        Finish(2);
        break;
    case 16:
        new MenuFix(sPos, this, MenuStackForPlayer(0), &sCardDesc);
        mStep = 17;
        break;
    case 17:
        IsMemoryCardReady(gMemoryCardChannel);
        break;
    case 18:
        MemoryCardStartFormat(ModeStartSelectPlayData::OnFormat);
        mStep = 19;
        break;
    case 22:
        mCreate = 0;
        Finish(1);
        break;
    case 23:
        new MenuYesNo(sAskPos, this, MenuStackForPlayer(0), ModeStartSelectPlayData::OnAskErase, 2, sAskErase, 1, 0);
        mStep = 24;
        break;
    case 25:
        MemoryCardStartRemove(sFiles[mLoaded].mName, ModeStartSelectPlayData::OnErase);
        mStep = 26;
        break;
    case 27:
        if (!Fading(gScreenLayers)) {
            Next();
        }
        break;
    }
    TaskManager* tasks = &gTaskProcessManager;
    tasks->Execute();
}

void ModeStartSelectPlayData::OnRestore(int result) {
    CUR->mStep = 8;
}

void ModeStartSelectPlayData::Draw() {
    TaskManager* tasks = &gTaskDrawManager;
    tasks->Execute();
}

void ModeStartSelectPlayData::OnFind(int result, MemoryCardFile* files, int count) {
    ModeStartSelectPlayData* self = CUR;
    self->mCount = count;
    if (result == 0) {
        memcpy(sFiles, files, count * sizeof(MemoryCardFile));
        self->mStep = 2;
    } else if (result == -6 || result == -13) {
        self->mStep = 18;
    } else if (result == -5) {
        ShowMessageBox(gMsgMemoryCardBroken, 2, 0, 0);
        self->mStep = 16;
    } else {
        self->mStep = 3;
    }
}

void ModeStartSelectPlayData::OnLoad(int result, mpsStream* s) {
    ModeStartSelectPlayData* self = CUR;
    if (result != 0) {
        switch (result) {
        case -0x7F:
            ShowMessageBox(gMsgSaveVersionDiffers, 2, 0, 0);
            self->mStep = 23;
            return;
        case -0x7E:
            ShowMessageBox(gMsgSaveDamaged, 2, 0, 0);
            self->mStep = 23;
            return;
        }
    }
    if (s) {
        ReadSystemSave(s);
        strcpy(sNames[self->mLoaded], SaveGetName());
        self->mSlots[self->mLoaded].mHours = gSavePlayTime.GetHours();
        self->mSlots[self->mLoaded].mMins = gSavePlayTime.GetMinutes() % 60;
        self->mSlots[self->mLoaded].mNotFirstPlay = gNotFirstPlay;
        self->mSlots[self->mLoaded].mPlayerKind = gSavedPlayerKind;
        s64 t = sFiles[self->mLoaded].mTime;
        if (sLatest < t) {
            sLatest = t;
            self->mSel = self->mLoaded;
        }
        self->mLoaded++;
        if (gNotFirstPlay) {
            self->mAnyNotFirstPlay = 1;
        }
        if (gStoryProgress >= 100) {
            self->mAnyStoryDone = 1;
        }
        ResetSystemSave();
        if (self->mLoaded < self->mCount) {
            self->mStep = 4;
        } else {
            self->mStep = 6;
        }
    } else {
        self->Reset();
        self->mStep = 6;
    }
}

int ModeStartSelectPlayData::OnSelect(void* user, MenuSelectPlayData* menu, int sel) {
    ModeStartSelectPlayData* self = (ModeStartSelectPlayData*)user;
    self->CloseInfo();
    self->mSel = sel;
    self->mStep = 10;
    return 1;
}

int ModeStartSelectPlayData::OnAskErase(void* user, int choice) {
    ModeStartSelectPlayData* self = (ModeStartSelectPlayData*)user;
    self->CloseInfo();
    if (choice == 1) {
        self->mStep = 25;
    } else {
        ShowMessageBox(gMsgPlayingWithoutSave, 2, 0, 0);
        self->mStep = 16;
    }
    return 1;
}

int ModeStartSelectPlayData::OnNew(void* user, MenuSelectPlayData* menu, int sel) {
    ((ModeStartSelectPlayData*)user)->mStep = 11;
    return 1;
}

int ModeStartSelectPlayData::OnOptions(void* user, MenuSelectPlayData* menu, int sel) {
    new MenuFix(sOptionsPos, user, menu->mStack, &sOptionsDesc);
    return 0;
}

int ModeStartSelectPlayData::OnNetwork(void* user, MenuSelectPlayData* menu, int sel) {
    ((ModeStartSelectPlayData*)user)->mStep = 15;
    return 1;
}

int ModeStartSelectPlayData::OnCancel(void* user, MenuSelectPlayData* menu) {
    return 0;
}

int ModeStartSelectPlayData::OnCardMenu(void* user, MenuFix* menu, int sel) {
    ModeStartSelectPlayData* self = (ModeStartSelectPlayData*)user;
    CloseMessageBox(2, 1);
    switch (sel) {
    case 0:
        if (!IsMemoryCardReady(gMemoryCardChannel)) {
            ShowMessageBox(gMsgNoMemoryCardWarning, 2, 0, 0);
            self->mStep = 16;
        } else {
            self->mStep = 0;
        }
        break;
    case 1:
        SetNextMode(new ModeReset(true));
        break;
    case 2:
        self->mStep = 22;
        gMemoryCardEnabled = 0;
        break;
    }
    return 1;
}

int ModeStartSelectPlayData::OnCardMenuCancel(void* user, MenuFix* menu) {
    CloseMessageBox(2, 1);
    ((ModeStartSelectPlayData*)user)->mStep = 0;
    return 1;
}

void ModeStartSelectPlayData::OnErase(int result) {
    ModeStartSelectPlayData* self = CUR;
    CloseMessageBox(2, 1);
    self->mStep = 0;
}

void ModeStartSelectPlayData::OnFormat(int result) {
    ModeStartSelectPlayData* self = CUR;
    self->mStep = 0;
    if (result == -6) {
        ShowMessageBox(gMsgPlayingWithoutSave, 2, 0, 0);
        self->mStep = 16;
    }
}

void ModeStartSelectPlayData::Finish(int next) {
    if ((u32)next >= 3) {
        HANG();
    }
    mNext = next;
    mStep = 27;
    StartLayerFadeBlack(0, 0, 30);
    if (next != 1) {
        BGMFadeOut(30);
    }
}

void ModeStartSelectPlayData::Next() {
    switch (mNext) {
    case 0:
        SetNextMode(new ModeStartLoadPlayData());
        break;
    case 1:
        SetNextMode(new ModeStartCreatePlayData(mCreate != 0));
        break;
    case 2:
        SetNextScene(6, 0);
        break;
    }
}

static const char* sConfirmText[1] = {gMsgAskNetworkSettings[0]};

int ModeStartSelectPlayData::OnOption(void* user, MenuFix* menu, int sel) {
    ModeStartSelectPlayData* self = (ModeStartSelectPlayData*)user;
    switch (sel) {
    case 0:
        new MenuYesNo(sConfirmPos, user, MenuStackForPlayer(0), OnConfirm, 1, sConfirmText, 1, 0);
        self->mStep = 13;
        return 0;
    case 1:
        self->mStep = 12;
        return 3;
    }
    return 0;
}

int ModeStartSelectPlayData::OnOptionCancel(void* user, MenuFix* menu) {
    return 1;
}

int ModeStartSelectPlayData::OnConfirm(void* user, int choice) {
    if (choice == 1) {
        ((ModeStartSelectPlayData*)user)->mStep = 14;
    } else {
        return 1;
    }
    return 3;
}

