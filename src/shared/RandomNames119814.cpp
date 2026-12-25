// Makes a list of distinct random names, each four hiragana (alone
// RandomNames119814, server RandomNames119814). Names are placeholders.
#include "types.h"

extern "C" int strcmp(const char* a, const char* b);

struct Random;
extern Random lbl_801ACAA4; // the game's random generator (main.dol)
extern "C" u16 RandomRangeU16(Random* r, u16 lo, u16 hi);

// Unreferenced file static (fills the unit's .bss to 0x68).
static u32 sUnused[5];

static const char sNameChars[] = "\x82\xA0\x82\xA2\x82\xA4\x82\xA6\x82\xA8\x82\xA9\x82\xAB\x82\xAD\x82\xAF\x82\xB1\x82\xB3\x82\xB5\x82\xB7\x82\xB9\x82\xBB\x82\xBD\x82\xBF\x82\xC2\x82\xC4\x82\xC6\x82\xC8\x82\xC9\x82\xCA\x82\xCB\x82\xCC\x82\xCD\x82\xD0\x82\xD3\x82\xD6\x82\xD9\x82\xE2\x82\xE4\x82\xE6\x82\xED\x82\xF0\x82\xF1";

struct RandomName {
    char mText[0xC];
};

void MakeRandomNames(RandomName* names, int count) {
    RandomName* name;
    for (int i = 0; i < count; i++) {
        name = &names[i];
        // Set once, not per attempt: after one duplicate the original
        // retries forever.
        u8 unique = 1;
        do {
            for (int j = 0; j < 4; j++) {
                const char* c = &sNameChars[RandomRangeU16(&lbl_801ACAA4, 0, 0x23) * 2];
                name->mText[j * 2] = c[0];
                name->mText[j * 2 + 1] = c[1];
            }
            name->mText[8] = 0;
            if (i != 0) {
                for (int k = 0; k < i; k++) {
                    if (strcmp(name->mText, names[k].mText) == 0) {
                        unique = 0;
                        break;
                    }
                }
            }
        } while (!unique);
    }
}
