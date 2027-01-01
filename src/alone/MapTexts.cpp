// Alone: the map texts (by map: a code and a name; pointers to the strings in
// .data, which the gift texts of GiftTexts use too) and an iterator over the
// maps other than the current one. Names are placeholders.

// Generated from the original's bytes (tools/codegen/data2c.py).
#include "types.h"
#include "game/common.h"
#include "game/R3Text.h"
#include "game/SCreature.h"

extern void* const lbl_2_rodata_5EF30[36];
extern u32 lbl_2_data_2C6C8[4];
extern u32 lbl_2_data_2C6D8[8];
extern u32 lbl_2_data_2C6F8[6];
extern u32 lbl_2_data_2C710[3];
extern u32 lbl_2_data_2C71C[6];
extern u32 lbl_2_data_2C734[6];
extern u32 lbl_2_data_2C74C[10];
extern u32 lbl_2_data_2C774[10];
extern u32 lbl_2_data_2C79C[11];
extern u32 lbl_2_data_2C7C8[7];
extern char lbl_2_data_2C7E4[16];
extern u32 lbl_2_data_2C7F4[9];
extern u32 lbl_2_data_2C818[10];
extern char lbl_2_data_2C840[15];
extern char lbl_2_data_2C850[12];
extern char lbl_2_data_2C85C[15];
extern char lbl_2_data_2C86C[16];
extern char lbl_2_data_2C87C[16];
extern char lbl_2_data_2C88C[13];
extern char lbl_2_data_2C89C[21];
extern char lbl_2_data_2C8B4[18];
extern char lbl_2_data_2C8C8[18];
extern char lbl_2_data_2C8DC[22];
extern char lbl_2_data_2C8F4[19];
extern char lbl_2_data_2C908[16];
extern char lbl_2_data_2C918[21];
extern char lbl_2_data_2C930[21];
extern char lbl_2_data_2C948[20];
extern char lbl_2_data_2C95C[24];

