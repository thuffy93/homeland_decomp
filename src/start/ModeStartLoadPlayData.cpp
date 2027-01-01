// Loading the save file (start.rel, mode 4): load it, offer to erase a
// damaged or foreign one, then go on to the game (main.dol scene 11) or back
// to the play-data select mode. Names are placeholders.
#include "game/ModeStartPlayData.h"
#include "game/R3Text.h"
#include "game/TaskManager.h"
#include "game/RelMenu.h"

#define HANG() while (true) {}

extern "C" {
MenuStack* MenuStackForPlayer(int player);
void MemoryCardStartRemove(const char* name, CardCallback cb); // removes a save file (main.dol)
extern const char* gMsgSaveVersionDiffers; // the data is from another ROM version; erase it?
extern const char* gMsgSaveDamaged; // the data is damaged; erase it?
}

static MenuPoint sPos = MenuPoint(80, 120);
static ModeStartLoadPlayData* sCurrent;
static const char* sAskErase[2] = {
    R3_TEXT("データをけしてもよろしいですか？", "Is it OK to erase this data?\0\0\0\0\0\0"),
    R3_TEXT("ほんとうにデータをけしてもよろしいですか？",
            "Are you sure about erasing this data?\0\0\0\0\0"),
};

ModeStartLoadPlayData::ModeStartLoadPlayData() : Mode(4) {
    if (!(s8)gSaveFileName[0]) {
        HANG();
    }
    sCurrent = this;
}

void ModeStartLoadPlayData::Enter() {
    gTaskProcessManager.MarkAllEntries();
    gTaskProcessManager.SetupGameTasks();
    gTaskDrawManager.MarkAllEntries();
    gTaskDrawManager.SetupGameTasks();
    mStep = 0;
}

void ModeStartLoadPlayData::Exit() {
    DeleteAllMenus();
    DeleteUserFrames();
}

void ModeStartLoadPlayData::Update() {
    switch (mStep) {
    case 0:
        Load();
        break;
    case 2:
        Read();
        break;
    case 8:
        Done();
        break;
    case 4:
        AskErase();
        break;
    case 6:
        Erase();
        break;
    case 9:
        SetNextMode(new ModeStartSelectPlayData());
        break;
    }
    TaskManager* tasks = &gTaskProcessManager;
    tasks->Execute();
}

void ModeStartLoadPlayData::Draw() {
    TaskManager* tasks = &gTaskDrawManager;
    tasks->Execute();
}

void ModeStartLoadPlayData::Load() {
    LoadSystemSave(OnLoad);
    mStep = 1;
}

void ModeStartLoadPlayData::OnLoad(int result) {
    switch (result) {
    case -0x7C:
    case 0:
        sCurrent->mStep = 2;
        break;
    case -0x7F:
        ShowMessageBox(gMsgSaveVersionDiffers, 2, 0, 0);
        sCurrent->mStep = 4;
        break;
    case -0x7E:
        ShowMessageBox(gMsgSaveDamaged, 2, 0, 0);
        sCurrent->mStep = 4;
        break;
    default:
        ShowSystemMessage(gSystemMessageFrame,
                          R3_TEXT("メモリーカードの読み込みに失敗しました",
                                  "Failed to load this memory card\0\0\0\0\0\0\0"),
                          1);
        sCurrent->mStep = 9;
        break;
    }
}

void ModeStartLoadPlayData::Read() {
    LoadCardNetConfig(OnRead);
    mStep = 3;
}

void ModeStartLoadPlayData::OnRead(int result) {
    sCurrent->mStep = 8;
}

void ModeStartLoadPlayData::Done() {
    SetNextScene(11, 0);
}

void ModeStartLoadPlayData::AskErase() {
    new MenuYesNo(sPos, this, MenuStackForPlayer(0), OnAnswer, 2, sAskErase, 1, 0);
    mStep = 5;
}

int ModeStartLoadPlayData::OnAnswer(void* user, int choice) {
    if (choice == 1) {
        sCurrent->mStep = 6;
    } else {
        sCurrent->mStep = 9;
    }
    return 1;
}

void ModeStartLoadPlayData::Erase() {
    MemoryCardStartRemove(gSaveFileName, OnErase);
    mStep = 7;
}

void ModeStartLoadPlayData::OnErase(int result) {
    CloseMessageBox(2, 1);
    SetNextMode(new ModeStartSelectPlayData());
}
