// The config menu (client and alone): two on/off options, the music and
// sound volumes (0-100 in steps of 5, heard as they change) and (client)
// the bind permission switch, with the account ID shown meanwhile; OK
// stores them and says so, cancel puts the volumes back. Placeholder names.
#include "types.h"
#ifdef MODULE_ALONE
#include "alone/MenuConfig.h"
#endif
#include "game/common.h"
#include "game/main/Frame.h"
#include "game/main/Menu.h"

extern "C" {
char* strcpy(char* dst, const char* src);
char* strcat(char* dst, const char* src);
void FormatFullWidthNumber(int value, char* out); // formats a number (main.dol)
void SetMusicVolume(int volume);           // the music volume
void SetSoundEffectsVolume(int volume);           // the sound volume
extern s8 gBattleZoomOn;                 // the settings (main.dol)
extern s8 gRememberTechniqueCursor;
extern u8 gMusicVolumeSetting;
extern u8 gSoundEffectsVolumeSetting;
extern const char* const gMsgConfigBattleZoom; // the row labels
extern const char* const gMsgConfigTechniqueCursor;
extern const char* const gMsgConfigBgmVolume;
extern const char* const gMsgConfigSeVolume;
extern const char* gMsgNoArrow; // the texts (main.dol)
extern const char* gMsgLeftArrow;
extern const char* gMsgRightArrow;
extern const char* gMsgOptionOn;
extern const char* gMsgOptionOff;
extern const char* gMsgSettingsSet; // "saved"
extern const char* gMsgOptionRemember;
extern const char* gMsgOptionReset;
extern const char* gMsgArrowGap;
}

// A menu showing a message (RelMenu.h's, MenuText_Strategy.cpp).
class MenuText : public Menu {
public:
    MenuText(const MenuPoint& pos, void* user, MenuStack* stack, int (*callback)(void* user, int result), s16 delay);
    static int TextHeight(const char* text, int fontSize);
    static int TextWidth(const char* text, int fontSize);

    /* 0x10 */ char mText[0xB8];
    /* 0xC8 */ u8 mStrategy[0x18]; // RelMenu.h
};

// A menu point built in place (as GodGameMenu.h's).
struct Point : public MenuPoint {
    Point(u16 px, u16 py) {
        x = px;
        y = py;
    }
    Point(const Point& other) { *(u32*)this = *(const u32*)&other; }
};

// MenuText::Place (MenuText_Strategy.cpp). Its MenuPoint is RelMenu.h's, which has constructors, so
// it is returned through a hidden pointer and the position is passed by address; this file's
// MenuPoint (main/Menu.h) has none. Declared by its linker name with Point, which is passed the same way.
extern "C" Point Place__8MenuTextF9MenuPointPCci(Point pos, const char* text, int fontSize);

#ifndef MODULE_ALONE
class FrameAccountID : public Frame {
public:
    FrameAccountID();
    virtual ~FrameAccountID();
    virtual void Update();
    virtual void Draw();
};
#endif

extern "C" {
#ifndef MODULE_ALONE
void InitBindSwitch(void* user);                                                    // the bind switch
void DrawBindSwitch(MenuSwitch* menu, void* user, int index, const MenuPoint& pos);
void MoveBindSwitch(MenuSwitch* menu, void* user, int sel, u32 dir);
void ApplyBindSwitch();
#endif
void ChangeConfigMenuItem(MenuSwitch* menu, void* user, int sel, u32 dir);
void DrawConfigMenuItem(MenuSwitch* menu, void* user, int index, const MenuPoint& pos);
int AcceptConfigMenu(MenuSwitch* menu, void* user, int sel);
int CancelConfigMenu(MenuSwitch* menu, void* user);
void OnConfigMenuClosed(MenuSwitch* menu);
}

// The frames' closed flag.
static const u8 sClosed = 0x40;

#ifdef MODULE_ALONE
static Point sPos = Point(0xA0, 0x64); // (the narrower menu, centred)
#else
static Point sPos = Point(0x8C, 0x64);
#endif
static Point sSavedPos = Point(0x140, 0xA0);
#ifndef MODULE_ALONE
static FrameAccountID* sAccount;
#endif
static int sOldMusic;
static int sMusic;
static int sOldSound;
static int sSound;
static u8 sOption0;
static u8 sOption1;

#ifdef MODULE_ALONE
static const MenuSwitch::Desc sDesc = {{4, 0x14, 0x13C, 0x6C, 4, 1}, ChangeConfigMenuItem, DrawConfigMenuItem, AcceptConfigMenu, CancelConfigMenu};

