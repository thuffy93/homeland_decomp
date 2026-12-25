// main.dol 0x800255B4-0x800265A4: the memory card driver. One operation at a
// time (mount, create, write, read, format, error report) runs as a state
// machine in gCardStep; each step function runs it as far as it can
// without waiting and returns -1 while busy, else the CARD result. Also the
// save file's checksum and the system area's icon and banner. Names are
// guesses; the functions and globals other code uses keep their fn_/lbl_
// names.
#include "game/main/mpsStream.h"

// From the SDK's dolphin/card.h.
struct CARDFileInfo {
    /* 0x00 */ s32 chan;
    /* 0x04 */ s32 fileNo;
    /* 0x08 */ s32 offset;
    /* 0x0C */ s32 length;
    /* 0x10 */ u16 iBlock;
    /* 0x12 */ u16 __padding;
};

struct CARDStat {
    /* 0x00 */ char fileName[32];
    /* 0x20 */ u32 length;
    /* 0x24 */ u32 time;
    /* 0x28 */ u8 gameName[4];
    /* 0x2C */ u8 company[2];
    /* 0x2E */ u8 bannerFormat;
    /* 0x2F */ u8 __padding;
    /* 0x30 */ u32 iconAddr;
    /* 0x34 */ u16 iconFormat;
    /* 0x36 */ u16 iconSpeed;
    /* 0x38 */ u32 commentAddr;
    /* 0x3C */ u8 _3C[0x6C - 0x3C];
};

typedef void (*CARDCallback)(s32 chan, s32 result);

#define CARD_RESULT_READY 0
#define CARD_RESULT_BUSY -1
#define CARD_RESULT_WRONGDEVICE -2
#define CARD_RESULT_BROKEN -6

#define CARD_STAT_ICON_NONE 0
#define CARD_STAT_ICON_C8 2
#define CARD_STAT_ICON_MASK 3
#define CARD_STAT_BANNER_C8 2
#define CARD_STAT_BANNER_MASK 3
#define CARD_STAT_ANIM_BOUNCE 4
#define CARD_STAT_ANIM_MASK 4
#define CARD_STAT_SPEED_END 0
#define CARD_STAT_SPEED_SLOW 3
#define CARD_STAT_SPEED_MASK 3

#define CARDSetBannerFormat(stat, f) \
    ((stat)->bannerFormat = (u8)(((stat)->bannerFormat & ~CARD_STAT_BANNER_MASK) | (f)))
#define CARDSetIconAddress(stat, addr) ((stat)->iconAddr = (u32)(addr))
#define CARDSetIconAnim(stat, f) \
    ((stat)->bannerFormat = (u8)(((stat)->bannerFormat & ~CARD_STAT_ANIM_MASK) | (f)))
#define CARDSetIconFormat(stat, n, f) \
    ((stat)->iconFormat = (u16)(((stat)->iconFormat & ~(CARD_STAT_ICON_MASK << (2 * (n)))) | ((f) << (2 * (n)))))
#define CARDSetIconSpeed(stat, n, f) \
    ((stat)->iconSpeed = (u16)(((stat)->iconSpeed & ~(CARD_STAT_SPEED_MASK << (2 * (n)))) | ((f) << (2 * (n)))))
#define CARDSetCommentAddress(stat, addr) ((stat)->commentAddr = (u32)(addr))

