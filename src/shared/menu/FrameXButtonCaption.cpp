// A menu caption with the X-button icon drawn at its left (alone and
// client).
#include "game/RelFrame.h"

extern "C" {
void Setup2DTexturedTinted();                                      // begin 2D drawing (main.dol)
void BeginTexQuadsColored(int a, int b, TextColor color);         // (main.dol)
void EmitTexQuadS16(u8* texture, s16 x0, s16 y0, s16 x1, s16 y1, int flags); // draw a texture
void EndPrims2D();                                      // end 2D drawing (main.dol)
extern u8 kRectButtonX[];                                // the X-button icon
}

void FrameXButtonCaption::Draw() {
    FrameText::Draw();
    int x = mX;
    int y = mY;
    Setup2DTexturedTinted();
    TextColor color = {0x80, 0x80, 0x80, 0xB4};
    BeginTexQuadsColored(1, 3, color);
    EmitTexQuadS16(kRectButtonX, x + 0xE, y + 7, x + 0x2E, y + 0x1F, 0);
    EndPrims2D();
}

FrameXButtonCaption::~FrameXButtonCaption() {}
