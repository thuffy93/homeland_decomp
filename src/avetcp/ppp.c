/* AVE-TCP: ppp (m2c draft; see docs/avetcp.md). Names are placeholders.
 * NONMATCHING: m2c draft. */
#include "avetcp/avetcp.h"

/* still largely m2c output: fields are reached by offset */
#define FIELD(expr, type_ptr, offset) (((type_ptr)(expr))[(offset) / sizeof(*(type_ptr)0)])
#define FIELD_B(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern s16 lbl_804D8B50;
extern s16 lbl_804D8B52;
extern s16 lbl_804D8B54;
extern s16 lbl_804D8B56;
extern s16 lbl_804D8B58;
extern s16 lbl_804D8B5A;
extern s16 lbl_804D8B5C;
extern s16 lbl_804D8B5E;
extern s16 lbl_804D8B60;
extern s32 lbl_804D8B64;
extern s32 lbl_804D8B68;
extern s32 lbl_804D8B6C;
extern s32 lbl_804D8B78;
extern s32 lbl_804D8CF0;
extern s32 lbl_804D8CF4;
extern s32 lbl_804D9F10;
extern u16 lbl_804D8B72;
extern u16 lbl_804D9F14;
extern u8 fn_8007A06C[];
extern u8 fn_8007A1F8[];
extern u8 fn_8007A3B8[];
extern u8 fn_8007A504[];
extern u8 fn_8007AC80[];
extern u8 lbl_800F53E0[];
extern u8 lbl_800F53F0[];
extern u8 lbl_800F5408[];
extern u8 lbl_800F5418[];
extern u8 lbl_804A0748[];
extern u8 lbl_804A0820[];
extern u8 lbl_804A0968[];
extern u8 lbl_804A0AB8[];
extern u8 lbl_804A0AF8[];
extern u8 lbl_804A0B10[];
extern u8 lbl_804A0C90[];
extern void *lbl_804A1FE8[]; /* the PPP lock */
extern u8 lbl_804A9118[];
extern u8 lbl_804D8B70;
extern u8 lbl_804D9F16;
extern u8 lbl_804D9F18[];
extern u8 lbl_804D9F20[];
extern u8 lbl_804D9F28[];

s32 fn_80071F20();
s32 fn_80071F24();
s32 * fn_80071F2C();
s32 fn_80071F98();
s32 fn_80071F9C();
s32 fn_80072090();
s32 fn_80072098();
s32 fn_80072270();
s32 fn_8007227C();
s32 fn_80072330();
s16 fn_80072338();
s32 fn_80072340();
s32 fn_800723A0();
s16 fn_80072404();
s16 fn_8007275C();
s16 fn_80072840();
s16 fn_80072A34();
u16 fn_80072A80();
s32 fn_80072C28();
s32 fn_80073DF8();
s32 fn_80073E4C();
s32 fn_80074188();
s32 fn_800741A8();
s32 fn_800743CC();
s32 fn_800748C0();
u32 fn_800748E0();
s32 fn_80074920();
s32 fn_80074940();
s16 fn_80074980();
s16 fn_800758FC();
s16 fn_8007AFE8();
s32 fn_8007B5D8();
s32 fn_8007C51C();
s32 fn_8007C544();
s32 fn_8007C570();
s32 fn_8007C5D4();
u8 ** fn_8007C640();
s16 fn_8007C680();
s32 fn_8007C760();
s32 fn_8007C794();
void * fn_8007C79C();
s32 fn_8007C7E0();
s32 fn_8007C96C();
s32 fn_8007CA5C();
s16 fn_8007D590();
s32 fn_8007D5DC();
s32 fn_8007D5F0();
s32 fn_8007D614();
s32 fn_8007D63C();
s32 fn_8007E214();
s16 fn_8007E288();
s32 fn_8007E318();
s32 fn_8007E3EC();
s16 fn_8007E528();
s16 fn_8007E5A4();
s16 fn_8007E634();
s16 fn_8007E6FC();
s32 fn_8007F944();
s32 fn_8007F94C();
s32 fn_8007FA20();
s32 fn_8007FA48();
s16 fn_8007FA74();
s32 fn_8007FB00();
s32 fn_8007FBCC();
s32 fn_8007FC38();
s32 fn_8007FC5C();
s32 fn_80080B30();
s32 fn_80080C5C();
s32 fn_80080F58();
s16 fn_8008489C();
s32 fn_800848F0();
s32 fn_8008499C();
s16 fn_80084A24();
s32 fn_800A2AF8();
s32 fn_800A474C();
s32 fn_800A4774();
s32 fn_800A47A0();

s32 ppp_term(void);
s16 ppp_init(void);
u8 *fn_80075B6C(void);
u8 *fn_80075BB4(u32 arg0);
void fn_80075C40(void);
s32 ppp_stop(u8 *arg0);
s32 ppp_start(u8 *arg0);
s32 ppp_stat(u8 *arg0);
s16 fn_80075FA0(u8 *arg0);
s32 fn_8007614C(void);
s32 fn_800761B8(void);
s32 fn_800762BC(void);
void fn_80076B98(void);
s32 fn_80076BC0(void);
s32 fn_80076BEC(u8 *arg0);
void fn_80076D20(u8 *arg0);
s32 fn_80076E60(u8 *arg0);
s32 fn_80076E88(u8 *arg0);
void fn_80076EBC(u8 *arg0, s32 arg1);
s32 fn_800770E4(u8 *arg0, u8 *arg1, u8 *arg2);
void fn_80077188(u8 *arg0);
void fn_800771D8(u8 *arg0);
s32 fn_800772D0(u8 *arg0, u8 *arg1, u8 *arg2);
void fn_800776C0(u8 *arg0, u8 *arg1, u8 *arg2);
u8 *fn_800779F4(u8 *arg0);
s32 fn_80077B3C(u8 *arg0);
void fn_80077B70(void);
s16 fn_80077BBC(void);
s32 fn_80077CFC(s16 arg0, s32 arg3);
s32 fn_80077DF0(s16 arg0, s32 arg2);
s32 fn_80077EE4(s16 arg0, u32 arg1);
s32 fn_80077F70(s16 arg0);
s32 fn_80077F94(s16 arg0);
s32 fn_80077FB8(s16 arg0);
s32 fn_80078008(s16 arg0);
s16 fn_80078040(s16 arg0);
s32 fn_800780C0(s16 arg0);
s16 fn_80078104(s16 arg0, s16 arg1);
s32 fn_8007816C(s16 arg0, u8 *arg1);
void fn_800781F4(u8 *arg0);
void fn_800782AC(u8 *arg0, s32 unused1);
void fn_800783BC(u8 *arg0);
void fn_800784B8(u8 *arg0);
void fn_800785C8(u8 *arg0);
void fn_80078758(u8 *arg0, u8 **arg1);
void fn_80079160(u8 *arg0);
s32 fn_800791B8(u8 *arg0);
s32 fn_8007922C(u8 *arg0, u8 arg1, u8 arg2, u8 *arg3);
void fn_80079380(s32 arg0);
s32 fn_800793A4(void);
void fn_800793AC(void);
s32 fn_800793B0(u8 *arg0, s32 arg1);
s32 fn_8007941C(u8 *arg0, s32 arg1);
u16 fn_80079494(u8 *arg0);
s32 fn_80079558(s32 arg0, u8 *arg1, u16 arg2);
u32 fn_800795E8(u8 *arg0, u8 **arg1);
u8 **fn_8007975C(u8 *arg0, s32 arg1, u16 arg2);
s32 fn_800798D8(u8 *arg0);
void fn_80079AAC(u8 *arg0);
s32 fn_80079C98(s16 arg0, u8 *arg1);
s32 fn_80079D14(u8 *arg0, s32 arg1);
s32 fn_80079D4C(u8 *arg0, s32 arg1);
s32 fn_80079D84(u8 *arg0, s32 arg1);
s32 fn_80079DBC(u8 *arg0, s32 arg1);
s32 fn_80079DF4(u8 *arg0, s32 arg1);
s32 fn_80079E2C(u8 *arg0, s32 arg1);
s32 fn_80079E64(u8 *arg0);
void fn_80079EAC(u8 *arg0);
void fn_80079ED4(u8 *arg0);
void fn_80079EE4(u8 *arg0);
void fn_80079F90(u8 *arg0);
void fn_80079FC8(s32 arg0);
void fn_80079FEC(u8 *arg0);

s32 ppp_term(void) {
    if (fn_80072338() == 0) {
        return 0;
    }
    if (((s16) lbl_804D8B5A != 0) && ((s16) lbl_804D8B54 != 0)) {
        fn_80072C28();
        lbl_804D8B54 = 0;
    }
    fn_80072340();
    fn_80076B98();
    fn_8007D614();
    fn_80071F20();
    fn_800A474C();
    fn_80077B70();
    fn_8007FA20();
    fn_8007C51C();
    return 0;
}

s16 ppp_init(void) {
    u8 * var_r28;
    s16 temp_r3;
    s16 var_r30;

    fn_8007C544();
    fn_8007FA48();
    temp_r3 = fn_80077BBC();
    if (temp_r3 < 0) {
        return -1;
    }
    fn_800A4774();
    fn_80071F24();
    fn_8007D63C();
    fn_80076BC0();
    fn_80072098();
    fn_80074940(lbl_804A0748, 0, 0xD8);
    var_r28 = lbl_804A0748;
    var_r30 = 0;
loop_4:
    if (var_r30 < 1) {
        fn_80074960((void*)(var_r28 + 0x1C), (const void*)(FIELD(lbl_804A9118, s32 *, 0x4C)), (u32)(0x60));
        var_r30 += 1;
        var_r28 += 0xD8;
        goto loop_4;
    }
    lbl_804D8B60 = 0;
    lbl_804D8B5E = 0;
    lbl_804D8B5C = 0;
    lbl_804D8B5A = 0;
    lbl_804D8B58 = 0;
    lbl_804D8B54 = 0;
    if (fn_8007FA74() == 0) {
        fn_80080B30(0);
    }
    fn_800723A0();
    return temp_r3;
}

u8 *fn_80075B6C(void) {
    fn_800741A8(lbl_804A1FE8[0]);
    fn_80074188(lbl_804A1FE8[0]);
    return lbl_804A0748 + 0x1C;
}

u8 *fn_80075BB4(u32 arg0) {
    fn_800741A8(lbl_804A1FE8[0]);
    if (arg0 == 0U) {
        fn_80074960((void*)(lbl_804A0748 + 0x1C), (const void*)(FIELD(lbl_804A9118, u32 *, 0x4C)), (u32)(0x60));
    } else {
        fn_80074960((void*)(lbl_804A0748 + 0x1C), (const void*)(arg0), (u32)(0x60));
    }
    fn_80074188(lbl_804A1FE8[0]);
    return lbl_804A0748 + 0x1C;
}

void fn_80075C40(void) {
    ppp_stat(0 /* arity */);
}

s32 ppp_stop(u8 *arg0) {
    u8 stat[0x38];
    s32 t;

    if (fn_80072338() != 0) {
        fn_800741A8(lbl_804A1FE8[0]);
        lbl_804D8B64 = 0;
        if (lbl_804D8B5A != 0) {
            lbl_804D8B5C = 1;
            lbl_804D8B60 = 6;
        } else {
            lbl_804D8B5E = 0;
            lbl_804D8B60 = 0;
        }
        fn_80074188(lbl_804A1FE8[0]);
    }
    if (arg0 == NULL || *(s16 *)arg0 == 0) {
        return 0;
    }
    for (t = 0; t < 300000; t += 200) {
        fn_800743CC(200);
        ppp_stat(stat);
        if (*(s16 *)(stat + 4) == 0) {
            return 0;
        }
    }
    return -1;
}

s32 ppp_start(u8 *arg0) {
    u8 stat[0x38];
    s32 t;

    if (arg0 == NULL) {
        return -1;
    }
    if (fn_80075FA0(arg0) < 0) {
        return -1;
    }
    if (*(s16 *)(arg0 + 4) == 0) {
        return 0;
    }
    for (t = 0; t < 300000; t += 200) {
        fn_800743CC(200);
        ppp_stat(stat);
        switch (*(s16 *)(stat + 4)) {
        case 4:
            return 0;
        case 8:
            return -2;
        case 5:
            return -3;
        }
    }
    return -1;
}

s32 ppp_stat(u8 *arg0) {
    s32 sp10;
    s32 spC;
    u8 *temp_r31;

    if (fn_80072338() == 0) {
        return 0;
    }
    if (arg0 == NULL) {
        return 0;
    }
    fn_800741A8(lbl_804A1FE8[0]);
    temp_r31 = FIELD(lbl_804A0820, u8 **, 0x104);
    if ((u8) FIELD(lbl_804A0820, u8 *, 0x6C) == 5) {
        FIELD(arg0, s16 *, 0) = 1;
    } else {
        FIELD(arg0, s16 *, 0) = 0;
    }
    FIELD(arg0, s32 *, 0x10) = (s32) FIELD(FIELD(lbl_804A0820, u8 **, 0x9C), s32 *, 8);
    FIELD(arg0, s32 *, 0x14) = (s32) FIELD(FIELD(lbl_804A0820, u8 **, 0x9C), s32 *, 0xC);
    FIELD(arg0, s32 *, 0x18) = (s32) FIELD(FIELD(lbl_804A0820, u8 **, 0x9C), s32 *, 0x18);
    FIELD(arg0, s32 *, 0x1C) = (s32) FIELD(FIELD(lbl_804A0820, u8 **, 0x9C), s32 *, 0x1C);
    FIELD(arg0, s32 *, 0x20) = (s32) FIELD(FIELD(lbl_804A0820, u8 **, 0x9C), s32 *, 0x64);
    FIELD(arg0, s32 *, 0x24) = (s32) FIELD(FIELD(lbl_804A0820, u8 **, 0x9C), s32 *, 0x68);
    if ((u8) FIELD(lbl_804A0820, u8 *, 0xD4) == 5) {
        FIELD(arg0, s16 *, 2) = 1;
    } else {
        FIELD(arg0, s16 *, 2) = 0;
    }
    sp10 = FIELD(temp_r31, s32 *, 8);
    spC = FIELD(temp_r31, s32 *, 0xC);
    fn_80074960(arg0 + 0x28, &sp10, 4);
    fn_80074960(arg0 + 0x2C, &spC, 4);
    sp10 = FIELD(temp_r31, s32 *, 0x10);
    spC = FIELD(temp_r31, s32 *, 0x14);
    fn_80074960(arg0 + 0x30, &sp10, 4);
    fn_80074960(arg0 + 0x34, &spC, 4);
    FIELD(arg0, s16 *, 4) = (s16) lbl_804D8B60;
    FIELD(arg0, s32 *, 8) = (s32) lbl_804D8CF4;
    FIELD(arg0, s16 *, 6) = (s16) lbl_804D8B58;
    FIELD(arg0, s16 *, 0xC) = (s16) lbl_804D8B5A;
    fn_80074188(lbl_804A1FE8[0]);
    return 0;
}

s16 fn_80075FA0(u8 *arg0) {
    s32 var_r30;

    if (fn_80072338() == 0) {
        return -1;
    }
    fn_80073E4C(arg0 + 0x38);
    fn_800741A8(lbl_804A1FE8[0]);
    if ((s16) lbl_804D8B5A == 0) {
        FIELD(lbl_804A0748, u16 *, 0) = (u16) FIELD(arg0, u16 *, 0);
        FIELD(lbl_804A0748, s16 *, 2) = (s16) FIELD(arg0, s16 *, 2);
        lbl_804D8B52 = FIELD(arg0, s16 *, 2);
        FIELD(lbl_804A0748, s16 *, 4) = (s16) FIELD(arg0, s16 *, 4);
        FIELD(lbl_804A0748, s32 *, 0xC) = (s32) FIELD(arg0, s32 *, 8);
        FIELD(lbl_804A0748, s32 *, 0x10) = (s32) FIELD(arg0, s32 *, 0xC);
        FIELD(lbl_804A0748, s32 *, 0x14) = (s32) FIELD(arg0, s32 *, 0x10);
        FIELD(lbl_804A0748, s32 *, 0x18) = (s32) FIELD(arg0, s32 *, 0x14);
        fn_80074960(lbl_804A0748 + 0x7C, arg0 + 0x18, 0xA);
        fn_80074960(lbl_804A0748 + 0x88, arg0 + 0x24, 0x10);
        fn_80074960(lbl_804A0748 + 0x98, arg0 + 0x34, 0x10);
        if ((s16) FIELD(lbl_804A0748, s16 *, 0x9A) == 0) {
            FIELD(lbl_804A0748, s16 *, 0x9A) = (s16) FIELD(lbl_804A0AF8, s16 *, 0x14);
        }
        FIELD(lbl_804A0748, s32 *, 0xA8) = (s32) FIELD(arg0, s32 *, 0x44);
        FIELD(lbl_804A0748, s32 *, 0xAC) = (s32) FIELD(arg0, s32 *, 0x48);
        FIELD(lbl_804A0748, s32 *, 0xB0) = (s32) FIELD(arg0, s32 *, 0x4C);
        FIELD(lbl_804A0748, s32 *, 0xB4) = (s32) FIELD(arg0, s32 *, 0x50);
        FIELD(lbl_804A0748, s32 *, 0xB8) = (s32) FIELD(arg0, s32 *, 0x54);
        FIELD(lbl_804A0748, s32 *, 0xBC) = (s32) FIELD(arg0, s32 *, 0x58);
        fn_80074960(lbl_804A0748 + 0xC0, arg0 + 0x5C, 8);
        fn_80074960(lbl_804A0748 + 0xC8, arg0 + 0x64, 8);
        lbl_804D8B60 = 1;
        lbl_804D8B58 = 0;
        lbl_804D8B5E = 1;
        lbl_804D8B68 = (s32) FIELD(lbl_804A0748, u16 *, 0);
        lbl_804D8B64 = FIELD(lbl_804A0748, s32 *, 0x18);
        if (FIELD(lbl_804A0748, u16 *, 0) & 4) {
            lbl_804D8B50 = 1;
        } else {
            lbl_804D8B50 = 0;
        }
        fn_80072098();
        var_r30 = 0;
    } else {
        var_r30 = -1;
    }
    fn_80074188(lbl_804A1FE8[0]);
    return var_r30;
}