extern "C" {
char* strcpy(char* dst, const char* src);
char* strncpy(char* dst, const char* src, unsigned long n);
int strcmp(const char* a, const char* b);
int strncmp(const char* a, const char* b, unsigned long n);
unsigned long strlen(const char* s);
void* memcpy(void* dst, const void* src, unsigned long n);

s32 CARDProbeEx(s32 chan, s32* memSize, s32* sectorSize);
s32 CARDMountAsync(s32 chan, void* workArea, CARDCallback detachCallback, CARDCallback attachCallback);
s32 CARDCheckAsync(s32 chan, CARDCallback callback);
s32 CARDGetSerialNo(s32 chan, u64* serialNo);
s32 CARDFreeBlocks(s32 chan, s32* bytesNotUsed, s32* filesNotUsed);
s32 CARDUnmount(s32 chan);
s32 CARDGetStatus(s32 chan, s32 fileNo, CARDStat* stat);
s32 CARDSetStatusAsync(s32 chan, s32 fileNo, CARDStat* stat, CARDCallback callback);
s32 CARDGetSectorSize(s32 chan, u32* size);
s32 CARDCreateAsync(s32 chan, const char* fileName, u32 size, CARDFileInfo* fileInfo, CARDCallback callback);
s32 CARDOpen(s32 chan, const char* fileName, CARDFileInfo* fileInfo);
s32 CARDFastOpen(s32 chan, s32 fileNo, CARDFileInfo* fileInfo);
s32 CARDClose(CARDFileInfo* fileInfo);
s32 CARDSetAttributesAsync(s32 chan, s32 fileNo, u8 attr, CARDCallback callback);
s32 CARDGetAttributes(s32 chan, s32 fileNo, u8* attr);
s32 CARDWriteAsync(CARDFileInfo* fileInfo, const void* addr, s32 length, s32 offset, CARDCallback callback);
s32 CARDReadAsync(CARDFileInfo* fileInfo, void* addr, s32 length, s32 offset, CARDCallback callback);
s32 CARDFormatAsync(s32 chan, CARDCallback callback);
s32 CARDGetResultCode(s32 chan);

typedef void (*MessageCallback)(void* arg);
// The system message box (system_message_box.cpp).
void ShowConfirmMessageBox(const char* text, int priority, void* arg, MessageCallback cb);
void ShowTimedMessageBox(const char* text, int priority, s16 timer, void* arg, MessageCallback cb);
void CloseMessageBox(int priority, u8 runCallback);
// disc_system.cpp: whether a file belongs to this game.
u8 IsGameDisc(const u8* company, const u8* gameName);
// Save data (save_buffer.cpp, play_time.cpp).
void SaveSectionBeginHook(mpsStream* s);
void SaveSectionEndHook(mpsStream* s);
void LoadSectionBeginHook(mpsStream* s);
void LoadSectionEndHook(mpsStream* s);
// textures_2d.cpp.
void UnpackTexPaletteOnce(void* pal);
// Whether a file is one of ours (REL-side helper in main.dol).
int NETCFGIsConfigFile(u8 attr, CARDStat* stat);

// The error messages (NoticeTexts's .sdata2).
extern const char* const gMsgNoMemoryCard;
extern const char* const gMsgMemoryCardNeedsFormat;
extern const char* const gMsgMemoryCardBroken;
extern const char* const gMsgSaveDataMissingCantSave;
extern const char* const gMsgSaveDataMissingCantLoad;
extern const char* const gMsgNotAMemoryCard;
extern const char* const gMsgMemoryCardSaveFailed;
extern const char* const gMsgMemoryCardLoadFailed;
extern const char* const gMsgAdventureSaved;
extern const char* const gMsgRepairingSaveRecord;

extern u8 gSaveIconTpl[]; // the icon TPL
extern u8 gSaveBannerTpl[]; // the banner TPL
extern const u8 kSaveVersion[0x10];

s32 FindSaveFileNo(const char* fileName);
s32 CardStepResult(u8 async, s32 result);
void OnMemoryCardFormatted(s32 chan, s32 result);
void SetSaveFileCardStat();
void OnCardResultMessageClosed(void* arg);
void StoreSaveChecksum(u8* data, u32 size);
u32 SaveCrc16(const u8* data, u32 size);
}

void SaveClear();

// The card work area: CARDMount DMAs the card's directory and block tables
// into it, so it must be 32-byte aligned (the original is only by placement).
static u8 sWorkArea[0xA000] __attribute__((aligned(32)));
static char sFileName[0x20];
static CARDFileInfo sFileInfo;
static CARDStat sStat;

