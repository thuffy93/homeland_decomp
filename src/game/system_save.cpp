// main.dol 0x80005D38-0x8000713C: the system save data: the player's name,
// options, money, the current world, the game and server settings, the
// stat log, the network settings, play time and the flag sets of unlocked
// figures and accessories, with their memory card save and load. Everything
// is global (the REL code reads it all), so the address names are kept.
#include "game/main/mpsStream.h"

// The memory card's write cursor (msg_writer.cpp; ManualMsgSender.h has the
// full class). The copy constructor is user-declared: an implicit one would
// move its callers to the end of the file.
class MsgWriter {
public:
    MsgWriter(const MsgWriter& o) : mBegin(o.mBegin), mCur(o.mCur), mEnd(o.mEnd) {}
    ~MsgWriter();

    /* 0x0 */ u8* mBegin;
    /* 0x4 */ u8* mCur;
    /* 0x8 */ u8* mEnd;
};

typedef void (*CardCallback)(int result);

int GetModeIndex(); // mode_loop.cpp

extern "C" {
void* memset(void* dst, int c, unsigned long n);
char* strcpy(char* dst, const char* src);
s32 EXIGetType(s32 chan, u32 dev, u32* type);
void ResetKtieHistory();
void ReadKtieHistory(mpsStream* s); // KtieEditor data
void WriteKtieHistory(mpsStream* s);
u32 RandomTimeSeed(void* rng);
s8 LoginVersionByte();
void fn_80028354();
void fn_8002836C(char* name);
// Reads size raw bytes (MemReader.cpp).
void StreamReadRaw(mpsStream* s, void* out, u32 size);
void StreamReadU8s(mpsStream* s, void* out, u32 size);
// Memory card front end (memory_card.cpp).
MsgWriter MemoryCardBeginCreate(const char* title, const char* name);
void MemoryCardCreateSave(const char* name, void (*cb)(int));
MsgWriter MemoryCardBeginSave(const char* title, const char* name);
void MemoryCardStartSave(const char* name, void (*cb)(int));
void MemoryCardStartLoad(const char* name, int slot, void (*cb)(int, mpsStream*));
void MemoryCardStartNetConfigLoad(void (*cb)(int, int));
// Save data chunks (memory_card_driver.cpp).
void SaveSectionBegin(mpsStream* s, const char* name);
void SaveSectionEnd(mpsStream* s);
void LoadSectionBegin(mpsStream* s, const char* name);
u8 LoadSectionEnd(mpsStream* s);

extern const char gSaveFileTitle[]; // the save file's title
extern u8 gRandom[];         // the game's random generator
extern s8 gCardReportSaved;           // a successful save shows "Adventure has been saved"
}

// A world entry (world_entry.cpp).
class WorldEntry {
public:
    WorldEntry() { Clear(); }
    void Clear() {
        mName[0] = 0;
        mWorld = -1;
        mOwner[0] = 0;
        mServer = 0;
        mToken = 0;
        mFigure = 0xFF;
        mUnsaved = 0;
    }
    void Write(mpsStream* stream);
    void Read(mpsStream* stream);

    /* 0x00 */ char mName[0x10];
    /* 0x10 */ s32 mWorld;
    /* 0x14 */ char mOwner[0x10];
    /* 0x24 */ u32 mServer;
    /* 0x28 */ u8 _28[4];
    /* 0x2C */ u16 mToken;
    /* 0x2E */ u8 mFigure;
    /* 0x2F */ s8 mUnsaved;
};

// A pending master-server request (ms_pending_request.cpp).
struct PendingRequest;
extern "C" {
void SetPendingRequest(PendingRequest* p, WorldEntry* src);
void ClearPendingRequest(PendingRequest* p);
void WritePendingRequest(PendingRequest* p, mpsStream* stream);
void ReadPendingRequest(PendingRequest* p, mpsStream* stream);
}
struct PendingRequest {
    PendingRequest() { ClearPendingRequest(this); }

    /* 0x0 */ s32 mId;
    /* 0x4 */ u16 mValue;
};

// settings_block.cpp.
class GameSettings {
public:
    GameSettings();
    void Clear();
    void Write(mpsStream* stream);
    void Read(mpsStream* stream);

    /* 0x00 */ u8 mBlock[0x80];
    /* 0x80 */ s8 m80;
    /* 0x81 */ s8 mInProgress;
};

// stat_log.cpp.
class StatLog {
public:
    StatLog();
    void Write(mpsStream* stream);
    void Read(mpsStream* stream);