s32 fn_8007614C(void) {
    s32 sp8;

    fn_80073DF8(&sp8);
    if (((s16) lbl_804D8B60 == 5) || ((s16) lbl_804D8B5C != 0) || ((u32) (sp8 - FIELD(lbl_804A0748, s32 *, 8)) > -0x15A0U)) {
        return 1;
    }
    return 0;
}

typedef struct Ov_fn_800761B8_0 {
    u8 unk0[0x22];
    s16 m22;
    u8 unk24[0x3C];
    u32 m60;
    u8 unk64[0x74];
    u8 mD8;
    u8 unkD9[0x3];
    u8 mDC;
} Ov_fn_800761B8_0;
s32 fn_800761B8(void) {
    fn_800782AC((u8 *)(lbl_804A0748 + 0xDC), (s32)(lbl_804A0748));
    if ((u8) ((Ov_fn_800761B8_0 *)(lbl_804A0748))->mDC == 6) {
loop_3:
        if ((u8) ((Ov_fn_800761B8_0 *)(lbl_804A0748))->mD8 != 0) {
            fn_80074188(FIELD_B(lbl_804A1FE8, s32 *, 0));
            fn_8007FB00();
            fn_800743CC(FIELD_B(lbl_804A1FE8, s16 *, 8));
            fn_800741A8(FIELD_B(lbl_804A1FE8, s32 *, 0));
            goto loop_3;
        }
    }
    lbl_804D8B5C = 0;
    lbl_804D8B60 = 7;
    fn_8007E214(0);
    if (((s16) ((Ov_fn_800761B8_0 *)(lbl_804A0748))->m22 != 0) && ((u32) ((Ov_fn_800761B8_0 *)(lbl_804A0748))->m60 != 0U) && (fn_800748E0() != 0U)) {
        fn_800A47A0(((Ov_fn_800761B8_0 *)(lbl_804A0748))->m60, lbl_804A0748);
    }
    if ((s16) lbl_804D8B54 != 0) {
        fn_80072C28();
        lbl_804D8B54 = 0;
    }
    lbl_804D8B5A = 0;
    lbl_804D8B5E = 0;
    lbl_804D8B5C = 0;
    lbl_804D8B60 = 0;
    return 0;
}

s32 fn_800762BC(void) {
    s32 sp28;
    s32 sp24;
    u16 sp22;
    u16 sp20;
    s32 sp1C;
    u16 sp1A;
    u16 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s16 temp_r3;
    s16 temp_r3_2;
    s16 temp_r3_3;
    s16 temp_r3_4;
    s16 temp_r3_5;
    s16 temp_r3_6;
    s16 temp_r3_7;
    s16 var_r0;
    s16 var_r30;
    s32 temp_r0;
    u32 temp_r29;

    lbl_804D8B5E = 0;
    lbl_804D8B60 = 2;
    fn_80073DF8(&lbl_804D8B6C);
    lbl_804D8B5A = 1;
    if ((fn_8007E6FC(0, 0, lbl_804A0748) != 0) || ((s16) lbl_804D8B5C != 0)) {
        if ((s16) lbl_804D8B5C != 0) {
            lbl_804D8B58 = 0xD;
        } else {
            lbl_804D8B58 = 1;
        }
        lbl_804D8B60 = 8;
        if (((s32 (*)(s16, s32)) FIELD(lbl_804A0748, s32 (**)(s16, s32), 0x18)) != NULL) {
            fn_80074188(lbl_804A1FE8[0]);
            FIELD(lbl_804A0748, s32 (**)(s16, s32), 0x18)(lbl_804D8B58, 0);
            fn_800741A8(lbl_804A1FE8[0]);
        }
        return 0;
    }
    if (!(FIELD(lbl_804A0748, u16 *, 0) & 4)) {
        if (((s16) FIELD(lbl_804A0748, s16 *, 0x8A) == 1) && (fn_80072A34(0) != 0)) {
            lbl_804D8B58 = 1;
            lbl_804D8B60 = 8;
            if (((s32 (*)(s16, s32)) FIELD(lbl_804A0748, s32 (**)(s16, s32), 0x18)) != NULL) {
                fn_80074188(lbl_804A1FE8[0]);
                FIELD(lbl_804A0748, s32 (**)(s16, s32), 0x18)(lbl_804D8B58, 0);
                fn_800741A8(lbl_804A1FE8[0]);
            }
            return 0;
        }
        if ((s16) FIELD(lbl_804A0748, s16 *, 0x1C) != 0) {
            var_r0 = fn_80072840(FIELD(lbl_804A0748, s32 *, 0x68), FIELD(lbl_804A0748, s32 *, 0x6C), FIELD(lbl_804A0748, s32 *, 0x70), FIELD(lbl_804A0748, s32 *, 0x74), FIELD(lbl_804A0748, s32 *, 0x78));
        } else {
            var_r0 = fn_80072840(0, 0, 0, 0, 0);
        }
        if (var_r0 != 0) {
            lbl_804D8B58 = 1;
            lbl_804D8B60 = 8;
            if (((s32 (*)(s16, s32)) FIELD(lbl_804A0748, s32 (**)(s16, s32), 0x18)) != NULL) {
                fn_80074188(lbl_804A1FE8[0]);
                FIELD(lbl_804A0748, s32 (**)(s16, s32), 0x18)(lbl_804D8B58, 0);
                fn_800741A8(lbl_804A1FE8[0]);
            }
            return 0;
        }
        if (FIELD(lbl_804A0748, u16 *, 0) & 2) {
            lbl_804D8B60 = 0xA;
            goto block_50;
        }
        if ((s16) FIELD(lbl_804A0748, s16 *, 0x1E) != 0) {
            temp_r3 = fn_800758FC(lbl_804A0748);
            if (temp_r3 != 0) {
                lbl_804D8B58 = temp_r3;
                lbl_804D8B60 = 8;
                if (((s32 (*)(s16, s32)) FIELD(lbl_804A0748, s32 (**)(s16, s32), 0x18)) != NULL) {
                    fn_80074188(lbl_804A1FE8[0]);
                    FIELD(lbl_804A0748, s32 (**)(s16, s32), 0x18)(lbl_804D8B58, 0);
                    fn_800741A8(lbl_804A1FE8[0]);
                }
                return 0;
            }
        }
        goto block_28;
    }
block_28:
    if ((s16) FIELD(lbl_804A0748, s16 *, 0x20) != 0) {
        temp_r29 = FIELD(lbl_804A0748, s16 *, 0x8C) * 0x3E8;
        fn_80073DF8(&spC);
loop_30:
        if (fn_80072A80() == 0) {
            if (!(FIELD(lbl_804A0748, u16 *, 0) & 4)) {
                temp_r3_2 = fn_8007275C();
                if (temp_r3_2 >= 0) {
                    if (temp_r3_2 != 0) {
                        lbl_804D8B58 = temp_r3_2;
                        lbl_804D8B60 = 8;
                        if (((s32 (*)(s16, s32)) FIELD(lbl_804A0748, s32 (**)(s16, s32), 0x18)) != NULL) {
                            fn_80074188(lbl_804A1FE8[0]);
                            FIELD(lbl_804A0748, s32 (**)(s16, s32), 0x18)(lbl_804D8B58, 0);
                            fn_800741A8(lbl_804A1FE8[0]);
                        }
                        return 0;
                    }
                    goto block_50;
                }
                goto block_41;
            }
            temp_r3_3 = fn_80072404();
            if (temp_r3_3 != 0) {
                lbl_804D8B58 = temp_r3_3;
                lbl_804D8B60 = 8;
                if (((s32 (*)(s16, s32)) FIELD(lbl_804A0748, s32 (**)(s16, s32), 0x18)) != NULL) {
                    fn_80074188(lbl_804A1FE8[0]);
                    FIELD(lbl_804A0748, s32 (**)(s16, s32), 0x18)(lbl_804D8B58, 0);
                    fn_800741A8(lbl_804A1FE8[0]);
                }
                return 0;
            }
block_41:
            fn_80073DF8(&sp10);
            if (((s16) lbl_804D8B5C != 0) || ((u32) (sp10 - spC) > temp_r29)) {
                if ((s16) lbl_804D8B5C != 0) {
                    lbl_804D8B58 = 0xD;
                } else {
                    lbl_804D8B58 = 0xC;
                }
                lbl_804D8B60 = 8;
                if (((s32 (*)(s16, s32)) FIELD(lbl_804A0748, s32 (**)(s16, s32), 0x18)) != NULL) {
                    fn_80074188(lbl_804A1FE8[0]);
                    FIELD(lbl_804A0748, s32 (**)(s16, s32), 0x18)(lbl_804D8B58, 0);
                    fn_800741A8(lbl_804A1FE8[0]);
                }
                return 0;
            }
            fn_80074188(lbl_804A1FE8[0]);
            fn_800743CC(0x64);
            fn_800741A8(lbl_804A1FE8[0]);
            goto loop_30;
        }
        goto block_50;
    }
block_50:
    if (FIELD(lbl_804A0748, u16 *, 0) & 2) {
        lbl_804D8B60 = 0xA;
loop_53:
        if ((s16) lbl_804D8B60 == 0xA) {
            fn_80074188(lbl_804A1FE8[0]);
            fn_800743CC(0x64);
            fn_8007FB00();
            fn_800741A8(lbl_804A1FE8[0]);
            goto loop_53;
        }
        if ((s16) lbl_804D8B60 != 1) {
            if (((s32 (*)(s16, s32)) FIELD(lbl_804A0748, s32 (**)(s16, s32), 0x18)) != NULL) {
                fn_80074188(lbl_804A1FE8[0]);
                lbl_804D8B58 = 1;
                FIELD(lbl_804A0748, s32 (**)(s16, s32), 0x18)(lbl_804D8B58, 0);
                fn_800741A8(lbl_804A1FE8[0]);
            }
            return 0;
        }
        goto block_58;
    }
block_58:
    fn_80074188(lbl_804A1FE8[0]);
    fn_800743CC(0x1F4);
    fn_800741A8(lbl_804A1FE8[0]);
    lbl_804D8B60 = 3;
    lbl_804D8B56 = 0;
    fn_80073DF8(lbl_804A0748 + 8);
    if (FIELD(lbl_804A0748, u16 *, 0) & 4) {
        sp14 = -1;
        sp18 = 1;
        var_r30 = 1;
        sp20 = 0x5AE;
        sp22 = 1;
    } else {
        sp14 = 0xA0000;
        sp18 = FIELD(lbl_804A0748, u16 *, 0xA0);
        sp20 = FIELD(lbl_804A0748, u16 *, 0x9A);
        sp22 = FIELD(lbl_804A0748, u16 *, 0xA2);
        var_r30 = FIELD(lbl_804A0748, s16 *, 0xA4);
    }
    sp1A = FIELD(lbl_804A0748, u16 *, 0x98);
    sp1C = FIELD(lbl_804A0748, s32 *, 0x9C);
    sp24 = FIELD(lbl_804A0748, s32 *, 0xC);
    sp28 = FIELD(lbl_804A0748, s32 *, 0x10);
    if (fn_8007E634(&sp14) != 0) {
        lbl_804D8B58 = 5;
        lbl_804D8B60 = 8;
        if (((s32 (*)(s16, s32)) FIELD(lbl_804A0748, s32 (**)(s16, s32), 0x18)) != NULL) {
            fn_80074188(lbl_804A1FE8[0]);
            FIELD(lbl_804A0748, s32 (**)(s16, s32), 0x18)(lbl_804D8B58, 0);
            fn_800741A8(lbl_804A1FE8[0]);
        }
        return 0;
    }
    if (((s16) FIELD(lbl_804A0748, s16 *, 2) == 6) || ((s16) FIELD(lbl_804A0748, s16 *, 2) == 0)) {
        fn_8007E318(0, lbl_804A0748 + 0xC0, lbl_804A0748 + 0xC8);
    }
    fn_8007E3EC(var_r30, FIELD(lbl_804A0748, s32 *, 0xA8), FIELD(lbl_804A0748, s32 *, 0xAC), FIELD(lbl_804A0748, s32 *, 0xB0), FIELD(lbl_804A0748, s32 *, 0xB4), FIELD(lbl_804A0748, s32 *, 0xB8), FIELD(lbl_804A0748, s32 *, 0xBC));
    lbl_804D8B78 = 0;
loop_69:
    if (fn_8007AFE8(lbl_804A0748 + 0xDC) != 0) {
        lbl_804D8B58 = 5;
        lbl_804D8B60 = 8;
        if (((s32 (*)(s16, s32)) FIELD(lbl_804A0748, s32 (**)(s16, s32), 0x18)) != NULL) {
            fn_80074188(lbl_804A1FE8[0]);
            FIELD(lbl_804A0748, s32 (**)(s16, s32), 0x18)(lbl_804D8B58, 0);
            fn_800741A8(lbl_804A1FE8[0]);
        }
        return 0;
    }
    temp_r0 = (s16) FIELD(lbl_804A0748, u16 *, 0x98) & 0x7F;
    switch (temp_r0) {                              /* irregular */
    case 0:
        temp_r3_4 = fn_8007E5A4(FIELD(lbl_804A0748, s32 *, 0xC), FIELD(lbl_804A0748, s32 *, 0x10));
        if (temp_r3_4 != -0x12) {
            if (temp_r3_4 != 0) {
                if (((s32 (*)(s16, s32)) FIELD(lbl_804A0748, s32 (**)(s16, s32), 0x18)) != NULL) {
                    fn_80074188(lbl_804A1FE8[0]);
                    FIELD(lbl_804A0748, s32 (**)(s16, s32), 0x18)(lbl_804D8B58, 0);
                    fn_800741A8(lbl_804A1FE8[0]);
                }
                return 0;
            }
        default:
block_101:
            if (fn_8007E288() != 0) {
                lbl_804D8B58 = 7;
                lbl_804D8B60 = 8;
                if (((s32 (*)(s16, s32)) FIELD(lbl_804A0748, s32 (**)(s16, s32), 0x18)) != NULL) {
                    fn_80074188(lbl_804A1FE8[0]);
                    FIELD(lbl_804A0748, s32 (**)(s16, s32), 0x18)(lbl_804D8B58, 0);
                    fn_800741A8(lbl_804A1FE8[0]);
                }
                return 0;
            }
            lbl_804D8B60 = 4;
            if (((s32 (*)(s16, s32)) FIELD(lbl_804A0748, s32 (**)(s16, s32), 0x18)) != NULL) {
                fn_80074188(lbl_804A1FE8[0]);
                FIELD(lbl_804A0748, s32 (**)(s16, s32), 0x18)(0, lbl_804D8CF0);
                fn_800741A8(lbl_804A1FE8[0]);
            }
            return 0;
        }
        goto loop_69;
    case 2:
        temp_r3_5 = fn_8007E528(FIELD(lbl_804A0748, s32 *, 0xC), FIELD(lbl_804A0748, s32 *, 0x10));
        if (temp_r3_5 != -0x12) {
            if (temp_r3_5 != 0) {
                if (((s32 (*)(s16, s32)) FIELD(lbl_804A0748, s32 (**)(s16, s32), 0x18)) != NULL) {
                    fn_80074188(lbl_804A1FE8[0]);
                    FIELD(lbl_804A0748, s32 (**)(s16, s32), 0x18)(lbl_804D8B58, 0);
                    fn_800741A8(lbl_804A1FE8[0]);
                }
                return 0;
            }
            goto block_101;
        }
        goto loop_69;
    case 4:
        if ((u16) FIELD(FIELD(lbl_804A0748, u8 **, 0x10C), u16 *, 0x58) == -0x3FDDU) {
            temp_r3_6 = fn_8007E5A4(FIELD(lbl_804A0748, s32 *, 0xC), FIELD(lbl_804A0748, s32 *, 0x10));
            if (temp_r3_6 != -0x12) {
                if (temp_r3_6 != 0) {
                    if (((s32 (*)(s16, s32)) FIELD(lbl_804A0748, s32 (**)(s16, s32), 0x18)) != NULL) {
                        fn_80074188(lbl_804A1FE8[0]);
                        FIELD(lbl_804A0748, s32 (**)(s16, s32), 0x18)(lbl_804D8B58, 0);
                        fn_800741A8(lbl_804A1FE8[0]);
                    }
                    return 0;
                }
                goto block_101;
            }
            goto loop_69;
        }
        if ((u16) FIELD((FIELD(lbl_804A0748, u8 **, 0x10C) + 0x34), u16 *, 0x24) == -0x3DDDU) {
            temp_r3_7 = fn_8007E528(FIELD(lbl_804A0748, s32 *, 0xC), FIELD(lbl_804A0748, s32 *, 0x10));
            if (temp_r3_7 != -0x12) {
                if (temp_r3_7 != 0) {
                    if (((s32 (*)(s16, s32)) FIELD(lbl_804A0748, s32 (**)(s16, s32), 0x18)) != NULL) {
                        fn_80074188(lbl_804A1FE8[0]);
                        FIELD(lbl_804A0748, s32 (**)(s16, s32), 0x18)(lbl_804D8B58, 0);
                        fn_800741A8(lbl_804A1FE8[0]);
                    }
                    return 0;
                }
                goto block_101;
            }
            goto loop_69;
        }
        goto block_101;
    }
}