extern "C" {
s32 gCardChannel; // the channel
s32 gCardStep; // the state
s32 gCardFileNo; // the file number
u64 gCardSerialNo; // the card's serial number
void* gSaveBannerPalette; // the banner
void* gSaveIconPalette; // the icon
s32 gCardResult; // the last asynchronous result
s8 gCardReportSaved;
s8 gCardInGameMode;
s32 gCardFreeBytes; // free bytes
s32 gCardFreeFiles; // free files
u8* gCardBuffer; // the buffer
s32 gCardOffset; // the offset
s32 gCardLength; // the length
s8 gSaveHeaderChanged;  // the system area changed
}

extern "C" void InitMemoryCardDriver() {
    gCardChannel = -1;
    SaveClear();
    gSaveBannerPalette = gSaveBannerTpl;
    gSaveIconPalette = gSaveIconTpl;
    UnpackTexPaletteOnce(gSaveBannerPalette);
    UnpackTexPaletteOnce(gSaveIconPalette);
    gCardReportSaved = 0;
    gCardFileNo = -1;
    gCardFreeBytes = -1;
    gCardFreeFiles = -1;
    gSaveHeaderChanged = 0;
    gCardInGameMode = 0;
}

extern "C" u8 IsMemoryCardReady(s32 chan) {
    return CARDProbeEx(chan, 0, 0) == 0;
}

extern "C" void BeginMemoryCardMount(s32 chan) {
    gCardChannel = chan;
    gCardStep = 9;
}

// Mounts the card.
extern "C" s32 MountMemoryCard() {
    s32 result = CARD_RESULT_BUSY;
    s32 r;
    s32 memSize;
    s32 sectorSize;
    do {
        switch (gCardStep) {
        case 9:
            r = CARDProbeEx(gCardChannel, &memSize, &sectorSize);
            if (r == CARD_RESULT_BUSY) {
                break;
            }
            gCardStep++;
        case 10:
            result = CardStepResult(0, r);
            break;
        case 11:
            CARDMountAsync(gCardChannel, sWorkArea, 0, 0);
            gCardStep++;
        case 12:
        {
            s32 r2 = CardStepResult(1, 0);
            result = r2;
            if (r2 == CARD_RESULT_BROKEN) {
                gCardStep++;
                result = 0;
            }
            break;
        }
        case 13:
            CARDCheckAsync(gCardChannel, 0);
            gCardStep++;
        case 14:
            result = CardStepResult(1, 0);
            break;
        case 15:
            r = CARDGetSerialNo(gCardChannel, &gCardSerialNo);
            gCardStep++;
        case 16:
            result = CardStepResult(0, r);
            break;
        case 17:
            CARDFreeBlocks(gCardChannel, &gCardFreeBytes, &gCardFreeFiles);
            gCardStep++;
        case 18:
            return 0;
        default:
            return -1;
        }
    } while (result == 0);
    return result;
}

extern "C" void UnmountMemoryCard() {
    CARDUnmount(gCardChannel);
}

extern "C" int GetCardFileStatus(s32 fileNo, CARDStat* stat) {
    return CARDGetStatus(gCardChannel, fileNo, stat) == 0 ? 1 : 0;
}

// The number of this game's file named fileName (-1 if none).
extern "C" s32 FindSaveFileNo(const char* fileName) {
    CARDStat stat;
    for (s32 i = 0; i < 127; i++) {
        if (CARDGetStatus(gCardChannel, i, &stat) == 0 && IsGameDisc(stat.company, stat.gameName) &&
            strcmp(fileName, stat.fileName) == 0) {
            return i;
        }
    }
    return -1;
}

extern "C" void BeginSaveFileCreate(const char* fileName, s32 offset, s32 length, u8* buffer) {
    gCardStep = 19;
    strcpy(sFileName, fileName);
    gCardOffset = offset;
    gCardLength = length;
    gCardBuffer = buffer;
}

// Polls the pending async card call; on success the state machine moves on.
static inline s32 PollAsyncStep() { return CardStepResult(1, 0); }

