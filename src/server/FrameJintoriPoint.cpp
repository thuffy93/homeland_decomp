// The territory game's score window (server; RTTI "FrameJintoriPoint"): the
// five teams' points, each with its team badge. Placeholder names.
#include "types.h"
#include "game/main/Frame.h"

struct GXColor {
    u8 r, g, b, a;
};

struct TexRect {
    f32 u0, v0, u1, v1;
};

extern "C" {
void SetScreenProjection(void);
void Setup2DTexturedTinted(void);
void BeginTexQuadsColored(int n, int texture, GXColor color);
void EmitTexQuadS16(const TexRect* uv, s16 x0, s16 y0, s16 x1, s16 y1, s16 z);
void EndPrims2D(void);
int DrawFullWidthNumber(s16 x, s16 y, int value); // draws a number
extern TextColor gTextColorBlack;
// The team badges (main.dol).
extern const TexRect kRectTeamRabbit, kRectTeamCrab, kRectTeamBear, kRectTeamFrog, kRectTeamTiger;
}
extern const char* const gMsgPoints; // the label
int TeamCall1175A0(int team);                 // the team's points

static const GXColor sBadgeColor = {0xEB, 0xEB, 0xEB, 0xE6};

class FrameJintoriPoint : public FrameText {
public:
    FrameJintoriPoint(s16 x, s16 y, const char* text);
    virtual void Draw();
};


FrameJintoriPoint::FrameJintoriPoint(s16 x, s16 y, const char* text) : FrameText(x, y, text) {}

void FrameJintoriPoint::Draw() {
    SetScreenProjection();
    mRight = mX + 0x78;
    mBottom = mY + 0x92;
    BeginDraw();
    for (int team = 0; team < 5; team++) {
        s8 points = TeamCall1175A0(team);
        DrawText(0x48, team * 0x1A + 8, gMsgPoints, gTextColorBlack, 0x14);
        DrawFullWidthNumber(mX + 0x48, mY + 8 + team * 0x1A, points);
    }
    TexRect badges[5] = {kRectTeamCrab, kRectTeamTiger, kRectTeamFrog, kRectTeamBear, kRectTeamRabbit};
    Setup2DTexturedTinted();
    BeginTexQuadsColored(5, 3, sBadgeColor);
    for (int i = 0; i < 5; i++) {
        EmitTexQuadS16(&badges[i], mX + 8, mY + 8 + i * 0x1A, mX + 0x20, mY + 0x20 + i * 0x1A, 0);
    }
    EndPrims2D();
}