void fn_80076B98(void) {
    fn_80071F98(lbl_804A0AB8);
}

s32 fn_80076BC0(void) {
    fn_80071F9C(lbl_804A0AB8);
    return 0;
}

s32 fn_80076BEC(u8 *arg0) {
    u8 *temp_r29;

    temp_r29 = FIELD(arg0, u8 **, 0xC);
    if (lbl_804D8B68 & 2) {
        fn_80079380((s32)(arg0));
        fn_8007922C(arg0, 1, 0, fn_800779F4(arg0));
    }
    FIELD(arg0, s16 *, 8) = 0;
loop_13:
    if ((u8) FIELD(arg0, u8 *, 0) == 5) {
        FIELD(arg0, s16 *, 8) = 0;
        return 0;
    }
    if ((fn_8007614C() != 0) || ((s16) FIELD(arg0, s16 *, 8) != 0) || ((u8) *temp_r29 == 4)) {
        FIELD(arg0, s16 *, 8) = 0;
        if ((s16) lbl_804D8B56 != 0) {
            lbl_804D8B58 = 6;
        } else {
            lbl_804D8B58 = 5;
        }
        lbl_804D8B60 = 8;
        return -0x11;
    }
    if ((u8) FIELD(lbl_804A0820, u8 *, 4) != 5) {
        return -0x12;
    }
    fn_80074188(lbl_804A1FE8[0]);
    fn_800743CC(0x64);
    fn_8007FB00();
    fn_800741A8(lbl_804A1FE8[0]);
    goto loop_13;
}

void fn_80076D20(u8 *arg0) {
    u8 temp_r5;
    u8 *temp_r4;
    u8 *temp_r6;
    u8 *temp_r7;

    temp_r4 = arg0 + 0xA0;
    if ((u32) FIELD(arg0, u32 *, 0xD0) == 0U) {
        FIELD(lbl_804A0968, void **, 0x114) = (void *)lbl_804D9F18;
        FIELD(lbl_804A0968, s16 *, 0x118) = 0xC223;
        FIELD(lbl_804A0968, s16 *, 0x11A) = 0x70;
        FIELD(lbl_804A0968, s8 *, 0x11C) = 3;
        FIELD(lbl_804A0968, s8 *, 0x11F) = 0;
        FIELD(lbl_804A0968, u8 *, 0x11D) = (u8) FIELD(lbl_804A0968, u8 *, 0x18C);
        temp_r7 = lbl_804A0968 + 0x114;
        temp_r6 = lbl_804A0968 + 0x100;
        FIELD(lbl_804A0968, u8 *, 0x11E) = (u8) FIELD(lbl_804A0968, u8 *, 0x18D);
        FIELD(lbl_804A0968, s32 *, 0x120) = (s32) (FIELD(lbl_804A0968, u16 *, 0x18E) * 0x3E8);
        FIELD(lbl_804A0968, void **, 0x124) = (void *)fn_800793AC;
        FIELD(lbl_804A0968, void **, 0x128) = (void *)fn_800793AC;
        FIELD(lbl_804A0968, void **, 0x12C) = (void *)fn_800793AC;
        FIELD(lbl_804A0968, void **, 0x130) = (void *)fn_800793AC;
        FIELD(lbl_804A0968, void **, 0x134) = (void *)fn_800793AC;
        FIELD(lbl_804A0968, void **, 0x138) = (void *)fn_800793AC;
        FIELD(lbl_804A0968, void **, 0x13C) = (void *)fn_800779F4;
        FIELD(lbl_804A0968, s32 (**)(), 0x140) = fn_800793A4;
        FIELD(lbl_804A0968, s32 (**)(), 0x144) = fn_800793A4;
        FIELD(lbl_804A0968, s32 (**)(), 0x148) = fn_800793A4;
        FIELD(lbl_804A0968, s32 (**)(), 0x14C) = fn_800793A4;
        FIELD(temp_r4, u8 **, 0xC) = arg0;
        FIELD(temp_r4, u8 **, 0x2C) = temp_r7;
        FIELD(temp_r4, u8 **, 0x30) = temp_r6;
        FIELD(temp_r4, u8 *, 4) = (u8) FIELD(FIELD(temp_r4, u8 **, 0x2C), u8 *, 9);
        FIELD(temp_r4, u8 *, 7) = (u8) FIELD(FIELD(temp_r4, u8 **, 0x2C), u8 *, 0xA);
        FIELD(temp_r4, u8 *, 5) = (u8) FIELD(FIELD(temp_r4, u8 **, 0x2C), u8 *, 0xB);
        FIELD(arg0, s8 *, 0xA0) = 0;
        FIELD(temp_r4, u8 *, 3) = (u8) FIELD(temp_r4, u8 *, 4);
        temp_r5 = FIELD(temp_r4, u8 *, 7);
        FIELD(temp_r4, u8 *, 6) = temp_r5;
        FIELD(temp_r4, void **, 0x20) = (void *)fn_800771D8;
        FIELD(temp_r4, u8 **, 0x24) = temp_r4;
        fn_8007FBCC(temp_r4 + 0x10, FIELD(FIELD(temp_r4, u8 **, 0x2C), s32 *, 0xC), temp_r5, temp_r6, temp_r7, fn_800793A4, fn_800779F4, fn_800793AC);
    }
}

s32 fn_80076E60(u8 *arg0) {
    FIELD(arg0, s8 *, 0xA0) = 2;
    FIELD(arg0, u8 *, 0xA2) = (u8) (FIELD(arg0, u8 *, 0xA2) | 0x20);
    FIELD(arg0, u8 *, 2) = (u8) (FIELD(arg0, u8 *, 2) | 0x20);
    return 0;
}

s32 fn_80076E88(u8 *arg0) {
    u8 *temp_r4;

    temp_r4 = arg0 + 0xA0;
    FIELD(arg0, s8 *, 0xA0) = 1;
    FIELD(arg0, u8 *, 0xA2) = (u8) (FIELD(arg0, u8 *, 0xA2) | 0x10);
    FIELD(arg0, u8 *, 2) = (u8) (FIELD(arg0, u8 *, 2) | 0x10);
    FIELD(temp_r4, u8 *, 3) = (u8) FIELD(temp_r4, u8 *, 4);
    return 0;
}

void fn_80076EBC(u8 *arg0, s32 arg1) {
    s16 sp12;
    u8 sp10;
    s32 spC;
    s16 var_r5;
    s16 var_r5_2;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 *temp_r30;
    u8 *temp_r30_2;
    u8 *temp_r30_3;
    u8 *temp_r30_4;

    spC = arg1;
    if (fn_8007941C((u8 *)((u8*)&sp10), (s32)((u8*)&spC)) != -1) {
        sp12 -= 4;
        fn_8007C760(&spC, (u16) sp12);
        switch ((s32) sp10) {                       /* irregular */
        case 1:
            fn_800776C0((u8 *)(arg0), (u8 *)((u8*)&sp10), (u8 *)(spC));
            return;
        case 2:
            if (fn_800772D0((u8 *)(arg0), (u8 *)((u8*)&sp10), (u8 *)(spC)) == 0) {
                if (lbl_804D8B68 & 2) {
                    temp_r30 = FIELD(arg0, u8 **, 0xC);
                    fn_8007FC38(arg0 + 0x10);
                    temp_r0 = FIELD(arg0, u8 *, 2) & 0xFFFFFFEF;
                    FIELD(arg0, u8 *, 2) = temp_r0;
                    if (!(temp_r0 & 0x10)) {
                        FIELD(arg0, s8 *, 0) = 5;
                    }
                    FIELD(temp_r30, u8 *, 2) = (u8) (FIELD(temp_r30, u8 *, 2) & 0xFFFFFFEF);
                    FIELD(temp_r30, u8 *, 2) = (u8) (FIELD(temp_r30, u8 *, 2) & 0xFFFFFFDF);
                    fn_8007B5D8(temp_r30);
                    return;
                }
                temp_r30_2 = FIELD(arg0, u8 **, 0xC);
                fn_8007FC38(arg0 + 0x10);
                temp_r0_2 = FIELD(arg0, u8 *, 2) & 0xFFFFFFDF;
                FIELD(arg0, u8 *, 2) = temp_r0_2;
                if (!(temp_r0_2 & 0x10)) {
                    FIELD(arg0, s8 *, 0) = 5;
                }
                FIELD(temp_r30_2, u8 *, 2) = (u8) (FIELD(temp_r30_2, u8 *, 2) & 0xFFFFFFDF);
                fn_8007B5D8(temp_r30_2);
                return;
            }
            break;
        case 3:
            var_r5 = FIELD(lbl_804A0968, s16 *, 0x18A);
            if (var_r5 < sp12) {

            } else {
                var_r5 = sp12;
            }
            fn_8007C570(spC, FIELD(lbl_804A0968, s32 *, 0x174), var_r5);
            fn_80072090();
            fn_8007FC38(arg0 + 0x10);
            temp_r30_3 = FIELD(arg0, u8 **, 0xC);
            fn_8007FC38(arg0 + 0x10);
            temp_r0_3 = FIELD(arg0, u8 *, 2) & 0xFFFFFFEF;
            FIELD(arg0, u8 *, 2) = temp_r0_3;
            if (!(temp_r0_3 & 0x10)) {
                FIELD(arg0, s8 *, 0) = 5;
            }
            FIELD(temp_r30_3, u8 *, 2) = (u8) (FIELD(temp_r30_3, u8 *, 2) & 0xFFFFFFEF);
            FIELD(temp_r30_3, u8 *, 2) = (u8) (FIELD(temp_r30_3, u8 *, 2) & 0xFFFFFFDF);
            fn_8007B5D8(temp_r30_3);
            return;
        case 4:
            var_r5_2 = FIELD(lbl_804A0968, s16 *, 0x18A);
            if (var_r5_2 < sp12) {

            } else {
                var_r5_2 = sp12;
            }
            fn_8007C570(spC, FIELD(lbl_804A0968, s32 *, 0x174), var_r5_2);
            fn_80072090();
            fn_8007FC38(arg0 + 0x10);
            temp_r30_4 = FIELD(arg0, u8 **, 0xC);
            fn_800782AC(temp_r30_4 + 0xA0, arg1 /* arity */);
            fn_800782AC(temp_r30_4 + 4, arg1 /* arity */);
            FIELD(arg0, s16 *, 8) = 1;
            lbl_804D8B56 = 1;
            break;
        }
    }
}

s32 fn_800770E4(u8 *arg0, u8 *arg1, u8 *arg2) {
    u8 *temp_r30;

    temp_r30 = FIELD(arg2, u8 **, 0x30);
    if (fn_800748E0(lbl_804A0968) >= 0x80U) {
        FIELD(arg0, s8 *, 0x7F) = 0;
    }
    if (fn_800748E0(arg1) >= 0x80U) {
        FIELD(arg1, s8 *, 0x7F) = 0;
    }
    fn_800748C0(lbl_804A0968, arg0);
    fn_800748C0(lbl_804A0968 + 0x80, arg1);
    FIELD(temp_r30, void **, 0) = (void *)lbl_804A0968;
    FIELD(temp_r30, u8 **, 4) = (void *) (lbl_804A0968 + 0x80);
    return 0;
}

void fn_80077188(u8 *arg0) {
    if ((u32) FIELD(arg0, u32 *, 0x30) != 0U) {
        FIELD(arg0, s8 *, 2) = 0;
        fn_8007FC38(arg0 + 0x10);
        FIELD(arg0, s8 *, 0) = 0;
    }
}

void fn_800771D8(u8 *arg0) {
    s32 temp_r30_2;
    s32 temp_r30_3;
    u8 *temp_r30;

    temp_r30 = FIELD(arg0, u8 **, 0x30);
    if ((s16) FIELD(temp_r30, s16 *, 0xC) != 0) {
        if ((u8) FIELD(arg0, u8 *, 3) != 0) {
            FIELD(temp_r30, void **, 8) = (void *)lbl_800F53E0;
            fn_800791B8(arg0);
            return;
        }
        FIELD(temp_r30, void **, 8) = (void *)lbl_800F53F0;
        temp_r30_2 = FIELD(arg0, s32 *, 0xC);
        fn_800782AC((u8 *)(temp_r30_2 + 0xA0), 0);
        fn_800782AC((u8 *)(temp_r30_2 + 4), 0);
        FIELD(arg0, s16 *, 8) = 1;
        return;
    }
    if ((u8) FIELD(arg0, u8 *, 3) != 0) {
        fn_8007922C((u8 *)(arg0), (u8)(2), (u8)(FIELD(temp_r30, u8 *, 0xE)), (u8 *)(fn_8007C5D4(FIELD(lbl_804A0AB8, s32 *, 0x1C), FIELD(temp_r30, u16 *, 0x10))));
        fn_8007FC5C(arg0 + 0x10);
        FIELD(arg0, u8 *, 3) = (u8) (FIELD(arg0, u8 *, 3) - 1);
        return;
    }
    temp_r30_3 = FIELD(arg0, s32 *, 0xC);
    fn_800782AC((u8 *)(temp_r30_3 + 0xA0), 0);
    fn_800782AC((u8 *)(temp_r30_3 + 4), 0);
    FIELD(arg0, s16 *, 8) = 1;
}