    /* 0x000 */ u8 _000[0x124];
};
extern "C" void ClearStatLog(StatLog* log); // clear

// random_id.cpp.
class GameId {
public:
    GameId() { Clear(); }
    void Clear();
    void Generate();
    void ClearCount();
    void Write(mpsStream* stream);
    void Read(mpsStream* stream);

    /* 0x0 */ u32 mId;
    /* 0x4 */ u32 mCount;
};

// net_settings.cpp.
class NetSettings {
public:
    NetSettings();
    void Clear();
    void Load(int a);

    /* 0x000 */ u8 _000[0x428];
};

// play_time.cpp.
class PlayTime {
public:
    PlayTime();
    void Reset();
    void Read(mpsStream* stream);
    void Write(mpsStream* stream);

    /* 0x00 */ u8 _00[0x18];
};

// Unknown (0x28 bytes, saved as a block).
struct SaveBlock28 {
    void Reset() {
        mRange = 0;
        mPlayers = 0;
        mElapsed = 0;
        mPassword = 0;
        mPriority = 0;
        mVersion = LoginVersionByte();
        mLocation = 0;
        mName = 0;
    }

    /* 0x00 */ u32 mRange;
    /* 0x04 */ u32 mPlayers;
    /* 0x08 */ u32 mElapsed;
    /* 0x0C */ u32 mPassword;
    /* 0x10 */ u32 mPriority;
    /* 0x14 */ int mVersion;
    /* 0x18 */ u16 mLocation;
    /* 0x1A */ u8 mName;
    /* 0x1B */ u8 _1B[0x28 - 0x1B];
};

// Sets of flags (a template would move every function using them to the
// end of the file).
#define FLAG_SET(Name, N)                                                     \
    struct Name {                                                             \
        Name() { Clear(); }                                                   \
        void Clear() {                                                        \
            for (int i = sizeof(mBits) - 1; i >= 0; i--) {                    \
                mBits[i] = 0;                                                 \
            }                                                                 \
        }                                                                     \
        int Test(u32 i) {                                                     \
            if (i >= N) {                                                     \
                while (true) {}                                               \
            }                                                                 \
            return ((1 << (i & 7)) & mBits[i >> 3]) ? 1 : 0;                  \
        }                                                                     \
        void Set(u32 i) {                                                     \
            if (i >= N) {                                                     \
                while (true) {}                                               \
            }                                                                 \
            mBits[i >> 3] |= 1 << (i & 7);                                    \
        }                                                                     \
                                                                              \
        s8 mBits[(N + 7) / 8];                                                \
    };

FLAG_SET(FlagSet15, 15)
FLAG_SET(FlagSet24, 24)
FLAG_SET(FlagSet60, 60)

static u8 sUnused[0x24];

