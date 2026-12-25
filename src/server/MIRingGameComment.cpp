// The god's game settings (server): a switch menu of the host options
// (subtitles, background music, the volume and a fourth flag), opened by
// MenuGodGame.cpp's settings item. The game items themselves and their
// keyboard callbacks belong to MenuGodGame.cpp's file (they address its
// .bss from its base and follow its __sinit). Names are placeholders.
#include "types.h"
#include "game/common.h"
#include "game/SCreature.h"
#include "game/GodState.h"
#include "game/main/Frame.h"
#include "game/main/Menu.h"
#include "game/main/Pad.h"
#include "game/main/Sheet.h"
#include "game/GodGameMenu.h"

extern "C" {
char* strcpy(char* dst, const char* src);
char* strcat(char* dst, const char* src);
void PlaceRingCaption(void* frame);
void SetSoundEffectsVolume(int volume);               // sets the music volume
void StopSound(int sound);                // stops a sound
void QueueSound(int sound, int volume, int pan, int a, int b, int c);
void FormatFullWidthNumber(int value, char* out);     // a number's text
extern s32 gSoundEffectsVolume; // the sound effects volume, 0-127
extern s8 gGodMusicOn;  // the host options
extern s8 gGodVolumeSetting;
extern s8 gGodRumbleOn;
extern s8 gRememberTechniqueCursor;
}
extern const char* const gMsgTechniqueCursor[];
extern const char* const gMsgBgm[];
extern const char* const gMsgVolume[];
extern const char* const gMsgVibration[];
extern "C" {
extern const char* const gMsgNoArrow[];
extern const char* const gMsgLeftArrow[];
extern const char* const gMsgRightArrow[];
extern const char* const gMsgOptionOn[];
extern const char* const gMsgOptionOff[];
extern const char* const gMsgSettingsSet[];
extern const char* const gMsgOptionRemember[];
extern const char* const gMsgOptionReset[];
extern const char* const gMsgArrowGap[];
}

// The account ID frame (FrameAccountID.cpp).
class FrameAccountID : public Frame {
public:
    FrameAccountID();
    virtual ~FrameAccountID();
    virtual void Update();
    virtual void Draw();
};

// A point with constructors: copied as a word, returned through memory.
struct SetPos : public MenuPoint {
    SetPos(u16 px, u16 py) {
        x = px;
        y = py;
    }
    SetPos(const SetPos& o) {
        *(u32*)this = *(const u32*)&o;
    }
};

// A message menu (main.dol MenuText; RelMenu.h has it, which can't be
// included here).
class MenuText : public Menu {
public:
    typedef int (*Callback)(void* user, int result);
    MenuText(const MenuPoint& pos, void* user, MenuStack* stack, Callback callback, s16 delay);
    static SetPos Place(MenuPoint pos, const char* text, int fontSize);
    static int TextHeight(const char* text, int fontSize);
    static int TextWidth(const char* text, int fontSize);

    /* 0x10 */ char mText[0xB8];
    u8 unkC8[0xE0 - 0xC8];
};

void SwitchSetting(MenuSwitch* menu, void* user, int sel, u32 dir);
void DrawSetting(MenuSwitch* menu, void* user, int index, const MenuPoint& pos);
int ConfirmSettings(MenuSwitch* menu, void* user, int sel);
int CancelSettings(MenuSwitch* menu, void* user);
void OnSettingsClosed(MenuSwitch* menu);

static const MenuSwitch::Desc sSettingsDesc = {
    {4, 0x14, 0x114, 0x6C, 4, 1},
    SwitchSetting,
    DrawSetting,
    ConfirmSettings,
    CancelSettings,
};
static const u8 sFrameHidden[1] = {0x40};

// The settings being edited (separate statics: the original addresses them
// from this file's .bss base).
static SetPos sPos = SetPos(0xB9, 0xAA);
static SetPos sNoticePos = SetPos(0x140, 0xA0);
static FrameAccountID* sAccount;
static int sOldVolume;
static int sVolume; // 0..100
static s8 sOldMusic;
static s8 sMusic;
static s8 sFlag3;
static s8 sRememberCursor;


// Whether a host option (kept as a signed byte) is on.
static inline u8 IsOn(s8 setting) {
    return setting != 0;
}

void OpenGameSettings(MenuStack* stack) {
    static u8 sSettingsEnabled[4] = {1, 1, 1, 1};
    int volume = (gSoundEffectsVolume * 100 + 99) / 127;
    sRememberCursor = IsOn(gRememberTechniqueCursor);
    sMusic = sOldMusic = IsOn(gGodMusicOn);
    sVolume = sOldVolume = volume;
    sFlag3 = IsOn(gGodRumbleOn);
    new MenuSwitch(sPos, 0, stack, &sSettingsDesc, OnSettingsClosed, sSettingsEnabled);
    sAccount = new FrameAccountID();
}

