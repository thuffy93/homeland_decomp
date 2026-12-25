// The jintori (territory game) member list (alone and client): a header
// with the team's name, member count and icon, then the members (up to 7)
// with a mark each. When it can be closed, confirm or cancel leaves the
// list (message 0x12E); otherwise it closes after the given time.
#include "game/RelMenu.h"
#include "game/CCreature.h"
#include "game/NetMsg.h"
#include "game/common.h"
#include "game/main/Pad.h"

extern "C" {
int sprintf(char* s, const char* format, ...);
unsigned long strlen(const char* s);
char* strcpy(char* dst, const char* src);
int PrintfFontText(s16 x, s16 y, int color, const char* format, ...);
void FormatFullWidthNumber(int n, char* out); // formats a number (main.dol)
void GXSetChanMatColor(int chan, TextColor color);
void Setup2DTexturedTinted();
void SetScreenProjection();
void BeginTexQuadsColored(int a, int b, TextColor color);
void SetTexQuadColorAlphaBlend(int a, TextColor color);
void BeginQuads2D(int a);
void EndPrims2D();
extern TextColor gUnfocusedWindowColor;      // mark colour, unfocused
extern TextColor gFocusedWindowColor;      // mark colour, focused
extern const char* gMsgNobodyThere;    // "no members" (main.dol), placeholder
}
extern CCreature* gLocalPlayer;
const char* TeamName(int team); // TeamNames.cpp (placeholder)

// A texture to draw (main.dol). Placeholder.
struct TexDesc {
    u32 mWords[4];
};
extern "C" {
void EmitTexQuadS16(const TexDesc* texture, s16 x0, s16 y0, s16 x1, s16 y1, int flags); // a textured box (main.dol)
extern TexDesc kRectFaceSmiling; // the "member" mark
extern TexDesc kRectFaceSleeping; // the "not member" mark
extern TexDesc kRectTeamRabbit; // the team icons
extern TexDesc kRectTeamCrab;
extern TexDesc kRectTeamBear;
extern TexDesc kRectTeamFrog;
extern TexDesc kRectTeamTiger;
}

// The charge sheet's frame (MenuFrameChargeSheet_2.cpp).
class MenuJintoriMember;

class MenuJintoriMemberStrategy : public MenuStrategy {
public:
    MenuJintoriMemberStrategy(MenuJintoriMember* menu, int team, s16 count, char (*names)[13], const s8* flags,
                              s8 closable);
    virtual int Input(int sel, PlayerPad* pad);
    virtual void DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const;
    virtual int Close();

    /* 0x08 */ MenuJintoriMember* mMenu;
    /* 0x0C */ char mNames[7][13];
    /* 0x67 */ s8 mFlags[7];
    /* 0x6E */ s16 mCount;
    /* 0x70 */ int mTeam;
    /* 0x74 */ s8 mClosable;
};

class MenuJintoriMember : public Menu {
public:
    MenuJintoriMember(const MenuPoint& pos, MenuStack* stack, const MenuGrid* grid, int team, s16 count,
                      char (*names)[13], const s8* flags, s16 timeout, s8 closable);
    virtual ~MenuJintoriMember() {}
    static void Open(MenuStack* stack, int team, s16 count, char (*names)[13], const s8* flags, s16 timeout,
                     s8 closable);

    /* 0x10 */ MenuJintoriMemberStrategy mStrategy;
};

static int SendLeave();

MenuJintoriMember::MenuJintoriMember(const MenuPoint& pos, MenuStack* stack, const MenuGrid* grid, int team,
                                     s16 count, char (*names)[13], const s8* flags, s16 timeout, s8 closable)
    : Menu(stack), mStrategy(this, team, count, names, flags, closable) {
    MenuFrame* frame = new MenuFrameChargeSheet(pos, grid, this, &mStrategy);
    mFrame = frame;
    Show();
    if (closable) {
        frame->SetTimeout(300, 0);
    } else {
        frame->SetTimeout(timeout, 0);
    }
}