s32 fn_800772D0(u8 *arg0, u8 *arg1, u8 *arg2) {
    s32 sp14;
    u8 *sp10;
    s32 *var_r23_2;
    s16 temp_r28;
    s16 var_r0;
    s16 var_r22_3;
    s16 var_r3_2;
    s32 var_r21_2;
    s32 var_r22;
    s32 var_r23;
    s32 var_r3;
    s32 var_r3_3;
    s32 var_r4;
    s32 var_r4_2;
    u8 *temp_r3;
    u8 *temp_r3_2;
    u8 *var_r21;
    u8 *var_r22_2;
    u8 *var_r25;
    u8 *var_r26;
    u8 var_r0_2;
    u8 var_r0_3;
    u8 var_r22_4;
    u8 *temp_r27;

    var_r26 = NULL;
    var_r25 = NULL;
    var_r23_2 = NULL;
    sp10 = arg2;
    temp_r27 = FIELD(arg0, u8 **, 0x30);
    if ((u8) FIELD(arg1, u8 *, 1) != (u8) FIELD(arg0, u8 *, 1)) {
        return -1;
    }
    temp_r28 = FIELD(arg1, s16 *, 2);
    if (fn_8007C680(&sp10, &lbl_804D8B70, 1) != 1) {
        var_r0 = -1;
    } else {
        var_r0 = (s16) lbl_804D8B70;
    }
    if (var_r0 != -1) {
        var_r25 = FIELD(lbl_804A0968, u8 **, 0x160);
        var_r22 = 0;
        var_r21 = var_r25;
loop_19:
        if (var_r22 < var_r0) {
            var_r4 = 0;
            var_r3 = 0;
            if ((&sp10 != NULL) && (sp10 != NULL)) {
                var_r3 = 1;
            }
            if ((var_r3 != 0) && ((u16) FIELD(sp10, u16 *, 4) > 1U)) {
                var_r4 = 1;
            }
            if (var_r4 != 0) {
                FIELD(sp10, u16 *, 4) = (u16) (FIELD(sp10, u16 *, 4) - 1);
                temp_r3 = FIELD(sp10, u8 **, 0);
                FIELD(sp10, u8 **, 0) = (u8 *) (temp_r3 + 1);
                var_r0_2 = *temp_r3;
            } else if (fn_8007C680(&sp10, &lbl_804D8B70, 1) != 1) {
                var_r0_2 = -1U;
            } else {
                var_r0_2 = (u8) (s16) lbl_804D8B70;
            }
            *var_r21 = var_r0_2;
            var_r21 += 1;
            var_r22 += 1;
            goto loop_19;
        }
    }
    var_r3_2 = (temp_r28 - var_r0) - 1;
    if (var_r3_2 < 0) {
        var_r3_2 = 0;
    }
    if (var_r3_2 >= 0x80) {
        var_r3_2 = 0x7F;
    }
    if (var_r3_2 != 0) {
        var_r26 = FIELD(lbl_804A0968, u8 **, 0x154);
        var_r21_2 = 0;
        var_r22_2 = var_r26;
loop_38:
        if (var_r21_2 < var_r3_2) {
            var_r4_2 = 0;
            var_r3_3 = 0;
            if ((&sp10 != NULL) && (sp10 != NULL)) {
                var_r3_3 = 1;
            }
            if ((var_r3_3 != 0) && ((u16) FIELD(sp10, u16 *, 4) > 1U)) {
                var_r4_2 = 1;
            }
            if (var_r4_2 != 0) {
                FIELD(sp10, u16 *, 4) = (u16) (FIELD(sp10, u16 *, 4) - 1);
                temp_r3_2 = FIELD(sp10, u8 **, 0);
                FIELD(sp10, u8 **, 0) = (u8 *) (temp_r3_2 + 1);
                var_r0_3 = *temp_r3_2;
            } else if (fn_8007C680(&sp10, &lbl_804D8B70, 1) != 1) {
                var_r0_3 = -1U;
            } else {
                var_r0_3 = (u8) (s16) lbl_804D8B70;
            }
            *var_r22_2 = var_r0_3;
            var_r22_2 += 1;
            var_r21_2 += 1;
            goto loop_38;
        }
        *var_r22_2 = 0;
    }
    if (lbl_804D8B68 & 2) {
        var_r23_2 = fn_80071F2C(var_r26);
        if (var_r23_2 == NULL) {
            fn_800748C0(FIELD(lbl_804A0968, s32 **, 0x170), lbl_804D9F20);
            fn_8007922C((u8 *)(arg0), (u8)(4U), (u8)(FIELD(arg1, u8 *, 1)), (u8 *)(fn_8007C5D4(FIELD(lbl_804A0968, s32 **, 0x170), fn_800748E0(FIELD(lbl_804A0968, s32 **, 0x170)))));
            return -1;
        }
    }
    *FIELD(lbl_804A0968, u8 **, 0x168) = FIELD(arg1, u8 *, 1);
    if (lbl_804D8B68 & 2) {
        fn_800748C0(FIELD(lbl_804A0968, u8 **, 0x168) + 1, var_r23_2);
    } else {
        fn_800748C0(FIELD(lbl_804A0968, u8 **, 0x168) + 1, FIELD(temp_r27, s32 **, 4));
    }
    if (lbl_804D8B68 & 2) {
        var_r22_3 = fn_800748E0(var_r23_2);
    } else {
        var_r22_3 = fn_800748E0(FIELD(temp_r27, s32 **, 4));
    }
    fn_8007CA5C(&sp14);
    fn_8007C96C(&sp14, FIELD(lbl_804A0968, u8 **, 0x168), var_r22_3 + 1);
    fn_8007C96C(&sp14, FIELD(lbl_804A0968, s32 *, 0x158) + 1, lbl_804D8B72);
    fn_8007C7E0(FIELD(lbl_804A0968, s32 **, 0x170), &sp14);
    if (fn_80074920(FIELD(lbl_804A0968, s32 **, 0x170), var_r25, 0x10) == 0) {
        fn_800748C0(FIELD(lbl_804A0968, s32 **, 0x170), lbl_800F5408);
        var_r22_4 = 3;
        var_r23 = 0;
    } else if (lbl_804D8B68 & 2) {
        fn_800748C0(FIELD(lbl_804A0968, s32 **, 0x170), lbl_804D9F20);
        var_r22_4 = 4;
        var_r23 = -1;
    } else {
        fn_800748C0(FIELD(lbl_804A0968, s32 **, 0x170), lbl_800F5408);
        var_r22_4 = 3;
        var_r23 = 0;
    }
    fn_8007922C((u8 *)(arg0), (u8)(var_r22_4), (u8)(FIELD(arg1, u8 *, 1)), (u8 *)(fn_8007C5D4(FIELD(lbl_804A0968, s32 **, 0x170), fn_800748E0(FIELD(lbl_804A0968, s32 **, 0x170)))));
    return var_r23;
}

void fn_800776C0(u8 *arg0, u8 *arg1, u8 *arg2) {
    s32 sp14;
    u8 *sp10;
    s16 temp_r30;
    s16 var_r0;
    s32 temp_r23;
    s32 temp_r30_2;
    s32 var_r24_2;
    s32 var_r25;
    s32 var_r3;
    s32 var_r3_2;
    s32 var_r4;
    s32 var_r4_2;
    u16 temp_r22;
    u16 temp_r22_2;
    u16 var_r0_3;
    u8 *temp_r3;
    u8 *temp_r3_2;
    u8 *var_r24;
    u8 *var_r25_2;
    u8 *var_r27;
    u8 temp_r3_3;
    u8 var_r0_2;
    u8 var_r0_4;
    u8 *temp_r28;

    var_r27 = NULL;
    sp10 = arg2;
    temp_r30 = FIELD(arg1, s16 *, 2);
    temp_r28 = FIELD(arg0, u8 **, 0x30);
    if (fn_8007C680(&sp10, &lbl_804D8B70, 1) != 1) {
        var_r0 = -1;
    } else {
        var_r0 = (s16) lbl_804D8B70;
    }
    if (var_r0 != -1) {
        var_r27 = FIELD(lbl_804A0968, u8 **, 0x15C);
        var_r25 = 0;
        var_r24 = var_r27;
loop_17:
        if (var_r25 < var_r0) {
            var_r4 = 0;
            var_r3 = 0;
            if ((&sp10 != NULL) && (sp10 != NULL)) {
                var_r3 = 1;
            }
            if ((var_r3 != 0) && ((u16) FIELD(sp10, u16 *, 4) > 1U)) {
                var_r4 = 1;
            }
            if (var_r4 != 0) {
                FIELD(sp10, u16 *, 4) = (u16) (FIELD(sp10, u16 *, 4) - 1);
                temp_r3 = FIELD(sp10, u8 **, 0);
                FIELD(sp10, u8 **, 0) = (u8 *) (temp_r3 + 1);
                var_r0_2 = *temp_r3;
            } else if (fn_8007C680(&sp10, &lbl_804D8B70, 1) != 1) {
                var_r0_2 = -1U;
            } else {
                var_r0_2 = (u8) (s16) lbl_804D8B70;
            }
            *var_r24 = var_r0_2;
            var_r24 += 1;
            var_r25 += 1;
            goto loop_17;
        }
    }
    var_r0_3 = (temp_r30 - var_r0) - 1;
    if (var_r0_3 >= 0x80U) {
        var_r0_3 = 0x7F;
    }
    if (var_r0_3 != 0) {
        var_r25_2 = FIELD(lbl_804A0968, u8 **, 0x150);
        var_r24_2 = 0;
loop_34:
        if (var_r24_2 < (s32) var_r0_3) {
            var_r4_2 = 0;
            var_r3_2 = 0;
            if ((&sp10 != NULL) && (sp10 != NULL)) {
                var_r3_2 = 1;
            }
            if ((var_r3_2 != 0) && ((u16) FIELD(sp10, u16 *, 4) > 1U)) {
                var_r4_2 = 1;
            }
            if (var_r4_2 != 0) {
                FIELD(sp10, u16 *, 4) = (u16) (FIELD(sp10, u16 *, 4) - 1);
                temp_r3_2 = FIELD(sp10, u8 **, 0);
                FIELD(sp10, u8 **, 0) = (u8 *) (temp_r3_2 + 1);
                var_r0_4 = *temp_r3_2;
            } else if (fn_8007C680(&sp10, &lbl_804D8B70, 1) != 1) {
                var_r0_4 = -1U;
            } else {
                var_r0_4 = (u8) (s16) lbl_804D8B70;
            }
            *var_r25_2 = var_r0_4;
            var_r25_2 += 1;
            var_r24_2 += 1;
            goto loop_34;
        }
        *var_r25_2 = 0;
    }
    *FIELD(lbl_804A0968, u8 **, 0x164) = FIELD(arg1, u8 *, 1);
    fn_800748C0(FIELD(lbl_804A0968, u8 **, 0x164) + 1, FIELD(temp_r28, u8 **, 4));
    temp_r22 = fn_800748E0(FIELD(temp_r28, u8 **, 4));
    temp_r30_2 = temp_r22 + 1;
    temp_r22_2 = fn_800748E0(FIELD(temp_r28, u8 **, 0));
    fn_80074960(FIELD(lbl_804A0968, u8 **, 0x164) + temp_r30_2, var_r27, var_r0);
    fn_80074940(FIELD(lbl_804A0968, s8 **, 0x16C), 0, FIELD(lbl_804A0968, s16 *, 0x186));
    *FIELD(lbl_804A0968, s8 **, 0x16C) = 0x10;
    fn_8007CA5C(&sp14, FIELD(lbl_804A0968, s8 **, 0x16C));
    fn_8007C96C(&sp14, FIELD(lbl_804A0968, u8 **, 0x164), temp_r30_2 + var_r0);
    fn_8007C7E0(FIELD(lbl_804A0968, s8 **, 0x16C) + 1, &sp14);
    fn_80074960(FIELD(lbl_804A0968, s8 **, 0x16C) + 0x11, FIELD(temp_r28, u8 **, 0), (s16) temp_r22_2);
    FIELD(temp_r28, u8 *, 0xE) = (u8) FIELD(arg1, u8 *, 1);
    FIELD(temp_r28, u16 *, 0x10) = (u16) (temp_r22_2 + 0x11);
    fn_8007922C((u8 *)(arg0), (u8)(2), (u8)(FIELD(temp_r28, u8 *, 0xE)), (u8 *)(fn_8007C5D4(FIELD(lbl_804A0968, s8 **, 0x16C), FIELD(temp_r28, u16 *, 0x10))));
    fn_8007FC5C(arg0 + 0x10);
    FIELD(arg0, u8 *, 3) = (u8) (FIELD(arg0, u8 *, 3) - 1);
    temp_r3_3 = FIELD(arg0, u8 *, 6);
    if (temp_r3_3 != 0) {
        FIELD(arg0, u8 *, 6) = (u8) (temp_r3_3 - 1);
        return;
    }
    temp_r23 = FIELD(arg0, s32 *, 0xC);
    fn_800782AC((u8 *)(temp_r23 + 0xA0), 0);
    fn_800782AC((u8 *)(temp_r23 + 4), 0);
}

u8 *fn_800779F4(u8 *arg0) {
    s32 sp14;
    u8 sp12;
    u16 sp10;
    s32 spC;
    s16 var_r4;
    s32 temp_r4_2;
    s8 *temp_r30;
    s8 *var_r30;
    u16 temp_r4_3;
    u16 var_r0;
    u8 *temp_r3;
    u8 *temp_r4;

    temp_r4 = FIELD(arg0, u8 **, 0x30);
    spC = lbl_804D9F10;
    sp10 = lbl_804D9F14;
    sp12 = lbl_804D9F16;
    if (((u32) FIELD(temp_r4, u32 *, 0) == 0U) || ((u32) FIELD(temp_r4, u32 *, 4) == 0U)) {
        return NULL;
    }
    temp_r3 = fn_8007C79C(0);
    if (temp_r3 == NULL) {
        return NULL;
    }
    temp_r30 = FIELD(temp_r3, s8 **, 0);
    fn_80073E4C(&sp14);
    temp_r4_2 = sp14 & 0x1F;
    lbl_804D8B72 = temp_r4_2 + 0x10;
    *temp_r30 = (s8) lbl_804D8B72;
    var_r30 = temp_r30 + 1;
    fn_80073E4C(&sp14, temp_r4_2);
    var_r4 = 0;
loop_7:
    if (var_r4 < (s32) lbl_804D8B72) {
        var_r4 += 1;
        *var_r30 = (s8) sp14;
        var_r30 += 1;
        goto loop_7;
    }
    fn_800748C0(var_r30, &spC);
    FIELD(temp_r3, u16 *, 4) = (u16) (lbl_804D8B72 + (fn_800748E0(&spC) + 1 + FIELD(temp_r3, u16 *, 4)));
    temp_r4_3 = FIELD(temp_r3, u16 *, 4);
    var_r0 = temp_r4_3;
    if ((s16) temp_r4_3 > (s16) FIELD(lbl_804A0AB8, s16 *, 0x2C)) {
        var_r0 = (u16) FIELD(lbl_804A0AB8, s16 *, 0x2C);
    }
    fn_80074960((void*)(FIELD(lbl_804A0AB8, s32 *, 8)), (const void*)(FIELD(temp_r3, s8 **, 0)), (u32)((s16) var_r0));
    return temp_r3;
}

s32 fn_80077B3C(u8 *arg0) {
    FIELD(arg0, u8 *, 2) = (u8) (FIELD(arg0, u8 *, 2) & 0xFFFFFFBF);
    FIELD(arg0, u8 *, 2) = (u8) (FIELD(arg0, u8 *, 2) | 0x80);
    if ((u8) FIELD(arg0, u8 *, 0) < 1U) {
        FIELD(arg0, u8 *, 0) = 1U;
    }
    return 0;
}

void fn_80077B70(void) {
    fn_8008499C(FIELD(lbl_804A0AF8, s16 *, 0));
    FIELD(lbl_804A0AF8, s16 *, 0) = -1;
    FIELD(lbl_804A0AF8, s16 *, 0x16) = 0;
    fn_80072270(lbl_804A0AF8);
}

s16 fn_80077BBC(void) {
    s32 (*sp30)();
    s32 (*sp2C)();
    s32 (*sp28)();
    s32 (*sp24)();
    s32 (*sp20)();
    s32 (*sp1C)();
    s32 (*sp18)();
    s32 (*sp14)();
    s32 (*sp10)();
    s32 (*spC)();
    s32 (*sp8)();
    s16 *var_r6;
    s16 temp_r3;
    s16 var_r5;

    if (fn_80072338(lbl_804A0AF8) != 0) {
        return -9;
    }
    fn_8007227C(lbl_804A0AF8);
    sp8 = (void *)fn_8007816C;
    spC = (void *)fn_80078104;
    sp10 = (void *)fn_800780C0;
    sp14 = (void *)fn_80078040;
    sp18 = (void *)fn_80078008;
    sp1C = (void *)fn_80077FB8;
    sp20 = (void *)fn_80077F94;
    sp24 = (void *)fn_80077F70;
    sp28 = (void *)fn_80077EE4;
    sp2C = (void *)fn_80077DF0;
    sp30 = (void *)fn_80077CFC;
    temp_r3 = fn_80084A24(&sp8, 2);
    if (temp_r3 < 0) {
        fn_80072330(0);
        return temp_r3;
    }
    FIELD(lbl_804A0AF8, s16 *, 0) = temp_r3;
    var_r5 = 0;
    FIELD(lbl_804A0AF8, s16 *, 2) = 0;
    FIELD(lbl_804A0AF8, s16 *, 4) = 0;
    FIELD(lbl_804A0AF8, s16 *, 6) = 0;
    FIELD(lbl_804A0AF8, s16 *, 8) = 0;
    var_r6 = FIELD(lbl_804A0AF8, s16 **, 0xC);
loop_6:
    if (var_r5 < (s16) FIELD(lbl_804A0AF8, s16 *, 0x16)) {
        *var_r6 = 0;
        var_r5 += 1;
        var_r6 += 2;
        goto loop_6;
    }
    return temp_r3;
}

s32 fn_80077CFC(s16 arg0, s32 arg3) {
    s16 temp_r3;
    u8 *temp_r31;

    if ((arg0 != 0) && (arg0 != 1)) {
        return -0x112;
    }
    temp_r31 = FIELD(lbl_804A0C90, u8 **, 0x14);
    temp_r3 = fn_8008489C(arg3);
    if ((s16) FIELD(lbl_804A0AF8, s16 *, 0x14) < temp_r3) {
        return -0x112;
    }
    fn_800741A8(lbl_804A1FE8[0]);
    if ((s16) lbl_804D8B60 == 4) {
        FIELD(temp_r31, s32 *, 0) = (s32) (FIELD(lbl_804A0C90, u8 **, 0x14) + ((FIELD(lbl_804A0C90, s32 *, 0) + 0x83) & 0xFFFFFFFC));
        FIELD(temp_r31, s16 *, 4) = temp_r3;
        fn_800848F0(FIELD(temp_r31, s32 *, 0), arg3, FIELD(lbl_804A0C90, u8 **, 0x14));
        fn_80080C5C(temp_r31, FIELD((lbl_804A0AF8 + (arg0 * 4)), s16 *, 4));
    }
    fn_80074188(lbl_804A1FE8[0]);
    return 0;
}

