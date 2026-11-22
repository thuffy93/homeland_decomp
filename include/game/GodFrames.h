#ifndef GAME_GODFRAMES_H
#define GAME_GODFRAMES_H
// The god view's frames (server; placeholder names).
#include "types.h"
#include "game/main/Frame.h"

class SCreature;

// A creature's name (FrameGodNameText.cpp): tinted by its condition, with
// an icon when it is a player.
class FrameGodNameText : public FrameText {
public:
    FrameGodNameText(s16 x, s16 y, const char* text);
    virtual ~FrameGodNameText();
    virtual void Draw();

    void Widen(); // room for the icon

    /* 0x120 */ SCreature* mCreature;
};


#endif