// Creates the file and writes its system area.
extern "C" s32 CreateSaveFile() {
    s32 result;
    u32 sectorSize;
    do {
        switch (gCardStep) {
        case 19:
            result = CARDGetSectorSize(gCardChannel, &sectorSize);
            if (result != 0) {
                break;
            }
            if (sectorSize != 0x2000) {
                result = CARD_RESULT_WRONGDEVICE;
                break;
            }
            CARDCreateAsync(gCardChannel, sFileName, 0x3A000, &sFileInfo, 0);
            gCardStep++;
        case 20:
            result = PollAsyncStep();
            break;
        case 21:
            result = CARDOpen(gCardChannel, sFileName, &sFileInfo);
            if (result != 0) {
                break;
            }
            CARDSetAttributesAsync(gCardChannel, sFileInfo.fileNo, 0xC, 0);
            gCardStep++;
            break;
        case 22:
            result = PollAsyncStep();
            break;
        case 23:
            result = CARDGetStatus(gCardChannel, sFileInfo.fileNo, &sStat);
            if (result != 0) {
                break;
            }
            gCardStep++;
        case 24:
            StoreSaveChecksum(gCardBuffer, 0x6000);
            CARDWriteAsync(&sFileInfo, gCardBuffer, gCardLength, gCardOffset, 0);
            gCardStep++;
        case 25:
            result = PollAsyncStep();
            break;
        case 26:
            SetSaveFileCardStat();
            CARDSetStatusAsync(gCardChannel, sFileInfo.fileNo, &sStat, 0);
            gCardStep++;
        case 27:
            result = PollAsyncStep();
            break;
        case 28:
            CARDClose(&sFileInfo);
            gCardStep++;
        case 29:
            return 0;
        default:
            return -1;
        }
    } while (result == 0);
    return result;
}

extern "C" void BeginSaveFileWrite(const char* fileName, s32 offset, s32 length, u8* buffer) {
    gCardStep = 30;
    strcpy(sFileName, fileName);
    gCardOffset = offset;
    gCardLength = length;
    gCardBuffer = buffer;
}

// Writes to the file.
extern "C" s32 WriteSaveFile() {
    s32 result;
    do {
        switch (gCardStep) {
        case 30:
            result = CARDOpen(gCardChannel, sFileName, &sFileInfo);
            if (result != 0) {
                break;
            }
            gCardStep++;
        case 31:
            result = CardStepResult(1, 0);
            break;
        case 32:
            CARDWriteAsync(&sFileInfo, gCardBuffer, gCardLength, gCardOffset, 0);
            gCardStep++;
        case 33:
            result = CardStepResult(1, 0);
            break;
        case 34:
            CARDClose(&sFileInfo);
            return 0;
        default:
            return -1;
        }
    } while (result == 0);
    return result;
}

extern "C" void BeginSaveFileRead(const char* fileName, s32 offset, s32 length, u8* buffer) {
    gCardFileNo = FindSaveFileNo(fileName);
    gCardStep = 35;
    gCardOffset = offset;
    gCardLength = length;
    gCardBuffer = buffer;
    gCardResult = 0;
}

extern "C" void BeginCardFileReadByNo(u16 fileNo, s32 offset, s32 length, u8* buffer) {
    gCardFileNo = fileNo;
    gCardStep = 35;
    gCardOffset = offset;
    gCardLength = length;
    gCardBuffer = buffer;
}

// Reads from the file.
extern "C" s32 ReadSaveFile() {
    s32 result;
    do {
        switch (gCardStep) {
        case 35:
            result = CARDFastOpen(gCardChannel, gCardFileNo, &sFileInfo);
            if (result != 0) {
                break;
            }
            gCardStep++;
        case 36:
            result = CARDGetStatus(gCardChannel, sFileInfo.fileNo, &sStat);
            if (result != 0) {
                break;
            }
            gCardStep++;
        case 37:
            CARDReadAsync(&sFileInfo, gCardBuffer, gCardLength, gCardOffset, 0);
            gCardStep++;
        case 38:
            result = CardStepResult(1, 0);
            break;
        case 39:
            CARDClose(&sFileInfo);
        case 40:
        default:
            return 0;
        }
    } while (result == 0);
    return result;
}

