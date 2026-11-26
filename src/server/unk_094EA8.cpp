// The host's gift and request texts (pointers to the strings in .data).
// Generated from the original's bytes (build/scratch/data2c.py).
#include "types.h"
#include "game/common.h"
#include "game/SCreature.h"

extern void* const lbl_4_rodata_263E0[1];
extern void* const gTextGiftTimeout[1];
extern void* const gTextGiftRefused[1];
extern void* const gTextGiftBagFull[1];
extern void* const gTextGiftShow[1];
extern void* const gTextAskBusy[1];
extern void* const gTextAskBusy2[1];
extern void* const lbl_4_rodata_263FC[1];
extern void* const lbl_4_rodata_26400[1];
extern void* const lbl_4_rodata_26404[1];
extern void* const lbl_4_rodata_26408[1];
extern void* const gHostText9[1];
extern void* const gHostText10[1];
extern void* const gHostText11[1];
extern void* const gHostText12[1];
extern u32 lbl_4_data_109A8[8];
extern u32 lbl_4_data_109C8[4];
extern u32 lbl_4_data_109D8[8];
extern u32 lbl_4_data_109F8[6];
extern u32 lbl_4_data_10A10[3];
extern u32 lbl_4_data_10A1C[6];
extern u32 lbl_4_data_10A34[6];
extern u32 lbl_4_data_10A4C[7];
extern u32 lbl_4_data_10A68[10];
extern u32 lbl_4_data_10A90[10];
extern u32 lbl_4_data_10AB8[11];
extern u32 lbl_4_data_10AE4[7];
extern char lbl_4_data_10B00[16];
extern u32 lbl_4_data_10B10[9];
extern u32 lbl_4_data_10B34[9];

extern void* const lbl_4_rodata_263E0[1] = {(void*)&lbl_4_data_109A8};
extern void* const gTextGiftTimeout[1] = {(void*)&lbl_4_data_109C8};
extern void* const gTextGiftRefused[1] = {(void*)&lbl_4_data_109D8};
extern void* const gTextGiftBagFull[1] = {(void*)&lbl_4_data_109F8};
extern void* const gTextGiftShow[1] = {(void*)&lbl_4_data_10A10};
extern void* const gTextAskBusy[1] = {(void*)&lbl_4_data_10A1C};
extern void* const gTextAskBusy2[1] = {(void*)&lbl_4_data_10A34};
extern void* const lbl_4_rodata_263FC[1] = {(void*)&lbl_4_data_10A4C};
extern void* const lbl_4_rodata_26400[1] = {(void*)&lbl_4_data_10A68};
extern void* const lbl_4_rodata_26404[1] = {(void*)&lbl_4_data_10A90};
extern void* const lbl_4_rodata_26408[1] = {(void*)&lbl_4_data_10AB8};
extern void* const gHostText9[1] = {(void*)&lbl_4_data_10AE4};
extern void* const gHostText10[1] = {(void*)&lbl_4_data_10B00};
extern void* const gHostText11[1] = {(void*)&lbl_4_data_10B10};
extern void* const gHostText12[1] = {(void*)&lbl_4_data_10B34};
extern u32 lbl_4_data_109A8[8] = {0x83818362, 0x835A815B, 0x835782CD, 0x2082C682, 0xC782A982, 0xC882A982, 0xC182BD81, 0x42000000};
extern u32 lbl_4_data_109C8[4] = {0x82ED82BD, 0x82B982C8, 0x82A982C1, 0x82BD0000};
extern u32 lbl_4_data_109D8[8] = {0x82D982A9, 0x82CC82D0, 0x82C682C9, 0x82ED82BD, 0x82B782C2, 0x82E082E8, 0x82E782B5, 0x82A20000};
extern u32 lbl_4_data_109F8[6] = {0x82B182EA, 0x82A282B6, 0x82E582A4, 0x2082E082, 0xC482C882, 0xA2000000};
extern u32 lbl_4_data_10A10[3] = {0x257382F0, 0x82BE82B5, 0x82BD0000};
extern u32 lbl_4_data_10A1C[6] = {0x82D382A9, 0x82AD2082, 0xCB82DE82, 0xC182C482, 0xA282E981, 0x63000000};
extern u32 lbl_4_data_10A34[6] = {0x82AD82BF, 0x82AA82D3, 0x82A482B6, 0x82E782EA, 0x82C482A2, 0x82E90000};
extern u32 lbl_4_data_10A4C[7] = {0x838D834F, 0x83438393, 0x82B582C4, 0x2082A282, 0xAB82A982, 0xA682C182, 0xBD000000};
extern u32 lbl_4_data_10A68[10] = {0x82B782D7, 0x82C482CC, 0x834E8347, 0x8358835E, 0x815B82AA, 0x83688389, 0x834E838D, 0x82C982C8, 0x82C182BD, 0x81490000};
extern u32 lbl_4_data_10A90[10] = {0x257382B3, 0x82F182C6, 0x82CC2082, 0xAB82B882, 0xC882AA20, 0x82DE82B7, 0x82CE82EA, 0x82DC82B5, 0x82BD8142, 0x00000000};
extern u32 lbl_4_data_10AB8[11] = {0x82C482C2, 0x82C882AC, 0x82BF82E5, 0x82A482A9, 0x82E72025, 0x7382B382, 0xF182AA20, 0x82AB82A6, 0x82DC82B5, 0x82BD8142, 0x00000000};
extern u32 lbl_4_data_10AE4[7] = {0x257382AA, 0x2082A883, 0x6F836F82, 0xC982C682, 0xC782AF82, 0xE782EA82, 0xBD814200};
extern char lbl_4_data_10B00[16] = " found %s";
extern u32 lbl_4_data_10B10[9] = {0x82BE82AA, 0x2082B782, 0xC882C982, 0xC882C182, 0xC482AB82, 0xA682C482, 0xB582DC82, 0xC182BD81, 0x42000000};
extern u32 lbl_4_data_10B34[9] = {0x257382CD, 0x2082B782, 0xC882C982, 0xC882C182, 0xC482AB82, 0xA682C482, 0xB582DC82, 0xC182BD81, 0x42000000};