s32 fn_80077DF0(s16 arg0, s32 arg2) {
    s16 temp_r3;
    u8 *temp_r31;

    if ((arg0 != 0) && (arg0 != 1)) {
        return -0x112;
    }
    temp_r31 = FIELD(lbl_804A0C90, u8 **, 0x14);
    temp_r3 = fn_8008489C(arg2);
    if ((s16) FIELD(lbl_804A0AF8, s16 *, 0x14) < temp_r3) {
        return -0x112;
    }
    fn_800741A8(lbl_804A1FE8[0]);
    if ((s16) lbl_804D8B60 == 4) {
        FIELD(temp_r31, s32 *, 0) = (s32) (FIELD(lbl_804A0C90, u8 **, 0x14) + ((FIELD(lbl_804A0C90, s32 *, 0) + 0x83) & 0xFFFFFFFC));
        FIELD(temp_r31, s16 *, 4) = temp_r3;
        fn_800848F0(FIELD(temp_r31, s32 *, 0), arg2, FIELD(lbl_804A0C90, u8 **, 0x14));
        fn_80080C5C(temp_r31, FIELD((lbl_804A0AF8 + (arg0 * 4)), s16 *, 4));
    }
    fn_80074188(lbl_804A1FE8[0]);
    return 0;
}

s32 fn_80077EE4(s16 arg0, u32 arg1) {
    s16 *var_r7;
    s16 var_r6;
    u32 var_r8;

    if ((arg0 != 0) && (arg0 != 1)) {
        return -0x112;
    }
    var_r7 = FIELD(lbl_804A0AF8, s16 **, 0xC);
    var_r6 = 0;
    var_r8 = FIELD(lbl_804A0AF8, u32 *, 0x10);
loop_9:
    if (var_r6 >= (s16) FIELD(lbl_804A0AF8, s16 *, 0x16)) {
        return -0x112;
    }
    if (((s16) *var_r7 != 0) && (var_r8 <= arg1) && (arg1 < (u32) (var_r8 + FIELD(lbl_804A0AF8, s16 *, 0x14)))) {
        *var_r7 = 0;
        return 0;
    }
    var_r8 += FIELD(lbl_804A0AF8, s16 *, 0x14);
    var_r6 += 1;
    var_r7 += 2;
    goto loop_9;
}

s32 fn_80077F70(s16 arg0) {
    if ((arg0 != 0) && (arg0 != 1)) {
        return -0x112;
    }
    return 0;
}

s32 fn_80077F94(s16 arg0) {
    if ((arg0 != 0) && (arg0 != 1)) {
        return -0x112;
    }
    return 0;
}

s32 fn_80077FB8(s16 arg0) {
    if ((arg0 != 0) && (arg0 != 1)) {
        return -0x112;
    }
    if ((s16) lbl_804D8B50 != 0) {
        fn_800A2AF8(0);
    }
    return 0;
}

s32 fn_80078008(s16 arg0) {
    if ((arg0 != 0) && (arg0 != 1)) {
        return -0x112;
    }
    if ((s16) lbl_804D8B50 != 0) {
        return 6;
    }
    return 0;
}

s16 fn_80078040(s16 arg0) {
    s16 var_r0;
    s16 var_r0_2;
    s16 var_r0_3;

    if ((arg0 != 0) && (arg0 != 1)) {
        return -0x112;
    }
    var_r0_2 = FIELD(FIELD(lbl_804A0820, u8 **, 0x34), s16 *, 0x52);
    if ((s16) lbl_804D8B50 != 0) {
        if (var_r0_2 < 0x5AE) {

        } else {
            var_r0_2 = 0x5AE;
        }
        var_r0_3 = var_r0_2;
    } else {
        if (var_r0_2 < 0x5DC) {

        } else {
            var_r0_2 = 0x5DC;
        }
        var_r0_3 = var_r0_2;
    }
    var_r0 = var_r0_3;
    if (var_r0 > 0x240) {

    } else {
        var_r0 = 0x240;
    }
    return var_r0;
}

s32 fn_800780C0(s16 arg0) {
    u8 *temp_r4;

    if ((arg0 != 0) && (arg0 != 1)) {
        return -0x112;
    }
    temp_r4 = lbl_804A0AF8 + (arg0 * 4);
    FIELD(temp_r4, s16 *, 2) = 0;
    FIELD(temp_r4, s16 *, 4) = 0;
    return 0;
}

s16 fn_80078104(s16 arg0, s16 arg1) {
    s16 var_r3;
    u8 *temp_r5;

    if (arg0 != (s16) FIELD(lbl_804A0AF8, s16 *, 0)) {
        return -0x112;
    }
    if ((s16) FIELD(lbl_804A0AF8, s16 *, 2) == 0) {
        var_r3 = 0;
        /* Duplicate return node #7. Try simplifying control flow for better match */
        temp_r5 = lbl_804A0AF8 + (var_r3 * 4);
        FIELD(temp_r5, s16 *, 2) = 1;
        FIELD(temp_r5, s16 *, 4) = arg1;
        return var_r3;
    }
    if ((s16) FIELD(lbl_804A0AF8, s16 *, 6) == 0) {
        var_r3 = 1;
        temp_r5 = lbl_804A0AF8 + (var_r3 * 4);
        FIELD(temp_r5, s16 *, 2) = 1;
        FIELD(temp_r5, s16 *, 4) = arg1;
        return var_r3;
    }
    return -0x112;
}

s32 fn_8007816C(s16 arg0, u8 *arg1) {
    u32 temp_r5;
    u32 temp_r6;
    u8 *temp_r3;
    u8 *temp_r7;

    if (arg0 != (s16) lbl_804A0AF8) {
        return -0x112;
    }
    temp_r3 = FIELD((lbl_804A0820 + 0xD4), u8 **, 0x30);
    if ((u8) FIELD(lbl_804A0820, u8 *, 0xD4) != 5) {
        return -0x112;
    }
    temp_r5 = FIELD(temp_r3, u32 *, 8);
    temp_r7 = arg1 + 1;
    temp_r6 = FIELD(temp_r3, u32 *, 0xC);
    FIELD(arg1, s8 *, 0) = (s8) (temp_r5 >> 0x18U);
    FIELD(arg1, u8 *, 1) = (u8) (temp_r5 >> 0x10U);
    FIELD(temp_r7, u8 *, 1) = (u8) (temp_r5 >> 8U);
    FIELD(temp_r7, s8 *, 2) = (s8) temp_r5;
    FIELD(temp_r7, s8 *, 3) = (s8) (temp_r6 >> 0x18U);
    FIELD(temp_r7, u8 *, 4) = (u8) (temp_r6 >> 0x10U);
    FIELD(temp_r7, u8 *, 5) = (u8) (temp_r6 >> 8U);
    FIELD(temp_r7, s8 *, 6) = (s8) temp_r6;
    return 0;
}

void fn_800781F4(u8 *arg0) {
    s8 var_r0;
    u8 *temp_r31;
    u8 *temp_r4;

    temp_r31 = arg0 + 0x10;
    FIELD(arg0, u8 *, 4) = (u8) FIELD(FIELD(arg0, u8 **, 0x2C), u8 *, 9);
    FIELD(arg0, u8 *, 7) = (u8) FIELD(FIELD(arg0, u8 **, 0x2C), u8 *, 0xA);
    FIELD(arg0, u8 *, 5) = (u8) FIELD(FIELD(arg0, u8 **, 0x2C), u8 *, 0xB);
    if (FIELD(arg0, u8 *, 2) & 0xC0) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    FIELD(arg0, s8 *, 0) = var_r0;
    FIELD(arg0, u8 *, 3) = (u8) FIELD(arg0, u8 *, 4);
    FIELD(arg0, u8 *, 6) = (u8) FIELD(arg0, u8 *, 7);
    temp_r4 = FIELD(arg0, u8 **, 0x2C);
    FIELD(temp_r4, s32 (**)(void *, void *), 0x14)(arg0, temp_r4);
    FIELD(temp_r31, void **, 0x10) = (void *)fn_800785C8;
    FIELD(temp_r31, u8 **, 0x14) = arg0;
    fn_8007FBCC(temp_r31, FIELD(FIELD(arg0, u8 **, 0x2C), s32 *, 0xC));
}

void fn_800782AC(u8 *arg0, s32 unused1) {
    u8 temp_r0;
    u8 temp_r3;
    u8 temp_r3_2;
    u8 *temp_r4;

    if ((u32) FIELD(arg0, u32 *, 0x30) != 0U) {
        temp_r0 = FIELD(arg0, u8 *, 0);
        switch ((s32) temp_r0) {                    /* irregular */
        case 5:
            temp_r4 = FIELD(arg0, u8 **, 0x2C);
            FIELD(temp_r4, s32 (**)(void *, void *), 0x20)(arg0, temp_r4);
            /* fallthrough */
        case 4:
            FIELD(arg0, u8 *, 3) = (u8) FIELD(arg0, u8 *, 5);
            temp_r3 = FIELD(arg0, u8 *, 3);
            if (temp_r3 != 0) {
                FIELD(arg0, u8 *, 3) = (u8) (temp_r3 - 1);
                fn_8007FC5C(arg0 + 0x10);
                fn_8007922C(arg0, 5, 0, 0);
            }
            FIELD(arg0, u8 *, 0) = 6U;
            return;
        default:
            FIELD(arg0, u8 *, 3) = 0U;
            FIELD(arg0, u8 *, 0) = 6U;
            return;
        case 1:
            if (lbl_804D8B68 & 2) {
                temp_r3_2 = FIELD(arg0, u8 *, 3);
                if (temp_r3_2 != 0) {
                    FIELD(arg0, u8 *, 3) = (u8) (temp_r3_2 - 1);
                    fn_8007FC5C(arg0 + 0x10);
                    fn_8007922C(arg0, 5, 0, 0);
                }
            }
            FIELD(arg0, u8 *, 0) = 0U;
            break;
        }
    } else {
    }
}

void fn_800783BC(u8 *arg0) {
    u8 temp_r0;
    u8 var_r0;
    u8 var_r0_2;
    u8 *temp_r4;
    u8 *temp_r4_2;
    u8 *temp_r4_3;

    if ((u32) FIELD(arg0, u32 *, 0x30) != 0U) {
        temp_r0 = FIELD(arg0, u8 *, 0);
        switch ((s32) temp_r0) {                    /* irregular */
        default:
            fn_8007FC38(arg0 + 0x10);
            if (FIELD(arg0, u8 *, 2) & 0xC0) {
                var_r0 = 1;
            } else {
                var_r0 = 0;
            }
            FIELD(arg0, u8 *, 0) = var_r0;
            FIELD(arg0, u8 *, 3) = (u8) FIELD(arg0, u8 *, 4);
            FIELD(arg0, u8 *, 6) = (u8) FIELD(arg0, u8 *, 7);
            temp_r4 = FIELD(arg0, u8 **, 0x2C);
            FIELD(temp_r4, s32 (**)(void *, void *), 0x14)(arg0, temp_r4);
            return;
        case 5:
            temp_r4_2 = FIELD(arg0, u8 **, 0x2C);
            FIELD(temp_r4_2, s32 (**)(void *, void *), 0x20)(arg0, temp_r4_2);
            /* fallthrough */
        case 6:
            if (FIELD(arg0, u8 *, 2) & 0xC0) {
                var_r0_2 = 1;
            } else {
                var_r0_2 = 0;
            }
            FIELD(arg0, u8 *, 0) = var_r0_2;
            FIELD(arg0, u8 *, 3) = (u8) FIELD(arg0, u8 *, 4);
            FIELD(arg0, u8 *, 6) = (u8) FIELD(arg0, u8 *, 7);
            temp_r4_3 = FIELD(arg0, u8 **, 0x2C);
            FIELD(temp_r4_3, s32 (**)(void *, void *), 0x14)(arg0, temp_r4_3);
            break;
        }
    }
}

void fn_800784B8(u8 *arg0) {
    u8 temp_r0;
    u8 temp_r3;
    u8 var_r0;
    u8 *temp_r4;
    u8 *temp_r4_2;
    u8 *temp_r4_3;

    if (((u32) FIELD(arg0, u32 *, 0x30) != 0U) && (FIELD(arg0, u8 *, 2) & 0xC0)) {
        temp_r0 = FIELD(arg0, u8 *, 0);
        if ((s32) temp_r0 != 6) {
            if (((s32) temp_r0 < 6) && ((s32) temp_r0 < 2)) {
                if ((s32) temp_r0 < 0) {
                    return;
                }
                goto block_7;
            }
        } else {
block_7:
            temp_r4 = FIELD(arg0, u8 **, 0x2C);
            FIELD(temp_r4, s32 (**)(void *, void *), 0x18)(arg0, temp_r4);
            if (FIELD(arg0, u8 *, 2) & 0xC0) {
                var_r0 = 1;
            } else {
                var_r0 = 0;
            }
            FIELD(arg0, u8 *, 0) = var_r0;
            FIELD(arg0, u8 *, 3) = (u8) FIELD(arg0, u8 *, 4);
            FIELD(arg0, u8 *, 6) = (u8) FIELD(arg0, u8 *, 7);
            temp_r4_2 = FIELD(arg0, u8 **, 0x2C);
            FIELD(temp_r4_2, s32 (**)(void *, void *), 0x14)(arg0, temp_r4_2);
            if (FIELD(arg0, u8 *, 2) & 0x80) {
                temp_r3 = FIELD(arg0, u8 *, 3);
                if (temp_r3 != 0) {
                    FIELD(arg0, u8 *, 3) = (u8) (temp_r3 - 1);
                    fn_8007FC5C(arg0 + 0x10);
                    temp_r4_3 = FIELD(arg0, u8 **, 0x2C);
                    fn_8007922C((u8 *)(arg0), (u8)(1), (u8)(0), (u8 *)(FIELD(temp_r4_3, s32 (**)(void *, void *), 0x28)(arg0, temp_r4_3)));
                }
                FIELD(arg0, u8 *, 0) = 2U;
            }
        }
    }
}

void fn_800785C8(u8 *arg0) {
    s32 temp_cr0_eq;
    s32 temp_cr0_eq_2;
    u8 temp_r0;
    u8 temp_r3;
    u8 temp_r3_2;
    u8 var_r0;
    u8 var_r0_2;
    u8 *temp_r4;
    u8 *temp_r4_2;
    u8 *temp_r4_3;
    u8 *temp_r4_4;

    temp_r0 = FIELD(arg0, u8 *, 0);
    switch ((s32) temp_r0) {                        /* irregular */
    default:
        temp_r3 = FIELD(arg0, u8 *, 3);
        temp_cr0_eq = temp_r3 == 0;
        if (temp_cr0_eq == 0) {
            if (temp_cr0_eq == 0) {
                FIELD(arg0, u8 *, 3) = (u8) (temp_r3 - 1);
                fn_8007FC5C(arg0 + 0x10);
                temp_r4 = FIELD(arg0, u8 **, 0x2C);
                fn_8007922C((u8 *)(arg0), (u8)(1), (u8)(0), (u8 *)(FIELD(temp_r4, s32 (**)(void *, void *), 0x28)(arg0, temp_r4)));
            }
            if ((u8) FIELD(arg0, u8 *, 0) == 3) {
                FIELD(arg0, u8 *, 0) = 2U;
                return;
            }
        case 5:
            return;
        }
        if (FIELD(arg0, u8 *, 2) & 0xC0) {
            var_r0 = 1;
        } else {
            var_r0 = 0;
        }
        FIELD(arg0, u8 *, 0) = var_r0;
        FIELD(arg0, u8 *, 3) = (u8) FIELD(arg0, u8 *, 4);
        FIELD(arg0, u8 *, 6) = (u8) FIELD(arg0, u8 *, 7);
        temp_r4_2 = FIELD(arg0, u8 **, 0x2C);
        FIELD(temp_r4_2, s32 (**)(void *, void *), 0x14)(arg0, temp_r4_2);
        FIELD(arg0, s16 *, 8) = 1;
        return;
    case 6:
        temp_r3_2 = FIELD(arg0, u8 *, 3);
        temp_cr0_eq_2 = temp_r3_2 == 0;
        if (temp_cr0_eq_2 == 0) {
            if (temp_cr0_eq_2 == 0) {
                FIELD(arg0, u8 *, 3) = (u8) (temp_r3_2 - 1);
                fn_8007FC5C(arg0 + 0x10);
                fn_8007922C(arg0, 5, 0, 0);
                return;
            }
        } else {
            temp_r4_3 = FIELD(arg0, u8 **, 0x2C);
            FIELD(temp_r4_3, s32 (**)(void *, void *), 0x24)(arg0, temp_r4_3);
            if (FIELD(arg0, u8 *, 2) & 0xC0) {
                var_r0_2 = 1;
            } else {
                var_r0_2 = 0;
            }
            FIELD(arg0, u8 *, 0) = var_r0_2;
            FIELD(arg0, u8 *, 3) = (u8) FIELD(arg0, u8 *, 4);
            FIELD(arg0, u8 *, 6) = (u8) FIELD(arg0, u8 *, 7);
            temp_r4_4 = FIELD(arg0, u8 **, 0x2C);
            FIELD(temp_r4_4, s32 (**)(void *, void *), 0x14)(arg0, temp_r4_4);
            FIELD(arg0, s16 *, 8) = 1;
        }
        break;
    }
}