extern "C" void BeginMemoryCardFormat() {
    gCardStep = 41;
}

// Formats the card.
extern "C" s32 FormatMemoryCard() {
    s32 result = CARD_RESULT_BUSY;
    do {
        switch (gCardStep) {
        case 41:
            result = CARDFormatAsync(gCardChannel, OnMemoryCardFormatted);
            gCardStep++;
            break;
        case 42:
            break;
        case 43:
            gCardStep = 0;
            return 0;
        case 44:
            gCardStep = 0;
            return CARD_RESULT_BROKEN;
        default:
            return 0;
        }
    } while (result == 0);
    return result;
}

extern "C" void OnMemoryCardFormatted(s32 chan, s32 result) {
    gCardStep = result == 0 ? 43 : 44;
}

// The result of a step: with async, the result of the pending operation.
// Moves to the next state on success.
extern "C" s32 CardStepResult(u8 async, s32 result) {
    if (async == 1) {
        result = CARDGetResultCode(gCardChannel);
    }
    if (result == 0) {
        gCardStep++;
    }
    return result;
}

// Whether there is room for a new file of the given size.
extern "C" int HasRoomForSaveFile(s32 bytes) {
    if (gCardFreeBytes < bytes) {
        return 0;
    }
    return gCardFreeFiles >= 1 ? 1 : 0;
}

struct TEXHeader {
    u16 height;
    u16 width;
    u32 format;
    void* data;
};

struct TEXDescriptor {
    TEXHeader* textureHeader;
    void* clutHeader;
};

struct TEXPalette {
    u32 versionNumber;
    u32 numDescriptors;
    TEXDescriptor* descriptorArray;
};

// The system area at the start of the save file.
struct SaveHeader {
    /* 0x0000 */ char mTitle[0x20];
    /* 0x0020 */ char mComment[0x20];
    /* 0x0040 */ u8 mIcon[0x1800];
    /* 0x1840 */ u8 mBanner[0x800];
    /* 0x2040 */ u8 _2040[0x5840 - 0x2040];
    /* 0x5840 */ u8 mVersion[0x10];
    /* 0x5850 */ char mComment2[0x20];
};

// Fills in the save file's system area: the titles, icon and banner.
extern "C" void FillSaveHeader(const char* title, const char* comment, SaveHeader* data) {
    char buf[0x30];
    strncpy(data->mTitle, title, 0x1F);
    data->mTitle[0x1F] = 0;
    strcpy(buf, comment);
    gSaveHeaderChanged = strncmp(data->mComment, buf, strlen(buf) + 1) != 0;
    strcpy(data->mComment, buf);
    strncpy(data->mComment2, data->mComment, 0x20);
    memcpy(data->mIcon, ((TEXPalette*)gSaveIconPalette)->descriptorArray->textureHeader->data, 0x1800);
    memcpy(data->mBanner, ((TEXPalette*)gSaveBannerPalette)->descriptorArray->textureHeader->data, 0x800);
    memcpy(data->mVersion, kSaveVersion, 0x10);
}

extern "C" void SetSaveFileCardStat() {
    int i;
    CARDSetCommentAddress(&sStat, 0);
    CARDSetBannerFormat(&sStat, CARD_STAT_BANNER_C8);
    CARDSetIconAddress(&sStat, 0x40);
    CARDSetIconAnim(&sStat, CARD_STAT_ANIM_BOUNCE);
    for (i = 0; i < 1; i++) {
        CARDSetIconFormat(&sStat, i, CARD_STAT_ICON_C8);
        CARDSetIconSpeed(&sStat, i, CARD_STAT_SPEED_SLOW);
    }
    CARDSetIconFormat(&sStat, i, CARD_STAT_ICON_NONE);
    CARDSetIconSpeed(&sStat, i, CARD_STAT_SPEED_END);
}

extern "C" void BeginCardResultReport(s32 result) {
    gCardResult = result;
    gCardStep = 53;
}