extern "C" {
u16 gSavedPlayerKind;
// Offline; volatile: every read reloads it (MarkGameInProgress, and
// FrameSystemMessage::Draw in FrameSystemMessage.cpp).
volatile int gNotFirstPlay;
u8 gOnlineGameInProgress;
u8 gOfflineGameInProgress;
int gSoloWorldFigure;
int gClearPoints; // the clear points
int gMostClearPoints; // most money held
int gGuidanceCount;
int gSavedAccountId; // the saved account ID
u32 gSaveRandomSeed;
WorldEntry gJoinedWorld;
PendingRequest gPendingWorldLeave;
u8 gDirectIp; // direct IP mode
GameSettings gHostedWorld;
StatLog gStatLog;
GameId gDirectIpLogin;
int gPickedFigure;
int gWornAccessories[4];
NetSettings gNetSettings;
PlayTime gSavePlayTime;
SaveBlock28 gWorldFilter;
char gSaveFileName[0x20]; // the save file name
char gSavedPlayerName[0x10]; // the player's name
u8 gSavedAccountKey[0x10];
FlagSet24 gLearnedGodTechniques;
FlagSet60 gOwnedAccessories;
FlagSet60 gUnlockedAccessories;
FlagSet15 gOwnedFigures;
FlagSet15 gUnlockedFigures;
s8 gPlayerNameChanged;
s8 gAloneStartDone;
u8 gStoryProgress;
u8 lbl_804D6DF9;
u8 gGodMapOverlayFlags;
s8 gGodMusicOn;
u8 gGodVolumeSetting;
s8 gGodRumbleOn;
s8 gBattleZoomOn;
s8 gRememberTechniqueCursor;
u8 gMusicVolumeSetting;
u8 gSoundEffectsVolumeSetting;
u8 gBindPermission;
CardCallback gSystemSaveCallback;

void InitSystemSave();
void ResetSystemSave();
void ResetSystemSaveAndKeyboard();
void SetNotFirstPlay();
void SetFirstPlay();
s32 GetOwnAccountId();
void SetDirectIpMode(int direct);
void LeaveSavedWorld();
void ApplyClearRewards(int a, int b, int c, int d, int e);
void CreateSystemSave(const char* name, CardCallback cb);
void OnSystemSaveCreated(int result);
void LoadSystemSave(CardCallback cb);
void OnSystemSaveLoaded(int result, mpsStream* s);
void StoreSystemSave(CardCallback cb);
void OnSystemSaveStored(int result);
void WriteSystemSave(mpsStream* s);
u8 ReadSystemSave(mpsStream* s);
void SetClearPoints(int money);
void AddClearPoints(int delta);
void AddGuidanceCount(int delta);
void SetSaveFileName(const char* name);
void SetSavedPlayerName(const char* name);
WorldEntry* GetJoinedWorldEntry();
void ChangeSavedPlayerName(const char* name);
int GetLocalFellowId();
void MarkGameInProgress();
void ClearWornAccessories();
int IsAccessoryOwned(u32 i);
void SetAccessoryOwned(u32 i);
int IsAccessoryUnlocked(u32 i);
void GrantAccessory(int i);
int IsFigureOwned(u32 i);
void SetFigureOwned(u32 i);
int IsFigureUnlocked(u32 i);
void UnlockFigure(int i);
int IsGodTechniqueLearned(u32 i);
void LearnGodTechnique(u32 i);
int HasBroadbandAdapter();
void LoadCardNetConfig(CardCallback cb);
void OnCardNetConfigLoaded(int result, int a);
}

static inline int IsDirectIPMode() {
    return gDirectIp;
}

static inline void ClearWorld() {
    gJoinedWorld.Clear();
    ClearPendingRequest(&gPendingWorldLeave);
    gHostedWorld.Clear();
    ClearStatLog(&gStatLog);
}

extern "C" void InitSystemSave() {
    ResetSystemSave();
    fn_80028354();
}

extern "C" void ResetSystemSave() {
    gSaveFileName[0] = 0;
    gSavedPlayerName[0] = 0;
    gPlayerNameChanged = 0;
    gSavedPlayerKind = 0;
    gNotFirstPlay = 1;
    gOnlineGameInProgress = 0;
    gOfflineGameInProgress = 0;
    gSoloWorldFigure = 0xFF;
    gAloneStartDone = 0;
    gStoryProgress = 0;
    lbl_804D6DF9 = 0;
    gSystemSaveCallback = 0;
    gClearPoints = 0;
    gMostClearPoints = 0;
    gGuidanceCount = 0;
    gSavedAccountId = -1;
    memset(gSavedAccountKey, 0, sizeof(gSavedAccountKey));
    gSaveRandomSeed = 0;
    ClearWorld();
    gGodMapOverlayFlags = 0xFF;
    gDirectIp = 0;
    gDirectIpLogin.ClearCount();
    gOwnedFigures.Clear();
    ClearWornAccessories();
    gOwnedAccessories.Clear();
    gUnlockedAccessories.Clear();
    gUnlockedFigures.Clear();
    gLearnedGodTechniques.Clear();
    gNetSettings.Clear();
    gBattleZoomOn = 1;
    gRememberTechniqueCursor = 0;
    gMusicVolumeSetting = 80;
    gSoundEffectsVolumeSetting = 80;
    gBindPermission = 0;
    gGodMusicOn = 1;
    gGodVolumeSetting = 80;
    gGodRumbleOn = 1;
    gSavePlayTime.Reset();
    gWorldFilter.Reset();
}

extern "C" void ResetSystemSaveAndKeyboard() {
    ResetSystemSave();
    ResetKtieHistory();
}

extern "C" void SetNotFirstPlay() {
    gNotFirstPlay = 1;
}

extern "C" void SetFirstPlay() {
    gNotFirstPlay = 0;
}

extern "C" s32 GetOwnAccountId() {
    if (GetModeIndex() == 1) {
        return 0;
    }
    return !IsDirectIPMode() ? gSavedAccountId : gDirectIpLogin.mId;
}

