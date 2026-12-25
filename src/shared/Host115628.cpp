// The host's music choice (alone Host115628, server Host115628): a variant
// drawn once (and saved), each zone kind's track (from small tables by the
// variant), the field music (by the day and the play time, at most three
// different tracks a day), and, alone, starting the zone's music and
// ambience (the server plays the field music instead). Names are
// placeholders.
#include "types.h"
static const u32 sGodUnk[8] = {0x6000, 0x6000, 0xC000, 0x4000, 0x10000, 0x4000, 0x14000, 0xC000};
#include "game/common.h"
#include "game/SCreature.h"
#include "game/main/mpsStream.h"

#define HANG() while (true) {}

#ifdef MODULE_SERVER
#define sPlayDay lbl_4_bss_2F18
#else
#define sPlayDay lbl_2_bss_49928
#endif

extern "C" {
u32 RandomTimeSeed(void* rng);   // a random number (main.dol)
void GrantAccessory(u32 track);  // plays the field music
void UnlockFigure(u32 track);  // plays a track
void SetFigureOwned(u32 track);
void LearnGodTechnique(u32 sound);  // starts an ambience
extern u8 lbl_801ACAA4[];
extern u32 lbl_804D6DC0;      // the play time (placeholder)
extern u8 lbl_804D6D59;       // the field music is fixed (placeholder)
extern u32 sPlayDay;
}

static u32 sVariant; // drawn at start, saved with the game

void MusicInit() {
    sVariant = RandomTimeSeed(lbl_801ACAA4);
}

u32 RewardFigureOf(u32 kind) {
    switch (kind) {
    case 18:
        return 0;
    case 0:
        return 0xE;
    case 12:
        return 7;
    case 1:
    case 10:
    case 11: {
        u32 a[4] = {2, 6, 1, 0};
        return a[sVariant & 3];
    }
    case 6:
    case 7:
    case 9: {
        u32 b[4] = {0xB, 3, 9, 0xA};
        return b[sVariant & 3];
    }
    case 3:
    case 4:
    case 8: {
        u32 c[3] = {0xC, 0xD, 5};
        return c[sVariant % 3];
    }
    case 14:
        return 0xE;
    case 15:
        return 1;
    case 16: {
        u32 d[3] = {2, 6, 9};
        return d[sVariant % 3];
    }
    default:
        return 0xFF;
    }
}

#ifndef MODULE_SERVER
void GrantFigureReward(u32 kind) {
    int track = RewardFigureOf(kind);
    switch (kind) {
    case 18:
        UnlockFigure(4);
        SetFigureOwned(4);
        break;
    case 0:
        UnlockFigure(0xE);
        UnlockFigure(8);
        LearnGodTechnique(5);
        LearnGodTechnique(2);
        LearnGodTechnique(0xA);
        LearnGodTechnique(9);
        LearnGodTechnique(1);
        break;
    case 14:
        UnlockFigure(0xE);
        SetFigureOwned(0xE);
        UnlockFigure(3);
        LearnGodTechnique(5);
        LearnGodTechnique(2);
        LearnGodTechnique(0xA);
        LearnGodTechnique(9);
        LearnGodTechnique(1);
        break;
    default:
        if (track != 0xFF) {
            UnlockFigure(track);
        }
        break;
    }
}
#endif

u32 RewardAccessoryOf(u32 kind) {
    switch (kind) {
    case 2: {
        u32 t[11] = {3, 8, 0xD, 0x12, 0x17, 0x1C, 0x21, 0x26, 0x2B, 0x30, 0x35};
        return t[lbl_804D6DC0 % 11];
    }
    case 0:
    case 1:
    case 3:
    case 4:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 14:
    case 15:
    case 16:
        if (lbl_804D6D59 == 0) {
            u32 u[11] = {1, 2, 4, 5, 6, 7, 9, 0xA, 0xB, 0xC, 0xE};
            u32 offset = (sPlayDay % 3) * 15;
            u32 i = (offset + lbl_804D6DC0) % 11;
            if (i >= 11) {
                HANG();
            }
            return u[i];
        } else {
            u32 v[49] = {0,    1,    2,    4,    5,    6,    7,    9,    0xA,  0xB,  0xC,  0xE,  0xF,
                         0x10, 0x11, 0x13, 0x14, 0x15, 0x16, 0x18, 0x19, 0x1A, 0x1B, 0x1D, 0x1E, 0x1F,
                         0x20, 0x22, 0x23, 0x24, 0x25, 0x27, 0x28, 0x29, 0x2A, 0x2C, 0x2D, 0x2E, 0x2F,
                         0x3A, 0x31, 0x32, 0x33, 0x34, 0x36, 0x37, 0x38, 0x39, 0x3B};
            u32 w[3];
            w[0] = 0;
            u32 n = sPlayDay % 3 + 1;
            for (int i = 0; i < n; i++) {
                w[i] = (lbl_804D6DC0 - i * 200) % 49;
                if (i == 1 && w[0] == w[1]) {
                    i--;
                } else if (i == 2 && w[0] == w[2]) {
                    i--;
                } else if (i == 2 && w[1] == w[2]) {
                    i--;
                }
            }
            u32 idx = w[n - 1];
            if (idx >= 49) {
                HANG();
            }
            return v[idx];
        }
    case 5:
    case 13:
    case 17:
    case 18:
    default:
        return 0xFF;
    }
}

#ifdef MODULE_SERVER
void GrantAccessoryReward(u32 kind) {
    GrantAccessory(RewardAccessoryOf(kind));
}

void GrantWorldEndAccessory(int kind) {
    switch (kind) {
    case 18:
    case 0:
        break;
    default:
        GrantAccessoryReward(3);
        break;
    }
}
#else
void GrantReward18() {
    GrantFigureReward(18);
}

void GrantReward0() {
    GrantFigureReward(0);
}
#endif

void Host115B1C(void* stream) {
    ((mpsStream*)stream)->WriteU32(sVariant);
}

void Host115B48(void* stream) {
    ((mpsStream*)stream)->ReadU32(&sVariant);
}