// Reports the result of an operation in the message box.
extern "C" s32 ReportCardResult(u8 saving) {
    s32 result = -1;
    u8 wait = 1;
    u8 failed = gCardReportSaved != 0;
    const char* text;
    switch (gCardStep) {
    case 53:
        switch (gCardResult) {
        case -3:
            text = gMsgNoMemoryCard;
            break;
        case -4:
            if (saving) {
                text = gMsgSaveDataMissingCantSave;
            } else {
                text = gMsgSaveDataMissingCantLoad;
            }
            break;
        case -13:
        case -6:
            if (gCardInGameMode) {
                gCardResult = -4;
                text = gMsgSaveDataMissingCantSave;
            } else {
                text = gMsgMemoryCardNeedsFormat;
            }
            break;
        case -5:
            text = gMsgMemoryCardBroken;
            break;
        case -2:
            text = gMsgNotAMemoryCard;
            break;
        case 0:
            if (failed && saving) {
                text = gMsgAdventureSaved;
                wait = 0;
                break;
            }
            CloseMessageBox(2, 1);
            gCardStep = 55;
            return 0;
        case -127:
            text = 0;
            result = -127;
            break;
        case -126:
            text = 0;
            result = -126;
            break;
        case -124:
            text = gMsgRepairingSaveRecord;
            break;
        default:
            if (saving) {
                text = gMsgMemoryCardSaveFailed;
            } else {
                text = gMsgMemoryCardLoadFailed;
            }
            break;
        }
        if (text) {
            if (wait) {
                ShowConfirmMessageBox(text, 2, 0, OnCardResultMessageClosed);
            } else {
                ShowTimedMessageBox(text, 2, 30, 0, OnCardResultMessageClosed);
            }
        }
        gCardStep = 54;
        break;
    case 54:
        break;
    default:
        return 0;
    }
    return result;
}

extern "C" void OnCardResultMessageClosed(void* arg) {
    gCardStep = 55;
}

// The first file that NETCFGIsConfigFile accepts (-1 if none).
extern "C" s32 FindNetConfigFile() {
    s32 result = -1;
    for (s32 i = 0; i < 127; i++) {
        CARDStat stat;
        u8 attr;
        CARDGetStatus(gCardChannel, i, &stat);
        CARDGetAttributes(gCardChannel, i, &attr);
        if (NETCFGIsConfigFile(attr, &stat)) {
            result = i;
            break;
        }
    }
    return result;
}

extern "C" void SaveSectionBegin(mpsStream* s) {
    SaveSectionBeginHook(s);
}

extern "C" void SaveSectionEnd(mpsStream* s) {
    s->WriteU32(s->mCur - s->mBegin);
    SaveSectionEndHook(s);
}

extern "C" void LoadSectionBegin(mpsStream* s) {
    LoadSectionBeginHook(s);
}

extern "C" u8 LoadSectionEnd(mpsStream* s) {
    u32 size = s->mCur - s->mBegin;
    u32 stored;
    s->ReadU32(&stored);
    if (stored != size) {
        return 0;
    }
    LoadSectionEndHook(s);
    return 1;
}

// Stores the checksum in the last two bytes of data.
extern "C" void StoreSaveChecksum(u8* data, u32 size) {
    u8* end = data + size;
    end[-2] = 0;
    end[-1] = 0;
    u32 sum = SaveCrc16(data, size);
    end[-2] = sum >> 8;
    end[-1] = sum;
}

extern "C" u8 IsSaveChecksumValid(const u8* data, u32 size) {
    return (u16)SaveCrc16(data, size) == 0;
}

// A 16-bit CRC (polynomial 0x1021).
extern "C" u32 SaveCrc16(const u8* data, u32 size) {
    u32 crc = 0;
    for (u32 i = 0; i < size; i++) {
        crc |= *data++;
        for (s8 bit = 0; bit < 8; bit++) {
            crc <<= 1;
            if (crc & 0x1000000) {
                crc ^= 0x102100;
            }
        }
    }
    return (crc >> 8) & 0xFFFF;
}