void fn_80078758(u8 *arg0, u8 **arg1) {
    s16 sp1E;
    u8 sp1D;
    u8 sp1C;
    s32 sp1A;
    u8 sp18[0x4];
    u8 **spC;
    s16 var_r0;
    s16 var_r3;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r0_4;
    u8 temp_r0_5;
    u8 temp_r0_6;
    u8 temp_r0_7;
    u8 temp_r0_8;
    u8 temp_r3;
    u8 temp_r3_2;
    u8 temp_r3_3;
    u8 temp_r3_4;
    u8 temp_r3_5;
    u8 temp_r3_6;
    u8 temp_r3_7;
    u8 var_r0_2;
    u8 var_r0_3;
    u8 var_r0_4;
    u8 var_r0_5;
    u8 var_r0_6;
    u8 var_r0_7;
    u8 var_r0_8;
    u8 var_r0_9;
    u8 **temp_r3_8;
    u8 *temp_r3_9;
    u8 *temp_r4;
    u8 *temp_r4_10;
    u8 *temp_r4_11;
    u8 *temp_r4_12;
    u8 *temp_r4_13;
    u8 *temp_r4_14;
    u8 *temp_r4_15;
    u8 *temp_r4_16;
    u8 *temp_r4_17;
    u8 *temp_r4_18;
    u8 *temp_r4_19;
    u8 *temp_r4_20;
    u8 *temp_r4_21;
    u8 *temp_r4_22;
    u8 *temp_r4_23;
    u8 *temp_r4_24;
    u8 *temp_r4_25;
    u8 *temp_r4_26;
    u8 *temp_r4_27;
    u8 *temp_r4_28;
    u8 *temp_r4_29;
    u8 *temp_r4_2;
    u8 *temp_r4_30;
    u8 *temp_r4_3;
    u8 *temp_r4_4;
    u8 *temp_r4_5;
    u8 *temp_r4_6;
    u8 *temp_r4_7;
    u8 *temp_r4_8;
    u8 *temp_r4_9;
    u8 *temp_r6;
    u8 *temp_r6_2;
    u8 *temp_r6_3;
    u8 *temp_r6_4;
    u8 *temp_r6_5;
    u8 *temp_r6_6;

    spC = arg1;
    if (&sp1C == NULL) {
        var_r0 = -1;
    } else if (fn_8007C680(&spC, sp18, 4) < 4) {
        var_r0 = -1;
    } else {
        sp1C = (*(u8 *)sp18);
        sp1D = (*(u8 *)(sp18 + 0x1));
        sp1E = fn_8007D590(&sp1A, (*(u8 *)sp18));
        var_r0 = 0;
    }
    if (var_r0 == 0) {
        sp1E -= 4;
        fn_8007C760(&spC, (u16) sp1E);
        switch (sp1C) {                             /* switch 1 */
        case 1:                                     /* switch 1 */
            temp_r0 = FIELD(arg0, u8 *, 0);
            switch (temp_r0) {                      /* switch 2 */
            case 5:                                 /* switch 2 */
                temp_r4 = FIELD(arg0, u8 **, 0x2C);
                FIELD(temp_r4, s32 (**)(void *, void *), 0x20)(arg0, temp_r4);
                if (FIELD(arg0, u8 *, 2) & 0xC0) {
                    var_r0_2 = 1;
                } else {
                    var_r0_2 = 0;
                }
                FIELD(arg0, u8 *, 0) = var_r0_2;
                FIELD(arg0, u8 *, 3) = (u8) FIELD(arg0, u8 *, 4);
                FIELD(arg0, u8 *, 6) = (u8) FIELD(arg0, u8 *, 7);
                temp_r4_2 = FIELD(arg0, u8 **, 0x2C);
                FIELD(temp_r4_2, s32 (**)(void *, void *), 0x14)(arg0, temp_r4_2);
                /* fallthrough */
            case 1:                                 /* switch 2 */
                temp_r4_3 = FIELD(arg0, u8 **, 0x2C);
                FIELD(temp_r4_3, s32 (**)(void *, void *), 0x18)(arg0, temp_r4_3);
                temp_r3 = FIELD(arg0, u8 *, 3);
                if (temp_r3 != 0) {
                    FIELD(arg0, u8 *, 3) = (u8) (temp_r3 - 1);
                    fn_8007FC5C(arg0 + 0x10);
                    temp_r4_4 = FIELD(arg0, u8 **, 0x2C);
                    fn_8007922C((u8 *)(arg0), (u8)(1), (u8)(0U), (u8 *)(FIELD(temp_r4_4, u8 **(**)(void *, void *), 0x28)(arg0, temp_r4_4)));
                }
                /* fallthrough */
            case 2:                                 /* switch 2 */
            case 4:                                 /* switch 2 */
                temp_r6 = FIELD(arg0, u8 **, 0x2C);
                if (FIELD(temp_r6, s16 (**)(void *, u8 *, u8 **, void *), 0x2C)(arg0, &sp1C, spC, temp_r6) == 0) {
                    FIELD(arg0, u8 *, 0) = 4U;
                    return;
                }
                FIELD(arg0, u8 *, 0) = 2U;
                return;
            case 3:                                 /* switch 2 */
                temp_r6_2 = FIELD(arg0, u8 **, 0x2C);
                if (FIELD(temp_r6_2, s16 (**)(void *, u8 *, u8 **, void *), 0x2C)(arg0, &sp1C, spC, temp_r6_2) == 0) {
                    fn_8007FC38(arg0 + 0x10);
                    temp_r4_5 = FIELD(arg0, u8 **, 0x2C);
                    FIELD(temp_r4_5, s32 (**)(void *, void *), 0x1C)(arg0, temp_r4_5);
                    FIELD(arg0, u8 *, 0) = 5U;
                    lbl_804D8B78 += 1;
                    return;
                }
                fn_8007FC5C(arg0 + 0x10);
                return;
            case 0:                                 /* switch 2 */
                fn_8007922C(arg0, 6, sp1D, NULL);
                return;
            }
            break;
        case 2:                                     /* switch 1 */
            temp_r0_2 = FIELD(arg0, u8 *, 0);
            switch ((s32) temp_r0_2) {              /* switch 3; irregular */
            case 2:                                 /* switch 3 */
                temp_r6_3 = FIELD(arg0, u8 **, 0x2C);
                if (FIELD(temp_r6_3, s16 (**)(void *, u8 *, u8 **, void *), 0x30)(arg0, &sp1C, spC, temp_r6_3) == 0) {
                    FIELD(arg0, u8 *, 0) = 3U;
                    return;
                }
                break;
            case 4:                                 /* switch 3 */
                temp_r6_4 = FIELD(arg0, u8 **, 0x2C);
                if (FIELD(temp_r6_4, s16 (**)(void *, u8 *, u8 **, void *), 0x30)(arg0, &sp1C, spC, temp_r6_4) == 0) {
                    fn_8007FC38(arg0 + 0x10);
                    temp_r4_6 = FIELD(arg0, u8 **, 0x2C);
                    FIELD(temp_r4_6, s32 (**)(void *, void *), 0x1C)(arg0, temp_r4_6);
                    FIELD(arg0, u8 *, 0) = 5U;
                    lbl_804D8B78 += 1;
                    return;
                }
                break;
            case 5:                                 /* switch 3 */
                temp_r4_7 = FIELD(arg0, u8 **, 0x2C);
                FIELD(temp_r4_7, s32 (**)(void *, void *), 0x20)(arg0, temp_r4_7);
                temp_r4_8 = FIELD(arg0, u8 **, 0x2C);
                FIELD(temp_r4_8, s32 (**)(void *, void *), 0x18)(arg0, temp_r4_8);
                if (FIELD(arg0, u8 *, 2) & 0xC0) {
                    var_r0_3 = 1;
                } else {
                    var_r0_3 = 0;
                }
                FIELD(arg0, u8 *, 0) = var_r0_3;
                FIELD(arg0, u8 *, 3) = (u8) FIELD(arg0, u8 *, 4);
                FIELD(arg0, u8 *, 6) = (u8) FIELD(arg0, u8 *, 7);
                temp_r4_9 = FIELD(arg0, u8 **, 0x2C);
                FIELD(temp_r4_9, s32 (**)(void *, void *), 0x14)(arg0, temp_r4_9);
                /* fallthrough */
            case 3:                                 /* switch 3 */
                temp_r3_2 = FIELD(arg0, u8 *, 3);
                if (temp_r3_2 != 0) {
                    FIELD(arg0, u8 *, 3) = (u8) (temp_r3_2 - 1);
                    fn_8007FC5C(arg0 + 0x10);
                    temp_r4_10 = FIELD(arg0, u8 **, 0x2C);
                    fn_8007922C((u8 *)(arg0), (u8)(1), (u8)(0U), (u8 *)(FIELD(temp_r4_10, u8 **(**)(void *, void *), 0x28)(arg0, temp_r4_10)));
                }
                FIELD(arg0, u8 *, 0) = 2U;
                return;
            default:                                /* switch 3 */
                fn_8007922C(arg0, 6, sp1D, NULL);
                return;
            }
            break;
        case 3:                                     /* switch 1 */
            temp_r0_3 = FIELD(arg0, u8 *, 0);
            switch ((s32) temp_r0_3) {              /* switch 4; irregular */
            case 4:                                 /* switch 4 */
            case 2:                                 /* switch 4 */
                temp_r6_5 = FIELD(arg0, u8 **, 0x2C);
                if (FIELD(temp_r6_5, s16 (**)(void *, u8 *, u8 **, void *), 0x34)(arg0, &sp1C, spC, temp_r6_5) == 0) {
                    temp_r3_3 = FIELD(arg0, u8 *, 3);
                    if (temp_r3_3 != 0) {
                        FIELD(arg0, u8 *, 3) = (u8) (temp_r3_3 - 1);
                        fn_8007FC5C(arg0 + 0x10);
                        temp_r4_11 = FIELD(arg0, u8 **, 0x2C);
                        fn_8007922C((u8 *)(arg0), (u8)(1), (u8)(0U), (u8 *)(FIELD(temp_r4_11, u8 **(**)(void *, void *), 0x28)(arg0, temp_r4_11)));
                        return;
                    }
                }
                break;
            case 5:                                 /* switch 4 */
                temp_r4_12 = FIELD(arg0, u8 **, 0x2C);
                FIELD(temp_r4_12, s32 (**)(void *, void *), 0x20)(arg0, temp_r4_12);
                temp_r4_13 = FIELD(arg0, u8 **, 0x2C);
                FIELD(temp_r4_13, s32 (**)(void *, void *), 0x18)(arg0, temp_r4_13);
                if (FIELD(arg0, u8 *, 2) & 0xC0) {
                    var_r0_4 = 1;
                } else {
                    var_r0_4 = 0;
                }
                FIELD(arg0, u8 *, 0) = var_r0_4;
                FIELD(arg0, u8 *, 3) = (u8) FIELD(arg0, u8 *, 4);
                FIELD(arg0, u8 *, 6) = (u8) FIELD(arg0, u8 *, 7);
                temp_r4_14 = FIELD(arg0, u8 **, 0x2C);
                FIELD(temp_r4_14, s32 (**)(void *, void *), 0x14)(arg0, temp_r4_14);
                /* fallthrough */
            case 3:                                 /* switch 4 */
                temp_r3_4 = FIELD(arg0, u8 *, 3);
                if (temp_r3_4 != 0) {
                    FIELD(arg0, u8 *, 3) = (u8) (temp_r3_4 - 1);
                    fn_8007FC5C(arg0 + 0x10);
                    temp_r4_15 = FIELD(arg0, u8 **, 0x2C);
                    fn_8007922C((u8 *)(arg0), (u8)(1), (u8)(0U), (u8 *)(FIELD(temp_r4_15, u8 **(**)(void *, void *), 0x28)(arg0, temp_r4_15)));
                }
                FIELD(arg0, u8 *, 0) = 2U;
                return;
            default:                                /* switch 4 */
                fn_8007922C(arg0, 6, sp1D, NULL);
                return;
            }
            break;
        case 4:                                     /* switch 1 */
            temp_r0_4 = FIELD(arg0, u8 *, 0);
            switch ((s32) temp_r0_4) {              /* switch 5; irregular */
            case 4:                                 /* switch 5 */
            case 2:                                 /* switch 5 */
                temp_r6_6 = FIELD(arg0, u8 **, 0x2C);
                if (FIELD(temp_r6_6, s16 (**)(void *, u8 *, u8 **, void *), 0x38)(arg0, &sp1C, spC, temp_r6_6) == 0) {
                    temp_r3_5 = FIELD(arg0, u8 *, 3);
                    if (temp_r3_5 != 0) {
                        FIELD(arg0, u8 *, 3) = (u8) (temp_r3_5 - 1);
                        fn_8007FC5C(arg0 + 0x10);
                        temp_r4_16 = FIELD(arg0, u8 **, 0x2C);
                        fn_8007922C((u8 *)(arg0), (u8)(1), (u8)(0U), (u8 *)(FIELD(temp_r4_16, u8 **(**)(void *, void *), 0x28)(arg0, temp_r4_16)));
                        return;
                    }
                }
                break;
            case 5:                                 /* switch 5 */
                temp_r4_17 = FIELD(arg0, u8 **, 0x2C);
                FIELD(temp_r4_17, s32 (**)(void *, void *), 0x20)(arg0, temp_r4_17);
                temp_r4_18 = FIELD(arg0, u8 **, 0x2C);
                FIELD(temp_r4_18, s32 (**)(void *, void *), 0x18)(arg0, temp_r4_18);
                if (FIELD(arg0, u8 *, 2) & 0xC0) {
                    var_r0_5 = 1;
                } else {
                    var_r0_5 = 0;
                }
                FIELD(arg0, u8 *, 0) = var_r0_5;
                FIELD(arg0, u8 *, 3) = (u8) FIELD(arg0, u8 *, 4);
                FIELD(arg0, u8 *, 6) = (u8) FIELD(arg0, u8 *, 7);
                temp_r4_19 = FIELD(arg0, u8 **, 0x2C);
                FIELD(temp_r4_19, s32 (**)(void *, void *), 0x14)(arg0, temp_r4_19);
                /* fallthrough */
            case 3:                                 /* switch 5 */
                temp_r3_6 = FIELD(arg0, u8 *, 3);
                if (temp_r3_6 != 0) {
                    FIELD(arg0, u8 *, 3) = (u8) (temp_r3_6 - 1);
                    fn_8007FC5C(arg0 + 0x10);
                    temp_r4_20 = FIELD(arg0, u8 **, 0x2C);
                    fn_8007922C((u8 *)(arg0), (u8)(1), (u8)(0U), (u8 *)(FIELD(temp_r4_20, u8 **(**)(void *, void *), 0x28)(arg0, temp_r4_20)));
                }
                FIELD(arg0, u8 *, 0) = 2U;
                return;
            default:                                /* switch 5 */
                fn_8007922C(arg0, 6, sp1D, NULL);
                return;
            }
            break;
        case 5:                                     /* switch 1 */
            temp_r0_5 = FIELD(arg0, u8 *, 0);
            switch ((s32) temp_r0_5) {              /* switch 6; irregular */
            case 5:                                 /* switch 6 */
                fn_8007922C(arg0, 6, sp1D, NULL);
                temp_r4_21 = FIELD(arg0, u8 **, 0x2C);
                FIELD(temp_r4_21, s32 (**)(void *, void *), 0x20)(arg0, temp_r4_21);
                temp_r4_22 = FIELD(arg0, u8 **, 0x2C);
                FIELD(temp_r4_22, s32 (**)(void *, void *), 0x24)(arg0, temp_r4_22);
                if (FIELD(arg0, u8 *, 2) & 0xC0) {
                    var_r0_6 = 1;
                } else {
                    var_r0_6 = 0;
                }
                FIELD(arg0, u8 *, 0) = var_r0_6;
                FIELD(arg0, u8 *, 3) = (u8) FIELD(arg0, u8 *, 4);
                FIELD(arg0, u8 *, 6) = (u8) FIELD(arg0, u8 *, 7);
                temp_r4_23 = FIELD(arg0, u8 **, 0x2C);
                FIELD(temp_r4_23, s32 (**)(void *, void *), 0x14)(arg0, temp_r4_23);
                return;
            default:                                /* switch 6 */
                FIELD(arg0, u8 *, 0) = 2U;
                /* fallthrough */
            case 6:                                 /* switch 6 */
                fn_8007922C(arg0, 6, sp1D, NULL);
                return;
            }
            break;
        case 6:                                     /* switch 1 */
            temp_r0_6 = FIELD(arg0, u8 *, 0);
            switch ((s32) temp_r0_6) {              /* switch 7; irregular */
            case 6:                                 /* switch 7 */
                fn_8007FC38(arg0 + 0x10);
                temp_r4_24 = FIELD(arg0, u8 **, 0x2C);
                FIELD(temp_r4_24, s32 (**)(void *, void *), 0x24)(arg0, temp_r4_24);
                if (FIELD(arg0, u8 *, 2) & 0xC0) {
                    var_r0_7 = 1;
                } else {
                    var_r0_7 = 0;
                }
                FIELD(arg0, u8 *, 0) = var_r0_7;
                FIELD(arg0, u8 *, 3) = (u8) FIELD(arg0, u8 *, 4);
                FIELD(arg0, u8 *, 6) = (u8) FIELD(arg0, u8 *, 7);
                temp_r4_25 = FIELD(arg0, u8 **, 0x2C);
                FIELD(temp_r4_25, s32 (**)(void *, void *), 0x14)(arg0, temp_r4_25);
                return;
            case 5:                                 /* switch 7 */
                temp_r4_26 = FIELD(arg0, u8 **, 0x2C);
                FIELD(temp_r4_26, s32 (**)(void *, void *), 0x20)(arg0, temp_r4_26);
                if (FIELD(arg0, u8 *, 2) & 0xC0) {
                    var_r0_8 = 1;
                } else {
                    var_r0_8 = 0;
                }
                FIELD(arg0, u8 *, 0) = var_r0_8;
                FIELD(arg0, u8 *, 3) = (u8) FIELD(arg0, u8 *, 4);
                FIELD(arg0, u8 *, 6) = (u8) FIELD(arg0, u8 *, 7);
                temp_r4_27 = FIELD(arg0, u8 **, 0x2C);
                FIELD(temp_r4_27, s32 (**)(void *, void *), 0x14)(arg0, temp_r4_27);
                temp_r3_7 = FIELD(arg0, u8 *, 3);
                if (temp_r3_7 == 0) {
                    var_r3 = -1;
                } else {
                    FIELD(arg0, u8 *, 3) = (u8) (temp_r3_7 - 1);
                    fn_8007FC5C(arg0 + 0x10);
                    temp_r4_28 = FIELD(arg0, u8 **, 0x2C);
                    var_r3 = fn_8007922C((u8 *)(arg0), (u8)(1), (u8)(0U), (u8 *)(FIELD(temp_r4_28, u8 **(**)(void *, void *), 0x28)(arg0, temp_r4_28)));
                }
                if (var_r3 == 0) {
                    FIELD(arg0, u8 *, 0) = 2U;
                    return;
                }
                break;
            default:                                /* switch 7 */
                FIELD(arg0, u8 *, 0) = 2U;
                return;
            }
            break;
        case 7:                                     /* switch 1 */
            temp_r4_29 = FIELD(arg0, u8 **, 0x2C);
            FIELD(temp_r4_29, s32 (**)(void *, void *), 0x24)(arg0, temp_r4_29);
            if (FIELD(arg0, u8 *, 2) & 0xC0) {
                var_r0_9 = 1;
            } else {
                var_r0_9 = 0;
            }
            FIELD(arg0, u8 *, 0) = var_r0_9;
            FIELD(arg0, u8 *, 3) = (u8) FIELD(arg0, u8 *, 4);
            FIELD(arg0, u8 *, 6) = (u8) FIELD(arg0, u8 *, 7);
            temp_r4_30 = FIELD(arg0, u8 **, 0x2C);
            FIELD(temp_r4_30, s32 (**)(void *, void *), 0x14)(arg0, temp_r4_30);
            return;
        case 9:                                     /* switch 1 */
            temp_r0_7 = FIELD(arg0, u8 *, 0);
            if ((s32) temp_r0_7 != 5) {
                if (((s32) temp_r0_7 < 5) && ((s32) temp_r0_7 < 2)) {
                    if ((s32) temp_r0_7 < 0) {
                        return;
                    }
                    fn_8007922C(arg0, 6, sp1D, NULL);
                    return;
                }
            } else {
                fn_8007922C((u8 *)(arg0), (u8)(0xA), (u8)(sp1D), (u8 *)(spC));
                return;
            }
            break;
        default:                                    /* switch 1 */
            sp1E += 4;
            temp_r3_8 = fn_8007C640(spC, 4);
            temp_r3_9 = *temp_r3_8;
            FIELD(temp_r3_9, u8 *, 0) = sp1C;
            FIELD(temp_r3_9, u8 *, 1) = sp1D;
            fn_8007D5DC(temp_r3_9 + 2, (u16) sp1E);
            spC = temp_r3_8;
            fn_8007922C((u8 *)(arg0), (u8)(7), (u8)(sp1D), (u8 *)(spC));
            temp_r0_8 = FIELD(arg0, u8 *, 0);
            if (((s32) temp_r0_8 != 6) && ((s32) temp_r0_8 < 6)) {
                if ((s32) temp_r0_8 < 2) {
                    return;
                }
                FIELD(arg0, u8 *, 0) = 1U;
            }
            break;
        }
    } else {
    }
}