extern void* const lbl_2_rodata_5EF30[36] = {(void*)0xF, (void*)&lbl_2_data_2C840, (void*)0x10, (void*)&lbl_2_data_2C840, (void*)0x11, (void*)&lbl_2_data_2C850, (void*)0x12, (void*)&lbl_2_data_2C850, (void*)0x13, (void*)&lbl_2_data_2C85C, (void*)0x14, (void*)&lbl_2_data_2C86C, (void*)0x15, (void*)&lbl_2_data_2C87C, (void*)0x16, (void*)&lbl_2_data_2C88C, (void*)0x17, (void*)&lbl_2_data_2C89C, (void*)0x18, (void*)&lbl_2_data_2C8B4, (void*)0x19, (void*)&lbl_2_data_2C8C8, (void*)0x1A, (void*)&lbl_2_data_2C8DC, (void*)0x1B, (void*)&lbl_2_data_2C8F4, (void*)0x1C, (void*)&lbl_2_data_2C908, (void*)0x1D, (void*)&lbl_2_data_2C918, (void*)0x1E, (void*)&lbl_2_data_2C930, (void*)0x1F, (void*)&lbl_2_data_2C948, (void*)0x20, (void*)&lbl_2_data_2C95C};
extern u32 lbl_2_data_2C6C8[4] = {0x82ED82BD, 0x82B982C8, 0x82A982C1, 0x82BD0000};
extern u32 lbl_2_data_2C6D8[8] = {0x82D982A9, 0x82CC82D0, 0x82C682C9, 0x82ED82BD, 0x82B782C2, 0x82E082E8, 0x82E782B5, 0x82A20000};
extern u32 lbl_2_data_2C6F8[6] = {0x82B182EA, 0x82A282B6, 0x82E582A4, 0x2082E082, 0xC482C882, 0xA2000000};
extern u32 lbl_2_data_2C710[3] = {0x257382F0, 0x82BE82B5, 0x82BD0000};
extern u32 lbl_2_data_2C71C[6] = {0x82D382A9, 0x82AD2082, 0xCB82DE82, 0xC182C482, 0xA282E981, 0x63000000};
extern u32 lbl_2_data_2C734[6] = {0x82AD82BF, 0x82AA82D3, 0x82A482B6, 0x82E782EA, 0x82C482A2, 0x82E90000};
extern u32 lbl_2_data_2C74C[10] = {0x82B782D7, 0x82C482CC, 0x834E8347, 0x8358835E, 0x815B82AA, 0x83688389, 0x834E838D, 0x82C982C8, 0x82C182BD, 0x81490000};
extern u32 lbl_2_data_2C774[10] = {0x257382B3, 0x82F182C6, 0x82CC2082, 0xAB82B882, 0xC882AA20, 0x82DE82B7, 0x82CE82EA, 0x82DC82B5, 0x82BD8142, 0x00000000};
extern u32 lbl_2_data_2C79C[11] = {0x82C482C2, 0x82C882AC, 0x82BF82E5, 0x82A482A9, 0x82E72025, 0x7382B382, 0xF182AA20, 0x82AB82A6, 0x82DC82B5, 0x82BD8142, 0x00000000};
extern u32 lbl_2_data_2C7C8[7] = {0x257382AA, 0x2082A883, 0x6F836F82, 0xC982C682, 0xC782AF82, 0xE782EA82, 0xBD814200};
extern char lbl_2_data_2C7E4[16] = R3_TEXT("%sを てにいれた", " found %s");
extern u32 lbl_2_data_2C7F4[9] = {0x82BE82AA, 0x2082B782, 0xC882C982, 0xC882C182, 0xC482AB82, 0xA682C482, 0xB582DC82, 0xC182BD81, 0x42000000};
extern u32 lbl_2_data_2C818[10] = {0x257382CD, 0x2082B782, 0xC882C982, 0xC882C182, 0xC482AB82, 0xA682C482, 0xB582DC82, 0xC182BD81, 0x42000000, 0x00000000};
extern char lbl_2_data_2C840[15] = "Fellow_Partner";
extern char lbl_2_data_2C850[12] = "Fellow_Luki";
extern char lbl_2_data_2C85C[15] = "Fellow_Unicorn";
extern char lbl_2_data_2C86C[16] = "Fellow_Building";
extern char lbl_2_data_2C87C[16] = "Fellow_Toyblock";
extern char lbl_2_data_2C88C[13] = "Fellow_Flame";
extern char lbl_2_data_2C89C[21] = "Fellow_Invisible_Man";
extern char lbl_2_data_2C8B4[18] = "Fellow_Typhoon_Bo";
extern char lbl_2_data_2C8C8[18] = "Fellow_Typhoon_Fu";
extern char lbl_2_data_2C8DC[22] = "Fellow_Typhoon_Kururu";
extern char lbl_2_data_2C8F4[19] = "Fellow_Typhoon_Pot";
extern char lbl_2_data_2C908[16] = "Fellow_Jester_A";
extern char lbl_2_data_2C918[21] = "Fellow_Vegetable_Nel";
extern char lbl_2_data_2C930[21] = "Fellow_Unicorn_Azeru";
extern char lbl_2_data_2C948[20] = "Fellow_Unicorn_Zeke";
extern char lbl_2_data_2C95C[24] = "Fellow_Unicorn_Perserka";

#define HANG() while (true) {}

extern "C" u16 gSavedPlayerKind; // the player's character kind (15 or 16)

struct MapText {
    int mMap;
    const char* mName;
};
#define kMapTexts ((const MapText*)lbl_2_rodata_5EF30)

const MapText* FindMapText(int map) {
    for (int i = 0; i < 18; i++) {
        const MapText* t = &kMapTexts[i];
        if (map == t->mMap) {
            return t;
        }
    }
    HANG();
}

// Walks the map texts, skipping the current map.
struct MapTextIter {
    MapTextIter* Init();
    bool IsEnd();
    void Next();
    const MapText* Get();

    int mIndex;
};


MapTextIter* BeginMapTexts(MapTextIter* it) {
    return it->Init();
}

MapTextIter* MapTextIter::Init() {
    mIndex = -1;
    Next();
    return this;
}

bool MapTextIter::IsEnd() {
    return mIndex >= 18;
}

void MapTextIter::Next() {
    if (mIndex >= 18) {
        return;
    }
    mIndex++;
    if (mIndex >= 18) {
        return;
    }
    const MapText* text = &kMapTexts[mIndex];
    if (text->mMap == gSavedPlayerKind) {
        mIndex++;
    }
}

const MapText* MapTextIter::Get() {
    return &kMapTexts[mIndex];
}