extern "C" void SetDirectIpMode(int direct) {
    if (gDirectIp != direct) {
        gDirectIp = direct;
        ClearWorld();
    }
}

extern "C" void LeaveSavedWorld() {
    if (!gJoinedWorld.mName[0]) {
        while (true) {}
    }
    if (IsDirectIPMode() == 0) {
        SetPendingRequest(&gPendingWorldLeave, &gJoinedWorld);
    }
    gJoinedWorld.Clear();
}

extern "C" void ApplyClearRewards(int a, int b, int c, int d, int e) {
    if (!(a == 1 || a == 2)) {
        while (true) {}
    }
    if (b == 0 || b == 14) {
        gStoryProgress = 100;
    }
    AddClearPoints(c);
    if (a == 1) {
        gOfflineGameInProgress = 0;
        gSoloWorldFigure = 0xFF;
    } else {
        gJoinedWorld.Clear();
        ClearPendingRequest(&gPendingWorldLeave);
    }
    UnlockFigure(d);
    GrantAccessory(e);
}

extern "C" void CreateSystemSave(const char* name, CardCallback cb) {
    MsgWriter w = MemoryCardBeginCreate(gSaveFileTitle, gSavedPlayerName);
    WriteSystemSave((mpsStream*)&w);
    MemoryCardCreateSave(name, OnSystemSaveCreated);
    gSystemSaveCallback = cb;
    gCardReportSaved = 1;
    gSaveRandomSeed = RandomTimeSeed(gRandom);
    gDirectIpLogin.Generate();
    gSavePlayTime.Reset();
}

extern "C" void OnSystemSaveCreated(int result) {
    if (gSystemSaveCallback) {
        gSystemSaveCallback(result);
        gSystemSaveCallback = 0;
    }
}

extern "C" void LoadSystemSave(CardCallback cb) {
    MemoryCardStartLoad(gSaveFileName, 0, OnSystemSaveLoaded);
    gSystemSaveCallback = cb;
    gCardReportSaved = 1;
}

extern "C" void OnSystemSaveLoaded(int result, mpsStream* s) {
    if (result == 0 && !ReadSystemSave(s)) {
        result = -0x7F;
    }
    if (gSystemSaveCallback) {
        gSystemSaveCallback(result);
        gSystemSaveCallback = 0;
    }
}

extern "C" void StoreSystemSave(CardCallback cb) {
    if (gJoinedWorld.mName[0] && gJoinedWorld.mUnsaved) {
        while (true) {}
    }
    MsgWriter w = MemoryCardBeginSave(gSaveFileTitle, gSavedPlayerName);
    WriteSystemSave((mpsStream*)&w);
    if (cb) {
        gCardReportSaved = 1;
    }
    MemoryCardStartSave(gSaveFileName, OnSystemSaveStored);
    gSystemSaveCallback = cb;
}

extern "C" void OnSystemSaveStored(int result) {
    if (gSystemSaveCallback) {
        gSystemSaveCallback(result);
        gSystemSaveCallback = 0;
    }
}

extern "C" void WriteSystemSave(mpsStream* s) {
    fn_8002836C(gSavedPlayerName);
    SaveSectionBegin(s, "System");
    s->WriteData(gSavedPlayerName, 13);
    s->WriteS8(gPlayerNameChanged);
    s->WriteS16(gSavedPlayerKind);
    s->WriteU8(gNotFirstPlay);
    s->WriteS8(gOnlineGameInProgress);
    s->WriteS8(gOfflineGameInProgress);
    s->WriteU8(gSoloWorldFigure);
    s->WriteS8(gAloneStartDone);
    s->WriteU8(gStoryProgress);
    s->WriteU8(lbl_804D6DF9);
    s->WriteU32(gClearPoints);
    s->WriteU32(gMostClearPoints);
    s->WriteU32(gGuidanceCount);
    s->WriteU32(gSavedAccountId);
    s->WriteData(gSavedAccountKey, 0x10);
    s->WriteU32(gSaveRandomSeed);
    s->WriteData(&gWorldFilter, sizeof(gWorldFilter));
    SaveSectionEnd(s);
    SaveSectionBegin(s, "ClientPlay");
    gJoinedWorld.Write(s);
    WritePendingRequest(&gPendingWorldLeave, s);
    SaveSectionEnd(s);
    SaveSectionBegin(s, "ServerPlay");
    gHostedWorld.Write(s);
    gStatLog.Write(s);
    s->WriteU8(gGodMapOverlayFlags);
    SaveSectionEnd(s);
    SaveSectionBegin(s, "OnlineConnect");
    s->WriteU8(gDirectIp);
    gDirectIpLogin.Write(s);
    SaveSectionEnd(s);
    SaveSectionBegin(s, "KtieEditor");
    WriteKtieHistory(s);
    SaveSectionEnd(s);
    SaveSectionBegin(s, "FiguresAccessories");
    s->WriteData(&gOwnedFigures, sizeof(gOwnedFigures));
    s->WriteData(&gOwnedAccessories, sizeof(gOwnedAccessories));
    s->WriteData(&gUnlockedFigures, sizeof(gUnlockedFigures));
    s->WriteData(&gUnlockedAccessories, sizeof(gUnlockedAccessories));
    s->WriteData(&gLearnedGodTechniques, sizeof(gLearnedGodTechniques));
    SaveSectionEnd(s);
    SaveSectionBegin(s, "Config");
    s->WriteS8(gBattleZoomOn);
    s->WriteS8(gRememberTechniqueCursor);
    s->WriteU8(gMusicVolumeSetting);
    s->WriteU8(gSoundEffectsVolumeSetting);
    s->WriteU8(gBindPermission);
    s->WriteS8(gGodMusicOn);
    s->WriteU8(gGodVolumeSetting);
    s->WriteS8(gGodRumbleOn);
    gSavePlayTime.Write(s);
    SaveSectionEnd(s);
}