extern "C" void OpenConfigMenu(MenuStack* stack) {
#else
static u8 sEnabled[8] = {1, 1, 1, 1, 0};
static const MenuSwitch::Desc sDesc = {{5, 0x14, 0x164, 0x83, 5, 1}, ChangeConfigMenuItem, DrawConfigMenuItem, AcceptConfigMenu, CancelConfigMenu};

extern "C" void OpenConfigMenu(MenuStack* stack, void* user) {
#endif
    sMusic = sOldMusic = gMusicVolumeSetting;
    sSound = sOldSound = gSoundEffectsVolumeSetting;
    sOption0 = gBattleZoomOn != 0;
    sOption1 = gRememberTechniqueCursor != 0;
#ifdef MODULE_ALONE
    new MenuSwitch(sPos, 0, stack, &sDesc, OnConfigMenuClosed, 0);
#else
    InitBindSwitch(user);
    new MenuSwitch(sPos, 0, stack, &sDesc, OnConfigMenuClosed, sEnabled);
    sAccount = new FrameAccountID();
#endif
}

// The volume with its arrows.
static inline void VolumeText(char* text, const int& volume) {
    strcpy(text, volume >= 5 ? gMsgLeftArrow : gMsgNoArrow);
    if (volume < 10) {
        strcat(text, gMsgNoArrow);
        FormatFullWidthNumber(volume, text + 4);
    } else {
        strcat(text, gMsgArrowGap);
        FormatFullWidthNumber(volume, text + 4);
    }
    strcat(text, volume <= 0x5F ? gMsgRightArrow : gMsgNoArrow);
}

extern "C" void DrawConfigMenuItem(MenuSwitch* menu, void* user, int index, const MenuPoint& pos) {
    menu->BeginText();
    char text[0x80];
    switch (index) {
    case 0:
        PrintfFontText(pos.x, pos.y, 0, gMsgConfigBattleZoom);
        PrintfFontText(pos.x + 0xAA, pos.y, 0, sOption0 ? gMsgOptionOn : gMsgOptionOff);
        break;
    case 1:
        PrintfFontText(pos.x, pos.y, 0, gMsgConfigTechniqueCursor);
        PrintfFontText(pos.x + 0xAA, pos.y, 0, sOption1 ? gMsgOptionRemember : gMsgOptionReset);
        break;
    case 2:
        PrintfFontText(pos.x, pos.y, 0, gMsgConfigBgmVolume);
        VolumeText(text, sMusic);
        PrintfFontText(pos.x + 0xAA, pos.y, 0, text);
        break;
    case 3:
        PrintfFontText(pos.x, pos.y, 0, gMsgConfigSeVolume);
        VolumeText(text, sSound);
        PrintfFontText(pos.x + 0xAA, pos.y, 0, text);
        break;
#ifndef MODULE_ALONE
    case 4:
        DrawBindSwitch(menu, user, index, pos);
        break;
#endif
    }
}

extern "C" void ChangeConfigMenuItem(MenuSwitch* menu, void* user, int sel, u32 dir) {
    switch (sel) {
    case 0:
        switch (dir) {
        case 1:
        case 2:
            if (!sOption0) {
                sOption0 = 1;
                PlaySystemSound(4);
            }
            break;
        case 3:
        case 4:
            if (sOption0) {
                sOption0 = 0;
                PlaySystemSound(4);
            }
            break;
        }
        break;
    case 1:
        switch (dir) {
        case 1:
        case 2:
            if (!sOption1) {
                sOption1 = 1;
                PlaySystemSound(4);
            }
            break;
        case 3:
        case 4:
            if (sOption1) {
                sOption1 = 0;
                PlaySystemSound(4);
            }
            break;
        }
        break;
    case 2:
        switch (dir) {
        case 1:
        case 2:
            if (sMusic <= 0x5F) {
                sMusic += 5;
                SetMusicVolume(sMusic);
            }
            break;
        case 3:
        case 4:
            if (sMusic >= 5) {
                sMusic -= 5;
                SetMusicVolume(sMusic);
            }
            break;
        }
        break;
    case 3:
        switch (dir) {
        case 1:
        case 2:
            if (sSound <= 0x5F) {
                sSound += 5;
                SetSoundEffectsVolume(sSound);
                PlaySystemSound(4);
            }
            break;
        case 3:
        case 4:
            if (sSound >= 5) {
                sSound -= 5;
                SetSoundEffectsVolume(sSound);
                PlaySystemSound(4);
            }
            break;
        }
        break;
#ifndef MODULE_ALONE
    case 4:
        MoveBindSwitch(menu, user, sel, dir);
        break;
#endif
    }
}

extern "C" int AcceptConfigMenu(MenuSwitch* menu, void* user, int sel) {
#ifndef MODULE_ALONE
    ((u8*)sAccount)[2] |= sClosed;
#endif
    gBattleZoomOn = sOption0;
    gRememberTechniqueCursor = sOption1;
    gMusicVolumeSetting = sMusic;
    gSoundEffectsVolumeSetting = sSound;
#ifndef MODULE_ALONE
    ApplyBindSwitch();
#endif
    Point pos = Place__8MenuTextF9MenuPointPCci(sSavedPos, gMsgSettingsSet, 0x14);
    MenuText* text = new MenuText(pos, 0, menu->mStack, 0, 0);
    strcpy(text->mText, gMsgSettingsSet);
    int height = MenuText::TextHeight(text->mText, text->mFrame->mFontSize);
    int width = MenuText::TextWidth(text->mText, text->mFrame->mFontSize);
    text->mFrame->SetSize(width, height);
    return 1;
}

extern "C" int CancelConfigMenu(MenuSwitch* menu, void* user) {
#ifndef MODULE_ALONE
    ((u8*)sAccount)[2] |= sClosed;
#endif
    SetMusicVolume(sOldMusic);
    SetSoundEffectsVolume(sOldSound);
    return 1;
}

// Whether a frame is closed (its flag byte's 0x40 bit).
static inline u8 IsClosed(const void* f) {
    return (((const u8*)f)[2] >> 6) & 1;
}

extern "C" void OnConfigMenuClosed(MenuSwitch* menu) {
#ifndef MODULE_ALONE
    if (!IsClosed(sAccount)) {
        ((u8*)sAccount)[2] |= sClosed;
    }
#endif
}