void DrawSetting(MenuSwitch* menu, void* user, int index, const MenuPoint& pos) {
    menu->BeginText();
    switch (index) {
    case 0:
        PrintfFontText(pos.x, pos.y, 0, gMsgTechniqueCursor[0]);
        PrintfFontText(pos.x + 0x82, pos.y, 0, sRememberCursor ? gMsgOptionRemember[0] : gMsgOptionReset[0]);
        break;
    case 1:
        PrintfFontText(pos.x, pos.y, 0, gMsgBgm[0]);
        PrintfFontText(pos.x + 0x82, pos.y, 0, sMusic ? gMsgOptionOn[0] : gMsgOptionOff[0]);
        break;
    case 2: {
        PrintfFontText(pos.x, pos.y, 0, gMsgVolume[0]);
        char text[0x80];
        strcpy(text, sVolume >= 5 ? gMsgLeftArrow[0] : gMsgNoArrow[0]);
        if (sVolume < 10) {
            strcat(text, gMsgNoArrow[0]);
            FormatFullWidthNumber(sVolume, text + 4);
        } else {
            strcat(text, gMsgArrowGap[0]);
            FormatFullWidthNumber(sVolume, text + 4);
        }
        strcat(text, sVolume <= 0x5F ? gMsgRightArrow[0] : gMsgNoArrow[0]);
        PrintfFontText(pos.x + 0x82, pos.y, 0, text);
        break;
    }
    case 3:
        PrintfFontText(pos.x, pos.y, 0, gMsgVibration[0]);
        PrintfFontText(pos.x + 0x82, pos.y, 0, sFlag3 ? gMsgOptionOn[0] : gMsgOptionOff[0]);
        break;
    }
}

void SwitchSetting(MenuSwitch* menu, void* user, int sel, u32 dir) {
    switch (sel) {
    case 0:
        switch (dir) {
        case 1:
        case 2:
            if (!sRememberCursor) {
                sRememberCursor = 1;
                PlaySystemSound(4);
            }
            break;
        case 3:
        case 4:
            if (sRememberCursor) {
                sRememberCursor = 0;
                PlaySystemSound(4);
            }
            break;
        }
        break;
    case 1:
        switch (dir) {
        case 1:
        case 2:
            if (!sMusic) {
                sMusic = 1;
                StopSound(0x21C);
                QueueSound(0x21C, 100, 0x40, 0, 0, 0);
            }
            break;
        case 3:
        case 4:
            if ((int)(u8)sMusic == 1) {
                sMusic = 0;
                StopSound(0x21C);
            }
            break;
        }
        break;
    case 2:
        switch (dir) {
        case 1:
        case 2:
            if (sVolume <= 0x5F) {
                sVolume += 5;
                SetSoundEffectsVolume(sVolume);
                PlaySystemSound(4);
            }
            break;
        case 3:
        case 4:
            if (sVolume >= 5) {
                sVolume -= 5;
                SetSoundEffectsVolume(sVolume);
                PlaySystemSound(4);
            }
            break;
        }
        break;
    case 3:
        switch (dir) {
        case 1:
        case 2:
            if (!sFlag3) {
                sFlag3 = 1;
                PlaySystemSound(4);
            }
            break;
        case 3:
        case 4:
            if ((int)(u8)sFlag3 == 1) {
                sFlag3 = 0;
                PlaySystemSound(4);
            }
            break;
        }
        break;
    }
}

int ConfirmSettings(MenuSwitch* menu, void* user, int sel) {
    sAccount->mFlags |= sFrameHidden[0];
    gRememberTechniqueCursor = sRememberCursor != 0;
    gGodMusicOn = sMusic != 0;
    gGodVolumeSetting = sVolume;
    gGodRumbleOn = sFlag3 != 0;
    MenuPoint pos = MenuText::Place(sNoticePos, gMsgSettingsSet[0], 0x14);
    MenuText* t = new MenuText(pos, 0, menu->mStack, 0, 0);
    strcpy(t->mText, gMsgSettingsSet[0]);
    int h = MenuText::TextHeight(t->mText, *(u16*)((u8*)t->mFrame + 0x32));
    int w = MenuText::TextWidth(t->mText, *(u16*)((u8*)t->mFrame + 0x32));
    t->mFrame->SetSize(w, h);
    return 1;
}

int CancelSettings(MenuSwitch* menu, void* user) {
    sAccount->mFlags |= sFrameHidden[0];
    SetSoundEffectsVolume(sOldVolume);
    if (sOldMusic != sMusic) {
        if (sOldMusic) {
            StopSound(0x21C);
            QueueSound(0x21C, 100, 0x40, 0, 0, 0);
        } else {
            StopSound(0x21C);
        }
    }
    return 1;
}

#pragma push
#pragma optimization_level 1
void OnSettingsClosed(MenuSwitch* menu) {
    FrameAccountID* f = sAccount;
    if (!((f->mFlags >> 6) & 1)) {
        f->mFlags |= sFrameHidden[0];
    }
}
#pragma pop

static u8 sSettingsPlace; // unused
