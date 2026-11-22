// The god's message log (server): a 500-line ChargeSheet read from the
// newest line back, and adding a line to a sheet with the play time (and
// a sound). Names are placeholders.
// NONMATCHING: AddSheetLine: the original passes r5-r7 to the sound call
// without setting them (ours keeps the unset locals in r31).
#include "types.h"
#include "game/common.h"
#include "game/SCreature.h"
#include "game/main/Sheet.h"

struct PlayTime;
extern PlayTime lbl_4_bss_2F20; // the play time
extern "C" {
void fn_80017004(ChargeSheet* sheet, u16 len, const char* text, PlayTime* time);
void fn_80029A78(int screen, int a, int b, int c, int d, int e);
}

class GodChargeSheet : public ChargeSheet {
public:
    virtual const char* GetLine(int i);
    virtual char* GetEntry(int i);
    virtual int GetCapacity();
    virtual void SetTag(int i, int tag);
    virtual u16 GetTag(int i);

    /* 0x0008 */ char mEntries[500][0x3B];
};

// Plays a menu sound (the middle arguments are left unset).
static inline void PlaySound(int id, int volume) {
    int b;
    int c;
    int d;
    fn_80029A78(id, volume, b, c, d, 0);
}

void AddSheetLine(ChargeSheet* sheet, u16 len, const char* text) {
    fn_80017004(sheet, len, text, &lbl_4_bss_2F20);
    PlaySound(13, 100);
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

void GodChargeSheet::SetTag(int i, int tag) {}

u16 GodChargeSheet::GetTag(int i) {
    return 0;
}

GodChargeSheet gGodChargeSheet;