extern "C" u8 ReadSystemSave(mpsStream* s) {
    LoadSectionBegin(s, "System");
    StreamReadRaw(s, gSavedPlayerName, 13);
    s->ReadS8(&gPlayerNameChanged);
    s->ReadU16(&gSavedPlayerKind);
    u8 offline;
    s->ReadU8(&offline);
    gNotFirstPlay = offline;
    s->ReadS8((s8*)&gOnlineGameInProgress);
    s->ReadS8((s8*)&gOfflineGameInProgress);
    u8 v;
    s->ReadU8(&v);
    gSoloWorldFigure = v;
    s->ReadS8(&gAloneStartDone);
    s->ReadU8(&gStoryProgress);
    s->ReadU8(&lbl_804D6DF9);
    s->ReadU32((u32*)&gClearPoints);
    s->ReadU32((u32*)&gMostClearPoints);
    s->ReadU32((u32*)&gGuidanceCount);
    s->ReadU32((u32*)&gSavedAccountId);
    StreamReadU8s(s, gSavedAccountKey, 0x10);
    s->ReadU32(&gSaveRandomSeed);
    StreamReadRaw(s, &gWorldFilter, sizeof(gWorldFilter));
    if (!LoadSectionEnd(s)) {
        return 0;
    }
    LoadSectionBegin(s, "ClientPlay");
    gJoinedWorld.Read(s);
    ReadPendingRequest(&gPendingWorldLeave, s);
    LoadSectionEnd(s);
    LoadSectionBegin(s, "ServerPlay");
    gHostedWorld.Read(s);
    gStatLog.Read(s);
    s->ReadU8(&gGodMapOverlayFlags);
    LoadSectionEnd(s);
    LoadSectionBegin(s, "OnlineConnect");
    s->ReadU8(&gDirectIp);
    gDirectIpLogin.Read(s);
    LoadSectionEnd(s);
    LoadSectionBegin(s, "KtieEditor");
    ReadKtieHistory(s);
    if (!LoadSectionEnd(s)) {
        return 0;
    }
    LoadSectionBegin(s, "FiguresAccessories");
    StreamReadRaw(s, &gOwnedFigures, sizeof(gOwnedFigures));
    StreamReadRaw(s, &gOwnedAccessories, sizeof(gOwnedAccessories));
    StreamReadRaw(s, &gUnlockedFigures, sizeof(gUnlockedFigures));
    StreamReadRaw(s, &gUnlockedAccessories, sizeof(gUnlockedAccessories));
    StreamReadRaw(s, &gLearnedGodTechniques, sizeof(gLearnedGodTechniques));
    if (!LoadSectionEnd(s)) {
        return 0;
    }
    LoadSectionBegin(s, "Config");
    s->ReadS8(&gBattleZoomOn);
    s->ReadS8(&gRememberTechniqueCursor);
    s->ReadU8(&gMusicVolumeSetting);
    s->ReadU8(&gSoundEffectsVolumeSetting);
    s->ReadU8(&gBindPermission);
    s->ReadS8(&gGodMusicOn);
    s->ReadU8(&gGodVolumeSetting);
    s->ReadS8(&gGodRumbleOn);
    gSavePlayTime.Read(s);
    if (!LoadSectionEnd(s)) {
        return 0;
    }
    fn_8002836C(gSavedPlayerName);
    return 1;
}

