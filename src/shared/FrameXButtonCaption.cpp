// A menu caption with the X-button icon drawn at its left (alone and
// client).
#include "game/RelFrame.h"

class FrameXButtonCaption : public FrameAttachmentCaption {
public:
    virtual ~FrameXButtonCaption();
    virtual void Draw();
};

extern "C" {
void fn_8002F108();                                      // begin 2D drawing (main.dol)
void fn_8002FAA4(int a, int b, TextColor color);         // (main.dol)
void fn_8002FC3C(u8* texture, s16 x0, s16 y0, s16 x1, s16 y1, int flags); // draw a texture
void fn_8002FC38();                                      // end 2D drawing (main.dol)
extern u8 lbl_800F4818[];                                // the X-button icon
}

void FrameXButtonCaption::Draw() {
    FrameText::Draw();
    int x = mX;
    int y = mY;
    fn_8002F108();
    TextColor color = {0x80, 0x80, 0x80, 0xB4};
    fn_8002FAA4(1, 3, color);
    fn_8002FC3C(lbl_800F4818, x + 0xE, y + 7, x + 0x2E, y + 0x1F, 0);
    fn_8002FC38();
}

FrameXButtonCaption::~FrameXButtonCaption() {}
