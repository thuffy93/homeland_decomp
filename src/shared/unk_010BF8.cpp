// Condition, a creature's status conditions (client unk_010BF8, alone
// unk_010E38, server unk_00C2E4): the slots, the sealed letters and the
// condition mask. The client's linker dropped the host-only functions.
// Placeholder names.
// NONMATCHING: three functions.
// - IsSealed: scheduling only; the original loads mSlots[6] before saving r31.
//   An int compare (Id(6) == 9) gets that order but gives cmpwi; u8/u32
//   locals, 9u, an early return, a flag result, a pointer walk, a u8
//   accessor (header test) and a shared SealForm inline don't.
// - IsTextSealed, SealText: the original keeps c as a value converted from
//   the char load (the while test's clrlwi. into its own register, reused by
//   the shift with a full rlwimi mask) and tests IsLead on the raw byte; ours
//   folds the conversion into the load. Not fixed by: u16/u32/int c or
//   IsLead parameter, an int/u16/u32 copy of c (CSE'd with IsLead's
//   argument), (u32)/(u16) casts, "+" or "*", while ((c = *p++)), while (*p),
//   char c with (u8) casts (gives extsb). Walking text itself, not a u8 copy,
//   gave the original's registers for text in SealText.
#include "types.h"
#include "game/Condition.h"
#include "game/common.h"

extern "C" {
unsigned long strlen(const char* s);
u16 KatakanaToHiragana(u16 c);         // a letter's full-width form (main.dol; placeholder)
u16 ApplyKanaMark(u16 c, u16 mark); // a character with a voicing mark (main.dol)
}

// The slot of each condition.
static u8 sSlotOf[CONDITION_COUNT] = {
    0x00, 0x01, 0x02, 0x02, 0x02, 0x03, 0x04, 0x05, 0x05, 0x06, 0x06, 0x07, 0x07, 0x08,
    0x09, 0x0A, 0x0B, 0x0B, 0x0B, 0x0C, 0x0C, 0x0C, 0x0C, 0x0D, 0x0E, 0x0F, 0x10,
};

// SealText's result.
static char sSealed[0x104];

static inline bool IsLead(u32 c) {
    return (c >= 0x81 && c <= 0x9F) || (c >= 0xE0 && c <= 0xEF) || c == 0xFD || c == 0xFE || c >= 0x100;
}

void Condition::Reset() {
    for (int i = 0; i < 0x11; i++) {
        mSlots[i] = CONDITION_NONE;
    }
    mParams[2] = 0;
    mParams[1] = 0;
    mParams[0] = 0;
    ClearLetters();
}

u8 Condition::IsActionBlocked() {
    u8 blocked = 0;
    if (mSlots[2] == 3 || mSlots[2] == 4 || mSlots[0xB] == 0x10 || mSlots[0xB] == 0x12) {
        blocked = 1;
    }
    return blocked;
}

#ifndef MODULE_CLIENT
bool Condition::IsHeld() {
    return mSlots[2] == 3 || mSlots[2] == 4;
}
#endif

u8 Condition::IsActionLocked() {
    u8 locked = 0;
    if (mSlots[2] == 4 || mSlots[0xB] == 0x10 || mSlots[0xB] == 0x12) {
        locked = 1;
    }
    return locked;
}

void Condition::ClearLetters() {
    for (int i = 0; i < 8; i++) {
        mLetters[i] = 0;
    }
}

u16 Condition::Seal(u16 letter) {
    u16 c = ApplyKanaMark(KatakanaToHiragana(letter), 0x81A0);
    for (int i = 0; i < 8; i++) {
        if (mLetters[i] == 0) {
            mLetters[i] = c;
            return c;
        }
    }
    return 0;
}

u8 Condition::IsSealed(u16 letter) {
    if (mSlots[6] == 9) {
        u16 c = ApplyKanaMark(KatakanaToHiragana(letter), 0x81A0);
        for (int i = 0; i < 8; i++) {
            if (mLetters[i] == c) {
                return 1;
            }
        }
    }
    return 0;
}

#ifndef MODULE_CLIENT
u8 Condition::IsTextSealed(const char* text) {
    u8 c = *text++;
    while (c) {
        if (IsLead(c)) {
            if (IsSealed((c << 8) | (u8)*text++)) {
                return 1;
            }
        }
        c = *text++;
    }
    return 0;
}

const char* Condition::SealText(const char* text) {
    if (strlen(text) >= 0x100) {
        while (true) {
        }
    }
    char* out = sSealed;
    u8 c = *text++;
    while (c) {
        if (IsLead(c)) {
            u16 ch = (c << 8) | (u8)*text++;
            if (IsSealed(ch)) {
                ch = 0x817E;
            }
            *out++ = ch >> 8;
            *out++ = ch;
        } else {
            *out++ = c;
        }
        c = *text++;
    }
    *out = 0;
    return sSealed;
}

u32 Condition::GetMask() {
    u32 mask = 0;
    for (int i = 0; i < CONDITION_COUNT; i++) {
        if (i == mSlots[Find(i)]) {
            mask |= 1 << i;
        }
    }
    return mask;
}
#endif

void Condition::SetMask(u32 mask) {
    for (int i = 0; i < CONDITION_COUNT; i++) {
        if (mask & (1 << i)) {
            Set(Find(i), i);
        }
    }
}

#ifndef MODULE_CLIENT
void Condition::GetLetters(u16* letters, s8* params) {
    for (int i = 0; i < 8; i++) {
        *letters++ = mLetters[i];
    }
    for (int i = 0; i < 3; i++) {
        *params++ = mParams[i];
    }
}
#endif

#ifndef MODULE_SERVER
void Condition::SetLetters(const u16* letters, const s8* params) {
    for (int i = 0; i < 8; i++) {
        mLetters[i] = *letters++;
    }
    for (int i = 0; i < 3; i++) {
        mParams[i] = *params++;
    }
}
#endif

int Condition::Find(int id) {
    if (id >= 0 && id < CONDITION_COUNT) {
        return sSlotOf[id];
    }
    if (id == CONDITION_NONE) {
        return 0x12;
    }
    return 0x13;
}

void Condition::Set(int slot, int id) {
    if (slot != Find(id)) {
        while (true) {
        }
    }
    int old = mSlots[slot];
    mSlots[slot] = id;
    if (old != id) {
        OnAdd(id);
    }
}

int Condition::Remove(int slot) {
    if (slot == 0x12) {
        while (true) {
        }
    }
    if (slot == 0x13) {
        while (true) {
        }
    }
    int old = mSlots[slot];
    mSlots[slot] = CONDITION_NONE;
    if (slot >= 8 && slot <= 10) {
        mParams[slot - 8] = 0;
    } else if (old == 9) {
        ClearLetters();
    }
    if (old != CONDITION_NONE) {
        OnRemove(old);
    }
    return old;
}

u8 Condition::IsPermanent(int id) {
    switch (id) {
    case 5:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x16:
        return 1;
    }
    return 0;
}