extern "C" void SetClearPoints(int money) {
    gClearPoints = money;
    if (money < 0) {
        gClearPoints = 0;
    }
    if (gClearPoints > 999999) {
        gClearPoints = 999999;
    }
    if (gMostClearPoints < gClearPoints) {
        gMostClearPoints = gClearPoints;
    }
}

extern "C" void AddClearPoints(int delta) {
    gClearPoints += delta;
    if (gClearPoints < 0) {
        gClearPoints = 0;
    }
    if (gClearPoints > 999999) {
        gClearPoints = 999999;
    }
    if (gMostClearPoints < gClearPoints) {
        gMostClearPoints = gClearPoints;
    }
}

extern "C" void AddGuidanceCount(int delta) {
    gGuidanceCount += delta;
    if (gGuidanceCount < 0) {
        gGuidanceCount = 0;
    } else if (gGuidanceCount > 99999) {
        gGuidanceCount = 99999;
    }
}

extern "C" void SetSaveFileName(const char* name) {
    strcpy(gSaveFileName, name);
}

extern "C" void SetSavedPlayerName(const char* name) {
    strcpy(gSavedPlayerName, name);
}

extern "C" WorldEntry* GetJoinedWorldEntry() {
    if (!gJoinedWorld.mName[0]) {
        while (true) {}
    }
    if (GetModeIndex() != 2) {
        while (true) {}
    }
    return &gJoinedWorld;
}

extern "C" void ChangeSavedPlayerName(const char* name) {
    strcpy(gSavedPlayerName, name);
    gPlayerNameChanged = 1;
}

extern "C" int GetLocalFellowId() {
    int n = 15;
    if (gSavedPlayerKind == 15) {
        n = 16;
    }
    return n;
}

extern "C" void MarkGameInProgress() {
    if (gNotFirstPlay == 0) {
        gOnlineGameInProgress = 1;
    }
    if (gNotFirstPlay != 0) {
        gOfflineGameInProgress = 1;
    }
}

extern "C" void ClearWornAccessories() {
    gPickedFigure = 0xFF;
    for (int i = 0; i < 4; i++) {
        gWornAccessories[i] = 0xFF;
    }
}

extern "C" int IsAccessoryOwned(u32 i) {
    return gOwnedAccessories.Test(i);
}

extern "C" void SetAccessoryOwned(u32 i) {
    gOwnedAccessories.Set(i);
}

extern "C" int IsAccessoryUnlocked(u32 i) {
    return gUnlockedAccessories.Test(i);
}

extern "C" void GrantAccessory(int i) {
    if (i == 0xFF) {
        return;
    }
    gUnlockedAccessories.Set(i);
    gOwnedAccessories.Set(i);
}

extern "C" int IsFigureOwned(u32 i) {
    return gOwnedFigures.Test(i);
}

extern "C" void SetFigureOwned(u32 i) {
    gOwnedFigures.Set(i);
}

extern "C" int IsFigureUnlocked(u32 i) {
    return gUnlockedFigures.Test(i);
}

extern "C" void UnlockFigure(int i) {
    if (i == 0xFF) {
        return;
    }
    gUnlockedFigures.Set(i);
}

extern "C" int IsGodTechniqueLearned(u32 i) {
    return gLearnedGodTechniques.Test(i);
}

extern "C" void LearnGodTechnique(u32 i) {
    gLearnedGodTechniques.Set(i);
}

extern "C" int HasBroadbandAdapter() {
    u32 type;
    if (EXIGetType(0, 2, &type)) {
        return type == 0x04020200 ? 1 : 0;
    }
    return 0;
}

extern "C" void LoadCardNetConfig(CardCallback cb) {
    MemoryCardStartNetConfigLoad(OnCardNetConfigLoaded);
    gSystemSaveCallback = cb;
}

extern "C" void OnCardNetConfigLoaded(int result, int a) {
    if (result == 0) {
        gNetSettings.Load(a);
    } else {
        gNetSettings.Clear();
    }
    if (gSystemSaveCallback) {
        gSystemSaveCallback(result);
        gSystemSaveCallback = 0;
    }
}
