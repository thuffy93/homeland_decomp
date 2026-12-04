// The equipment stat change frame (client and alone): beside the item
// ring, the stats that equipping the picked item would change, old and
// new (the new one coloured by gain or loss). Placeholder names.
// NONMATCHING: draft.
#include "types.h"
#ifdef MODULE_ALONE
#include "alone/FrameEquipStatChange.h"
#endif
#include "game/FrameEquipStatChange.h"
#include "game/RelMenu.h"
#include "game/StateCCP.h"
#include "game/Item.h"
#include "game/common.h"

class CEquipment;
extern "C" {
int sprintf(char* s, const char* format, ...);
Item* fn_3_2CFE4(CMyPlayer* p, CEquipment* item); // equips it; returns what it replaced
extern TextColor lbl_804D5C8C; // the text colours (main.dol)
extern TextColor lbl_804D5C90; // a loss
extern TextColor lbl_804D5C98; // a gain
}

// The labels are fixed-size arrays (the original pads them to 0xC / 8 bytes).
static char sLabelAttack[0xC] = "Attack";
static char sLabelBlock[0xC] = "Block";
static char sLabelForce[8] = "\x82\xbf\x82\xa9\x82\xe7";
static char sLabelAgility[0xC] = "\x82\xb7\x82\xce\x82\xe2\x82\xb3";
static char sLabelMind[0xC] = "\x82\xa9\x82\xb5\x82\xb1\x82\xb3";
static const char* sLabels[5] = {sLabelAttack, sLabelBlock, sLabelForce, sLabelAgility, sLabelMind};
static char sNoChange[] = "\x82\xc2\x82\xe6\x82\xb3\x82\xcd \x82\xa9\x82\xed\x82\xe7\x82\xc8\x82\xa2";

FrameEquipStatChange::FrameEquipStatChange(s16 x, s16 y, CMyPlayer* p, CItem* item, Menu* menu) {
    mPlayer = p;
    mItem = item;
    mMenu = menu;
    Init(x, y, 0, 0, 0, 0);
}

bool FrameEquipStatChange::IsVisible() const {
    return mMenu ? mMenu->IsShown() : true;
}

void FrameEquipStatChange::Update() {}

void FrameEquipStatChange::Draw() {
    EquipStats before;
    GetStats(&before, mPlayer);
    Item* old = fn_3_2CFE4(mPlayer, (CEquipment*)mItem);
    EquipStats after;
    GetStats(&after, mPlayer);
    if (old) {
        fn_3_2CFE4(mPlayer, (CEquipment*)old);
    } else {
        fn_3_2CFE4(mPlayer, (CEquipment*)mItem);
    }
    int n = CountChanges(&before, &after);
    if (!n) {
        SetSize(0xD2, 0x26);
    } else {
        SetSize(0xD2, n * 0x16 + 0x10);
    }
    BeginDraw();
    int y = 8;
    if (n == 0) {
        DrawText(0x10, 8, sNoChange, lbl_804D5C8C, 0x14);
    } else {
        for (int i = 0; i < 5; i++) {
            if (before.mStats[i] != after.mStats[i]) {
                DrawRow(y, sLabels[i], before.mStats[i], after.mStats[i]);
                y += 0x16;
            }
        }
    }
}

void FrameEquipStatChange::DrawRow(int y, const char* label, int before, int after) {
    TextColor colors[2] = {lbl_804D5C90, lbl_804D5C98};
    DrawText(0x10, y, label, lbl_804D5C8C, 0x14);
    char text[0x10];
    sprintf(text, "%3d \x81\xa8", before);
    DrawText(0x60, y, text, lbl_804D5C8C, 0x14);
    sprintf(text, "%3d", after);
    DrawText(0x9C, y, text, colors[after - before > 0], 0x14);
}

void FrameEquipStatChange::GetStats(EquipStats* out, CCreature* c) {
    out->mStats[2] = (u8)c->GetForce();
    out->mStats[3] = (u8)c->GetAgility();
    out->mStats[4] = (u8)c->GetMind();
    out->mStats[0] = (s16)c->GetAttack(1);
    out->mStats[1] = (s16)c->GetDefense();
}

int FrameEquipStatChange::CountChanges(const EquipStats* a, const EquipStats* b) {
    int n = 0;
    for (int i = 0; i < 5; i++) {
        if (a->mStats[i] != b->mStats[i]) {
            n++;
        }
    }
    return n;
}
