// The god's message log (server): a 500-line ChargeSheet read from the
// newest line back, and adding a line to a sheet with the play time (and
// a sound). Names are placeholders.
#include "types.h"
#include "game/common.h"
#include "game/SCreature.h"
#include "game/main/Sheet.h"

struct PlayTime;
extern PlayTime lbl_4_bss_2F20; // the play time
extern "C" {
void AppendChargeText(ChargeSheet* sheet, u16 len, const char* text, PlayTime* time);
void fn_80029A78(int screen, int a, int b, int c, int d, int e);
}

class GodChargeSheet : public ChargeSheet {
public:
    virtual const char* GetLine(int i);
    virtual char* GetEntry(int i);
    virtual int GetCapacity();
    virtual void SetTag(int i, u16 tag);
    virtual u16 GetTag(int i);

    /* 0x0008 */ char mEntries[500][0x3B];
};

void AddSheetLine(ChargeSheet* sheet, u16 len, const char* text) {
    AppendChargeText(sheet, len, text, &lbl_4_bss_2F20);
    fn_80029A78(13, 100, 0x40, 0, 0, 0);
}

const char* GodChargeSheet::GetLine(int i) {
    return ChargeSheet::GetLine(mHead - i - 1);
}

char* GodChargeSheet::GetEntry(int i) {
    return mEntries[i];
}

int GodChargeSheet::GetCapacity() {
    return 500;
}

void GodChargeSheet::SetTag(int i, u16 tag) {}

u16 GodChargeSheet::GetTag(int i) {
    return 0;
}

GodChargeSheet gGodChargeSheet;