void MenuJintoriMember::Open(MenuStack* stack, int team, s16 count, char (*names)[13], const s8* flags,
                             s16 timeout, s8 closable) {
    int rows = count;
    if (count == 0) {
        rows = 1;
    }
    MenuGrid grid = {rows + 1, 0x14, 0x128, (rows + 1) * 0x17 + 0x10, rows + 1, 1};
    new MenuJintoriMember(MenuPoint(0xAC, 0x64), stack, &grid, team, count, names, flags, timeout, closable);
}

MenuJintoriMemberStrategy::MenuJintoriMemberStrategy(MenuJintoriMember* menu, int team, s16 count,
                                                     char (*names)[13], const s8* flags, s8 closable) {
    mMenu = menu;
    mClosable = closable;
    mCount = count;
    for (int i = 0; i < count; i++) {
        strcpy(mNames[i], names[i]);
        mFlags[i] = flags[i];
    }
    mTeam = team;
}

int MenuJintoriMemberStrategy::Input(int sel, PlayerPad* pad) {
    if (mClosable) {
        if (PadCancelHeld(pad)) {
            PlaySystemSound(3);
            return SendLeave();
        }
        if (PadConfirmHeld(pad)) {
            PlaySystemSound(0x10);
            return SendLeave();
        }
    }
    return 0;
}

void MenuJintoriMemberStrategy::DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const {
    MenuPoint p = pos;
    if (index == 0) {
        char count[0x14];
        char text[0x64];
        p.x += 0x1A;
        FormatFullWidthNumber(mCount, count);
        sprintf(text, "%s\x83\x60\x81\x5B\x83\x80   %s\x82\xC9\x82\xF1", TeamName((s8)mTeam), count);
        if (strlen(text) >= 0x64) {
            while (true) {
            }
        }
        PrintfFontText(p.x, p.y, 0, text);
    }
    p.x -= 10;
    if (mCount == 0 && index == 1) {
        PrintfFontText(p.x, p.y, 0, gMsgNobodyThere);
        return;
    }
    if (index > 0) {
        PrintfFontText(p.x, p.y, 0, mNames[index - 1]);
    }
    if (index == 0) {
        TexDesc icons[5] = {kRectTeamCrab, kRectTeamTiger, kRectTeamFrog, kRectTeamBear, kRectTeamRabbit};
        const TexDesc* icon = &icons[mTeam];
        SetScreenProjection();
        Setup2DTexturedTinted();
        SetTexQuadColorAlphaBlend(3, *(const TextColor*)&Color(0xFF, 0xFF, 0xFF, 0xFF));
        BeginQuads2D(1);
        EmitTexQuadS16(icon, pos.x + 2, pos.y, pos.x + 0x18, pos.y + 0x18, 0);
        EndPrims2D();
    }
    if (mCount != 0 && index > 0) {
        Setup2DTexturedTinted();
        BeginTexQuadsColored(1, 3, (frame->mFrameFlags & 1) ? gFocusedWindowColor : gUnfocusedWindowColor);
        int right = frame->mRight;
        EmitTexQuadS16(mFlags[index - 1] ? &kRectFaceSmiling : &kRectFaceSleeping, right - 0x20, pos.y - 1, right - 8,
                    pos.y + 0x17, 0);
        EndPrims2D();
    }
    SetScreenProjection();
    Setup2DTexturedTinted();
    SetTexQuadColorAlphaBlend(3, *(const TextColor*)&Color(0, 0, 0, 0xFF));
}

int MenuJintoriMemberStrategy::Close() {
    return SendLeave();
}

// Tells the host the player leaves the list (message 0x12E).
static int SendLeave() {
    u16 id = gLocalPlayer->mId;
    if (NetMsgBegin(0x12E)) {
        NetMsgWriteU16(id);
        NetMsgEnd();
    }
    return 1;
}