void fn_80079160(u8 *arg0) {
    s8 var_r0;
    u8 *temp_r4;

    if (FIELD(arg0, u8 *, 2) & 0xC0) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    FIELD(arg0, s8 *, 0) = var_r0;
    FIELD(arg0, u8 *, 3) = (u8) FIELD(arg0, u8 *, 4);
    FIELD(arg0, u8 *, 6) = (u8) FIELD(arg0, u8 *, 7);
    temp_r4 = FIELD(arg0, u8 **, 0x2C);
    FIELD(temp_r4, s32 (**)(void *), 0x14)(temp_r4);
}

s32 fn_800791B8(u8 *arg0) {
    u8 temp_r3;
    u8 *temp_r4;

    temp_r3 = FIELD(arg0, u8 *, 3);
    if (temp_r3 == 0) {
        return -1;
    }
    FIELD(arg0, u8 *, 3) = (u8) (temp_r3 - 1);
    fn_8007FC5C(arg0 + 0x10);
    temp_r4 = FIELD(arg0, u8 **, 0x2C);
    return fn_8007922C((u8 *)(arg0), (u8)(1), (u8)(0), (u8 *)(FIELD(temp_r4, s32 (**)(void *, void *), 0x28)(arg0, temp_r4)));
}

s32 fn_8007922C(u8 *arg0, u8 arg1, u8 arg2, u8 *arg3) {
    u8 * var_r30;
    s32 temp_r30;
    u8 var_r27;
    u8 **temp_r3;
    u8 *temp_r31;
    u8 *temp_r3_2;
    u8 *temp_r7;

    var_r30 = arg3;
    temp_r31 = FIELD(arg0, u8 **, 0xC);
    if (var_r30 == NULL) {
        FIELD(FIELD(lbl_804A0C90, u8 **, 0x1C), u8 **, 0) = FIELD(lbl_804A0C90, u8 **, 0x1C) + ((FIELD(lbl_804A0C90, s32 *, 0) + 0x83) & 0xFFFFFFFC);
        var_r30 = FIELD(lbl_804A0C90, u8 **, 0x1C);
        FIELD(FIELD(lbl_804A0C90, u8 **, 0x1C), s16 *, 4) = 0;
    }
    switch (arg1) {
    case 1:
    case 5:
    case 9:
        FIELD(arg0, u8 *, 1) = (u8) FIELD(temp_r31, u8 *, 1);
        /* fallthrough */
    case 8:
    case 11:
        var_r27 = FIELD(temp_r31, u8 *, 1);
        FIELD(temp_r31, u8 *, 1) = (u8) (var_r27 + 1);
block_8:
        if ((s32) arg1 < 0xC) {
            if ((s32) arg1 < 9) {

            } else {
                fn_8007D5F0(*var_r30, FIELD(FIELD(arg0, u8 **, 0x30), s32 *, 0x28));
            }
        }
        temp_r30 = fn_8007C794(var_r30) + 4;
        temp_r3 = fn_8007C640(var_r30, 4);
        temp_r3_2 = *temp_r3;
        FIELD(temp_r3_2, u8 *, 0) = arg1;
        FIELD(temp_r3_2, u8 *, 1) = var_r27;
        fn_8007D5DC(temp_r3_2 + 2, temp_r30);
        if (temp_r3 == NULL) {
            return -1;
        }
        temp_r7 = temp_r31 + (FIELD(FIELD(arg0, u8 **, 0x2C), u8 *, 8) * 2);
        FIELD(temp_r7, s16 *, 0x118) = (s16) (FIELD(temp_r7, s16 *, 0x118) + 1);
        return fn_80080F58(0, 0, FIELD(FIELD(arg0, u8 **, 0x2C), u16 *, 4), temp_r3, temp_r7);
    case 2:
    case 3:
    case 4:
    case 6:
    case 7:
    case 10:
        var_r27 = arg2;
        goto block_8;
    default:
        return -1;
    }
}

void fn_80079380(s32 arg0) {
    fn_8007FC5C(arg0 + 0x10);
}

s32 fn_800793A4(void) {
    return 0;
}

void fn_800793AC(void) {

}

s32 fn_800793B0(u8 *arg0, s32 arg1) {
    u8 sp10[0x4];

    if (arg0 == NULL) {
        return -1;
    }
    if (fn_8007C680(arg1, sp10, 2) < 2) {
        return -1;
    }
    FIELD(arg0, u8 *, 0) = (*(u8 *)sp10);
    FIELD(arg0, u8 *, 1) = (*(u8 *)(sp10 + 0x1));
    return 0;
}

s32 fn_8007941C(u8 *arg0, s32 arg1) {
    s32 sp12;
    u8 sp10[0x4];

    if (arg0 == NULL) {
        return -1;
    }
    if (fn_8007C680(arg1, sp10, 4) < 4) {
        return -1;
    }
    FIELD(arg0, u8 *, 0) = (*(u8 *)sp10);
    FIELD(arg0, u8 *, 1) = (*(u8 *)(sp10 + 0x1));
    FIELD(arg0, s16 *, 2) = fn_8007D590(&sp12);
    return 0;
}

u16 fn_80079494(u8 *arg0) {
    s32 temp_r3;
    s32 var_r7;
    u16 temp_r3_2;
    u32 temp_r3_3;
    u8 *temp_r8;

    var_r7 = 0;
    if (arg0 != NULL) {
        temp_r8 = arg0 + 1;
        var_r7 = (FIELD(arg0, u8 *, 0) << 8) + FIELD(arg0, u8 *, 1) + (FIELD(temp_r8, u8 *, 1) << 8) + FIELD(temp_r8, u8 *, 2) + (FIELD(temp_r8, u8 *, 3) << 8) + FIELD(temp_r8, u8 *, 4) + (FIELD(temp_r8, u8 *, 5) << 8) + FIELD(temp_r8, u8 *, 6) + (FIELD(temp_r8, u8 *, 7) << 8) + FIELD(temp_r8, u8 *, 8) + (FIELD(temp_r8, u8 *, 9) << 8) + FIELD(temp_r8, u8 *, 0xA);
    }
    temp_r3_2 = fn_80079558(var_r7, 0, 0 /* arity */);
    temp_r3_3 = (temp_r3_2 >> 0x10U) + temp_r3_2;
    temp_r3 = temp_r3_3 + (temp_r3_3 >> 0x10U);
    return (u16) ~(temp_r3 | temp_r3);
}

s32 fn_80079558(s32 arg0, u8 *arg1, u16 arg2) {
    s16 var_r5_2;
    s32 var_r3;
    s32 var_r7;
    u16 var_r5;
    u16 var_r6_2;
    u8 temp_r0;
    u8 temp_r4;
    u8 var_r6;
    u8 *var_r8;

    var_r3 = arg0;
    var_r6_2 = FIELD(arg1, u16 *, 4);
    var_r8 = FIELD(arg1, u8 **, 0);
    if (var_r6_2 < arg2) {

    } else {
        var_r6_2 = arg2;
    }
    var_r5 = var_r6_2;
    if ((s16) var_r6_2 & 1) {
        var_r6 = FIELD((var_r8 + (s16) var_r6_2), u8 *, -1);
        var_r7 = 1;
        var_r5 -= 1;
    } else {
        var_r7 = 0;
        var_r6 = 0;
    }
    var_r5_2 = (s16) ((s16) var_r5 >> 1);
loop_8:
    if (var_r5_2 > 0) {
        temp_r4 = FIELD(var_r8, u8 *, 0);
        var_r5_2 -= 1;
        temp_r0 = FIELD(var_r8, u8 *, 1);
        var_r8 += 2;
        var_r3 = var_r3 + (temp_r4 << 8) + temp_r0;
        goto loop_8;
    }
    if (var_r7 != 0) {
        return var_r3 + ((var_r6 << 8) & 0xFFFF00);
    }
    return var_r3;
}

u32 fn_800795E8(u8 *arg0, u8 **arg1) {
    u8 sp14[0x14];
    s32 temp_r3;
    u32 temp_r31;
    u8 *temp_r31_2;

    temp_r31_2 = *arg1;
    if (fn_8007C680(arg1, sp14, 0x14) != 0x14) {
        return 0xFFFFU;
    }
    FIELD(arg0, s8 *, 0x13) = (s8) ((sp14[0] >> 4U) & 0xF);
    FIELD(arg0, u8 *, 0x14) = (*(u8 *)(sp14 + 0x1));
    FIELD(arg0, u16 *, 8) = (*(u16 *)(sp14 + 0x2));
    FIELD(arg0, u16 *, 0xA) = (*(u16 *)(sp14 + 0x4));
    FIELD(arg0, s16 *, 0xC) = (s16) (((*(u16 *)(sp14 + 0x6)) * 8) & 0xFFF8);
    if ((*(u16 *)(sp14 + 0x6)) & 0x2000) {
        FIELD(arg0, s8 *, 0x12) = 1;
    } else {
        FIELD(arg0, s8 *, 0x12) = 0;
    }
    if ((*(u16 *)(sp14 + 0x6)) & 0x4000) {
        FIELD(arg0, s8 *, 0x11) = 1;
    } else {
        FIELD(arg0, s8 *, 0x11) = 0;
    }
    FIELD(arg0, u8 *, 0x15) = (*(u8 *)(sp14 + 0x8));
    FIELD(arg0, u8 *, 0x16) = (*(u8 *)(sp14 + 0x9));
    FIELD(arg0, u16 *, 0xE) = (*(u16 *)(sp14 + 0xA));
    FIELD(arg0, s32 *, 0) = (*(s32 *)(sp14 + 0xC));
    FIELD(arg0, s32 *, 4) = (*(s32 *)(sp14 + 0x10));
    temp_r3 = FIELD(arg0, u16 *, 8) - 0x14;
    if (temp_r3 < (s32) FIELD(temp_r31_2, u16 *, 4)) {
        FIELD(temp_r31_2, u16 *, 4) = (u16) temp_r3;
    }
    temp_r31 = (sp14[0] * 4) & 0x3C;
    if (temp_r31 < 0x14U) {
        FIELD(arg0, u8 *, 0x17) = 0U;
        return 0xFFFFU;
    }
    FIELD(arg0, u8 *, 0x17) = (u8) (temp_r31 - 0x14);
    if (((u8) FIELD(arg0, u8 *, 0x17) != 0) && (fn_8007C680(arg1, arg0 + 0x18) < (s32) FIELD(arg0, u8 *, 0x17))) {
        return 0xFFFFU;
    }
    return temp_r31;
}

u8 **fn_8007975C(u8 *arg0, s32 arg1, u16 arg2) {
    s32 sp30;
    s32 sp2C;
    u16 sp2A;
    u8 sp29;
    u8 sp28;
    u16 sp26;
    u16 sp24;
    u16 sp22;
    u8 sp21;
    s8 sp20;
    s32 temp_r3_4;
    u8 **temp_r27;
    u8 **temp_r3;
    u8 *temp_r29;
    u16 temp_r3_2;
    u16 var_r31;
    u16 var_r3;
    u32 temp_r3_3;
    u8 var_r5;

    var_r31 = FIELD(arg0, u8 *, 0x17) + 0x14;
    if (var_r31 > 0x40U) {
        var_r31 = 0x40;
    }
    temp_r3 = fn_8007C640(arg1, var_r31);
    temp_r27 = temp_r3;
    temp_r29 = *temp_r3;
    sp20 = (FIELD(arg0, u8 *, 0x13) * 0x10) | ((var_r31 >> 2U) & 0x3FFF);
    sp21 = FIELD(arg0, u8 *, 0x14);
    sp22 = FIELD(arg0, u16 *, 8);
    sp24 = FIELD(arg0, u16 *, 0xA);
    var_r3 = (u16) ((s32) FIELD(arg0, u16 *, 0xC) >> 3);
    if ((u8) FIELD(arg0, u8 *, 0x11) != 0) {
        var_r3 |= 0x4000;
    }
    if ((u8) FIELD(arg0, u8 *, 0x12) != 0) {
        var_r3 |= 0x2000;
    }
    sp26 = var_r3;
    sp28 = FIELD(arg0, u8 *, 0x15);
    sp29 = FIELD(arg0, u8 *, 0x16);
    if (arg2 != 0) {
        sp2A = FIELD(arg0, u16 *, 0xE);
    } else {
        sp2A = 0;
    }
    sp2C = FIELD(arg0, s32 *, 0);
    sp30 = FIELD(arg0, s32 *, 4);
    var_r5 = FIELD(arg0, u8 *, 0x17);
    if (var_r5 != 0) {
        if (var_r5 < 0x2CU) {

        } else {
            var_r5 = 0x2C;
        }
        fn_80074960(&sp20 + 0x14, arg0 + 0x18, (u16) var_r5);
    }
    fn_80074960(temp_r29, &sp20, var_r31);
    if (arg2 == 0) {
        temp_r3_2 = fn_80079558((s32)(0), (u8 *)(temp_r27), (u16)(var_r31));
        temp_r3_3 = (temp_r3_2 >> 0x10U) + temp_r3_2;
        temp_r3_4 = temp_r3_3 + (temp_r3_3 >> 0x10U);
        sp2A = ~(temp_r3_4 | temp_r3_4);
    }
    fn_80074960(temp_r29, &sp20, var_r31);
    return temp_r27;
}

