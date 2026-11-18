// main.dol 0x8000BF78-0x8000C100: FrameAttachmentCaption, a text frame that
// shows while the menu it is attached to is active.
#include "game/main/Frame.h"

bool FrameAttachmentCaption::IsVisible() const {
    bool visible = false;
    if (!(mFlags & 0x20) && fn_800138D0(mMenu)) {
        visible = true;
    }
    return visible;
}

FrameAttachmentCaption::~FrameAttachmentCaption() {}
