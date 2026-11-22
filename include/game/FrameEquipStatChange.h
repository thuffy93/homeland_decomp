#ifndef GAME_FRAMEEQUIPSTATCHANGE_H
#define GAME_FRAMEEQUIPSTATCHANGE_H

#include "types.h"
#include "game/RelFrame.h"

class CMyPlayer;
class CItem;
class CCreature;
class Menu;

// A player's stats as shown (FrameEquipStatChange.cpp).
struct EquipStats {
    int mStats[5]; // attack, defense, force, agility, mind
};

// Beside the item ring: the stats equipping the picked item would change
// (FrameEquipStatChange.cpp). Placeholder names.
class FrameEquipStatChange : public Frame {
public:
    FrameEquipStatChange(s16 x, s16 y, CMyPlayer* p, CItem* item, Menu* menu);
    virtual ~FrameEquipStatChange() {}
    virtual void Update();
    virtual void Draw();
    virtual bool IsVisible() const;

    void DrawRow(int y, const char* label, int before, int after);
    void GetStats(EquipStats* out, CCreature* c);
    static int CountChanges(const EquipStats* a, const EquipStats* b);

    /* 0x18 */ CMyPlayer* mPlayer;
    /* 0x1C */ CItem* mItem;
    /* 0x20 */ Menu* mMenu; // the ring it belongs to
};

#endif