s32 fn_800798D8(u8 *arg0) {
    s16 var_r27;
    u8 *temp_r28;
    u8 *temp_r4;

    var_r27 = 1;
    temp_r28 = FIELD(arg0, u8 **, 0xC);
    FIELD(arg0, s16 *, 8) = 0;
    temp_r4 = lbl_804A0820 + 0xD4;
    FIELD(temp_r4, s16 *, 8) = 0;
loop_6:
    if (((u8) FIELD(arg0, u8 *, 0) == 5) || ((s32) lbl_804D8B78 >= 2)) {
        goto block_8;
    }
    if ((fn_8007614C() != 0) || ((u8) *temp_r28 == 4)) {
        fn_800782AC(arg0, 0 /* arity */);
        FIELD(arg0, s16 *, 8) = 0;
        FIELD(temp_r4, s16 *, 8) = 0;
        return -1;
    }
    if ((s16) FIELD(arg0, s16 *, 8) == 0) {
        var_r27 = fn_80074980(temp_r4);
        fn_80074188(lbl_804A1FE8[0]);
        fn_800743CC(0x64);
        fn_8007FB00();
        fn_800741A8(lbl_804A1FE8[0]);
        goto loop_6;
    }
block_8:
    if (((s16) lbl_804D8B52 != 6) && ((s16) lbl_804D8B52 != 0)) {
        if ((s16) FIELD(arg0, s16 *, 8) != 0) {
            FIELD(temp_r4, s16 *, 8) = 0;
            FIELD(arg0, s16 *, 8) = 0;
            return -1;
        }
        FIELD(temp_r4, s16 *, 8) = 0;
        FIELD(arg0, s16 *, 8) = 0;
        return 0;
    }
loop_15:
    if (var_r27 > 0) {
        var_r27 = fn_80074980(temp_r4);
        fn_80074188(lbl_804A1FE8[0]);
        fn_800743CC(0x64);
        fn_8007FB00();
        fn_800741A8(lbl_804A1FE8[0]);
        goto loop_15;
    }
    switch (var_r27) {                              /* irregular */
    case 0:
        FIELD(arg0, s16 *, 8) = 0;
        FIELD(temp_r4, s16 *, 8) = 0;
        return 0;
    case -2:
        if ((s16) FIELD(arg0, s16 *, 8) == 0) {
            FIELD(arg0, s16 *, 8) = 0;
            FIELD(temp_r4, s16 *, 8) = 0;
            return 0;
        }
    default:
    case -1:
        fn_800782AC(arg0, 0 /* arity */);
        FIELD(temp_r4, s16 *, 8) = 0;
        FIELD(arg0, s16 *, 8) = 0;
        return -1;
    }
}

void fn_80079AAC(u8 *arg0) {
    u8 * temp_r6;
    u8 *temp_r7;

    FIELD(lbl_804A0B10, void **, 0) = (void *)lbl_804D9F28;
    FIELD(lbl_804A0B10, s16 *, 4) = 0x8021;
    FIELD(lbl_804A0B10, s16 *, 6) = 0xFE;
    FIELD(lbl_804A0B10, s8 *, 8) = 2;
    FIELD(lbl_804A0B10, s8 *, 9) = 0x14;
    FIELD(lbl_804A0B10, s8 *, 0xA) = 0xA;
    FIELD(lbl_804A0B10, s8 *, 0xB) = 0xA;
    FIELD(lbl_804A0B10, s32 *, 0xC) = 0xBB8;
    FIELD(lbl_804A0B10, void **, 0x10) = (void *)fn_80079EAC;
    FIELD(lbl_804A0B10, void **, 0x14) = (void *)fn_80079FEC;
    FIELD(lbl_804A0B10, void **, 0x18) = (void *)fn_80079ED4;
    FIELD(lbl_804A0B10, void **, 0x1C) = (void *)fn_80079EE4;
    FIELD(lbl_804A0B10, void **, 0x20) = (void *)fn_80079F90;
    FIELD(lbl_804A0B10, void **, 0x24) = (void *)fn_80079FC8;
    FIELD(lbl_804A0B10, void **, 0x28) = (void *)fn_8007AC80;
    temp_r7 = lbl_804A0B10 + 0x3C;
    FIELD(lbl_804A0B10, void **, 0x2C) = (void *)fn_8007A504;
    temp_r6 = arg0 + 0x6C;
    FIELD(lbl_804A0B10, void **, 0x30) = (void *)fn_8007A3B8;
    FIELD(lbl_804A0B10, void **, 0x34) = (void *)fn_8007A1F8;
    FIELD(lbl_804A0B10, void **, 0x38) = (void *)fn_8007A06C;
    FIELD(arg0, u8 **, 0x78) = arg0;
    FIELD(arg0, void **, 0x98) = (void *)lbl_804A0B10;
    FIELD(arg0, u8 **, 0x9C) = temp_r7;
    FIELD(lbl_804A0B10, s32 *, 0x40) = (s32) FIELD(lbl_800F5418, s32 *, 0);
    FIELD(lbl_804A0B10, s32 *, 0x44) = (s32) FIELD(lbl_800F5418, s32 *, 4);
    FIELD(lbl_804A0B10, s32 *, 0x48) = (s32) FIELD(lbl_800F5418, s32 *, 8);
    FIELD(lbl_804A0B10, s32 *, 0x4C) = (s32) FIELD(lbl_800F5418, s32 *, 0xC);
    FIELD(lbl_804A0B10, s32 *, 0x50) = (s32) FIELD(lbl_800F5418, s32 *, 0x10);
    FIELD(lbl_804A0B10, s32 *, 0x54) = (s32) FIELD(lbl_800F5418, s32 *, 0x14);
    FIELD(lbl_804A0B10, s32 *, 0x58) = (s32) FIELD(lbl_800F5418, s32 *, 0x18);
    FIELD(lbl_804A0B10, s32 *, 0x5C) = (s32) FIELD(lbl_800F5418, s32 *, 0x1C);
    FIELD(lbl_804A0B10, s32 *, 0x60) = (s32) FIELD(lbl_800F5418, s32 *, 0x20);
    FIELD(lbl_804A0B10, s16 *, 0x3C) = 6;
    FIELD(lbl_804A0B10, s32 *, 0x8C) = (s32) FIELD(lbl_800F5418, s32 *, 0);
    FIELD(lbl_804A0B10, s32 *, 0x90) = (s32) FIELD(lbl_800F5418, s32 *, 4);
    FIELD(lbl_804A0B10, s32 *, 0x94) = (s32) FIELD(lbl_800F5418, s32 *, 8);
    FIELD(lbl_804A0B10, s32 *, 0x98) = (s32) FIELD(lbl_800F5418, s32 *, 0xC);
    FIELD(lbl_804A0B10, s32 *, 0x9C) = (s32) FIELD(lbl_800F5418, s32 *, 0x10);
    FIELD(lbl_804A0B10, s32 *, 0xA0) = (s32) FIELD(lbl_800F5418, s32 *, 0x14);
    FIELD(lbl_804A0B10, s32 *, 0xA4) = (s32) FIELD(lbl_800F5418, s32 *, 0x18);
    FIELD(lbl_804A0B10, s32 *, 0xA8) = (s32) FIELD(lbl_800F5418, s32 *, 0x1C);
    FIELD(lbl_804A0B10, s32 *, 0xAC) = (s32) FIELD(lbl_800F5418, s32 *, 0x20);
    FIELD(temp_r7, s32 *, 0x74) = (s32) FIELD(lbl_800F5418, s32 *, 0);
    FIELD(temp_r7, s32 *, 0x78) = (s32) FIELD(lbl_800F5418, s32 *, 4);
    FIELD(temp_r7, s32 *, 0x7C) = (s32) FIELD(lbl_800F5418, s32 *, 8);
    FIELD(temp_r7, s32 *, 0x80) = (s32) FIELD(lbl_800F5418, s32 *, 0xC);
    FIELD(temp_r7, s32 *, 0x84) = (s32) FIELD(lbl_800F5418, s32 *, 0x10);
    FIELD(temp_r7, s32 *, 0x88) = (s32) FIELD(lbl_800F5418, s32 *, 0x14);
    FIELD(temp_r7, s32 *, 0x8C) = (s32) FIELD(lbl_800F5418, s32 *, 0x18);
    FIELD(temp_r7, s32 *, 0x90) = (s32) FIELD(lbl_800F5418, s32 *, 0x1C);
    FIELD(temp_r7, s32 *, 0x94) = (s32) FIELD(lbl_800F5418, s32 *, 0x20);
    FIELD(temp_r7, s16 *, 0x4C) = 6;
    fn_800781F4(temp_r6); /* TODO: r3 from before the copies */
}

s32 fn_80079C98(s16 arg0, u8 *arg1) {
    if (arg0 == 0) {
        FIELD(arg1, s16 *, 0x10) = 0x2D;
        FIELD(arg1, s16 *, 0x12) = 0x10;
        FIELD(arg1, s8 *, 0x14) = 1;
        FIELD(arg1, s16 *, 4) = (s16) (FIELD(arg1, s16 *, 4) | 4);
        FIELD(arg1, s16 *, 0x28) = (s16) (FIELD(arg1, s16 *, 0x28) | 4);
        FIELD(arg1, s16 *, 0) = (s16) (FIELD(arg1, s16 *, 0) | 4);
    } else if (arg0 != 0) {
        FIELD(arg1, s16 *, 4) = (s16) (FIELD(arg1, s16 *, 4) & 0xFFFFFFFB);
        FIELD(arg1, s16 *, 0) = (s16) (FIELD(arg1, s16 *, 0) & 0xFFFFFFFB);
        FIELD(arg1, s16 *, 0x28) = (s16) (FIELD(arg1, s16 *, 0x28) & 0xFFFFFFFB);
    }
    return 0;
}

s32 fn_80079D14(u8 *arg0, s32 arg1) {
    if (arg1 == -1) {
        FIELD(arg0, s32 *, 0x1C) = 0;
        FIELD(arg0, s16 *, 4) = (s16) (FIELD(arg0, s16 *, 4) & 0xFFFFF7FF);
    } else {
        FIELD(arg0, s32 *, 0x1C) = arg1;
        FIELD(arg0, s16 *, 4) = (s16) (FIELD(arg0, s16 *, 4) | 0x800);
    }
    return 0;
}

s32 fn_80079D4C(u8 *arg0, s32 arg1) {
    if (arg1 == -1) {
        FIELD(arg0, s32 *, 0x18) = 0;
        FIELD(arg0, s16 *, 4) = (s16) (FIELD(arg0, s16 *, 4) & 0xFFFFFDFF);
    } else {
        FIELD(arg0, s32 *, 0x18) = arg1;
        FIELD(arg0, s16 *, 4) = (s16) (FIELD(arg0, s16 *, 4) | 0x200);
    }
    return 0;
}

s32 fn_80079D84(u8 *arg0, s32 arg1) {
    if (arg1 == -1) {
        FIELD(arg0, s32 *, 0x1C) = 0;
        FIELD(arg0, s16 *, 4) = (s16) (FIELD(arg0, s16 *, 4) & 0xFFFFF7FF);
    } else {
        FIELD(arg0, s32 *, 0x1C) = arg1;
        FIELD(arg0, s16 *, 4) = (s16) (FIELD(arg0, s16 *, 4) | 0x800);
    }
    return 0;
}

s32 fn_80079DBC(u8 *arg0, s32 arg1) {
    if (arg1 == -1) {
        FIELD(arg0, s32 *, 0x18) = 0;
        FIELD(arg0, s16 *, 4) = (s16) (FIELD(arg0, s16 *, 4) & 0xFFFFFDFF);
    } else {
        FIELD(arg0, s32 *, 0x18) = arg1;
        FIELD(arg0, s16 *, 4) = (s16) (FIELD(arg0, s16 *, 4) | 0x200);
    }
    return 0;
}

s32 fn_80079DF4(u8 *arg0, s32 arg1) {
    if (arg1 == -1) {
        FIELD(arg0, s32 *, 8) = 0;
        FIELD(arg0, s16 *, 4) = (s16) (FIELD(arg0, s16 *, 4) & 0xFFFFFFF7);
    } else {
        FIELD(arg0, s32 *, 8) = arg1;
        FIELD(arg0, s16 *, 4) = (s16) (FIELD(arg0, s16 *, 4) | 8);
    }
    return 0;
}

s32 fn_80079E2C(u8 *arg0, s32 arg1) {
    if (arg1 == -1) {
        FIELD(arg0, s32 *, 8) = 0;
        FIELD(arg0, s16 *, 4) = (s16) (FIELD(arg0, s16 *, 4) & 0xFFFFFFF7);
    } else {
        FIELD(arg0, s32 *, 8) = arg1;
        FIELD(arg0, s16 *, 4) = (s16) (FIELD(arg0, s16 *, 4) | 8);
    }
    return 0;
}

s32 fn_80079E64(u8 *arg0) {
    fn_80077B3C(arg0 /* arity */);
    if ((u8) *FIELD(arg0, u8 **, 0xC) == 3) {
        fn_800784B8(arg0);
    }
    return 0;
}

void fn_80079EAC(u8 *arg0) {
    fn_8007F944(FIELD(FIELD(arg0, u8 **, 0x30), s32 *, 0x98));
}

void fn_80079ED4(u8 *arg0) {
    FIELD(arg0, s8 *, 0xA) = 0;
    FIELD(arg0, s8 *, 0xB) = 0;
}

void fn_80079EE4(u8 *arg0) {
    s16 var_r29;
    s16 var_r30;
    u8 *temp_r31;

    var_r30 = 0;
    var_r29 = 0;
    temp_r31 = FIELD(arg0, u8 **, 0x30);
    fn_8007F944(FIELD(temp_r31, s32 *, 0x98));
    FIELD(temp_r31, s32 *, 0x98) = 0;
    if (FIELD(temp_r31, s16 *, 0x28) & 4) {
        var_r30 = FIELD(temp_r31, s16 *, 0x36);
    }
    if (FIELD(temp_r31, s16 *, 0x74) & 4) {
        var_r29 = FIELD(temp_r31, s16 *, 0x82);
    }
    if ((var_r30 != 0) || (var_r29 != 0)) {
        FIELD(temp_r31, s32 *, 0x98) = fn_8007F94C(var_r30, var_r29);
    }
    fn_8007FC38(arg0 + 0x10);
    FIELD(arg0, s8 *, 0) = 5;
}

void fn_80079F90(u8 *arg0) {
    u8 *temp_r31;

    temp_r31 = FIELD(arg0, u8 **, 0x30);
    fn_8007F944(FIELD(temp_r31, s32 *, 0x98));
    FIELD(temp_r31, s32 *, 0x98) = 0;
}

void fn_80079FC8(s32 arg0) {
    fn_8007FC38(arg0 + 0x10);
}

void fn_80079FEC(u8 *arg0) {
    u8 *temp_r5;

    temp_r5 = FIELD(arg0, u8 **, 0x30);
    FIELD(temp_r5, s32 *, 0x28) = (s32) FIELD(temp_r5, s32 *, 4);
    FIELD(temp_r5, s32 *, 0x2C) = (s32) FIELD(temp_r5, s32 *, 8);
    FIELD(temp_r5, s32 *, 0x30) = (s32) FIELD(temp_r5, s32 *, 0xC);
    FIELD(temp_r5, s32 *, 0x34) = (s32) FIELD(temp_r5, s32 *, 0x10);
    FIELD(temp_r5, s32 *, 0x38) = (s32) FIELD(temp_r5, s32 *, 0x14);
    FIELD(temp_r5, s32 *, 0x3C) = (s32) FIELD(temp_r5, s32 *, 0x18);
    FIELD(temp_r5, s32 *, 0x40) = (s32) FIELD(temp_r5, s32 *, 0x1C);
    FIELD(temp_r5, s32 *, 0x44) = (s32) FIELD(temp_r5, s32 *, 0x20);
    FIELD(temp_r5, s32 *, 0x48) = (s32) FIELD(temp_r5, s32 *, 0x24);
    FIELD(temp_r5, s32 *, 0x30) = (s32) FIELD(temp_r5, s32 *, 0x54);
    FIELD(temp_r5, s16 *, 0) = (s16) (FIELD(temp_r5, s16 *, 0) | (s16) FIELD(temp_r5, s32 *, 4));
    FIELD(temp_r5, s16 *, 0x74) = 0;
    FIELD(temp_r5, s16 *, 0x4C) = (s16) (FIELD(temp_r5, s16 *, 0x4C) | FIELD(temp_r5, s16 *, 0x50));
}
