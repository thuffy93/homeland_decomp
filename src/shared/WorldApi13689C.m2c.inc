// m2c drafts for this unit (tools/codegen/m2cdrive.py); only functions
// that match are kept. Placeholder names (alone address).
#ifndef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#endif
#ifndef M2C_BITWISE
#define M2C_BITWISE(type, expr) ((type)(expr))
#endif
#ifndef M2C_UNK
#define M2C_UNK int
#endif
#ifndef NULL
#define NULL 0
#endif
struct M2CV_0_10_u16_int {
    virtual void d8();
    virtual void dC();
    virtual int f(u16);
};
struct M2CV_0_14__int {
    virtual void d8();
    virtual void dC();
    virtual void d10();
    virtual int f();
};
struct M2CV_0_18_f32_int {
    virtual void d8();
    virtual void dC();
    virtual void d10();
    virtual void d14();
    virtual int f(f32);
};
struct M2CV_0_20_int_int {
    virtual void d8();
    virtual void dC();
    virtual void d10();
    virtual void d14();
    virtual void d18();
    virtual void d1C();
    virtual int f(int);
};
struct M2CV_0_20_s8_int {
    virtual void d8();
    virtual void dC();
    virtual void d10();
    virtual void d14();
    virtual void d18();
    virtual void d1C();
    virtual int f(s8);
};
struct M2CV_0_24_s16_int {
    virtual void d8();
    virtual void dC();
    virtual void d10();
    virtual void d14();
    virtual void d18();
    virtual void d1C();
    virtual void d20();
    virtual int f(s16);
};
struct M2CV_0_C_u8_int {
    virtual void d8();
    virtual int f(u8);
};
struct M2CV_4_14__int {
    u8 pad[0x4];
    virtual void d8();
    virtual void dC();
    virtual void d10();
    virtual int f();
};
struct M2CV_54_114__u8 {
    u8 pad[0x54];
    virtual void d8();
    virtual void dC();
    virtual void d10();
    virtual void d14();
    virtual void d18();
    virtual void d1C();
    virtual void d20();
    virtual void d24();
    virtual void d28();
    virtual void d2C();
    virtual void d30();
    virtual void d34();
    virtual void d38();
    virtual void d3C();
    virtual void d40();
    virtual void d44();
    virtual void d48();
    virtual void d4C();
    virtual void d50();
    virtual void d54();
    virtual void d58();
    virtual void d5C();
    virtual void d60();
    virtual void d64();
    virtual void d68();
    virtual void d6C();
    virtual void d70();
    virtual void d74();
    virtual void d78();
    virtual void d7C();
    virtual void d80();
    virtual void d84();
    virtual void d88();
    virtual void d8C();
    virtual void d90();
    virtual void d94();
    virtual void d98();
    virtual void d9C();
    virtual void dA0();
    virtual void dA4();
    virtual void dA8();
    virtual void dAC();
    virtual void dB0();
    virtual void dB4();
    virtual void dB8();
    virtual void dBC();
    virtual void dC0();
    virtual void dC4();
    virtual void dC8();
    virtual void dCC();
    virtual void dD0();
    virtual void dD4();
    virtual void dD8();
    virtual void dDC();
    virtual void dE0();
    virtual void dE4();
    virtual void dE8();
    virtual void dEC();
    virtual void dF0();
    virtual void dF4();
    virtual void dF8();
    virtual void dFC();
    virtual void d100();
    virtual void d104();
    virtual void d108();
    virtual void d10C();
    virtual void d110();
    virtual u8 f();
};
struct M2CV_54_130_int_u8 {
    u8 pad[0x54];
    virtual void d8();
    virtual void dC();
    virtual void d10();
    virtual void d14();
    virtual void d18();
    virtual void d1C();
    virtual void d20();
    virtual void d24();
    virtual void d28();
    virtual void d2C();
    virtual void d30();
    virtual void d34();
    virtual void d38();
    virtual void d3C();
    virtual void d40();
    virtual void d44();
    virtual void d48();
    virtual void d4C();
    virtual void d50();
    virtual void d54();
    virtual void d58();
    virtual void d5C();
    virtual void d60();
    virtual void d64();
    virtual void d68();
    virtual void d6C();
    virtual void d70();
    virtual void d74();
    virtual void d78();
    virtual void d7C();
    virtual void d80();
    virtual void d84();
    virtual void d88();
    virtual void d8C();
    virtual void d90();
    virtual void d94();
    virtual void d98();
    virtual void d9C();
    virtual void dA0();
    virtual void dA4();
    virtual void dA8();
    virtual void dAC();
    virtual void dB0();
    virtual void dB4();
    virtual void dB8();
    virtual void dBC();
    virtual void dC0();
    virtual void dC4();
    virtual void dC8();
    virtual void dCC();
    virtual void dD0();
    virtual void dD4();
    virtual void dD8();
    virtual void dDC();
    virtual void dE0();
    virtual void dE4();
    virtual void dE8();
    virtual void dEC();
    virtual void dF0();
    virtual void dF4();
    virtual void dF8();
    virtual void dFC();
    virtual void d100();
    virtual void d104();
    virtual void d108();
    virtual void d10C();
    virtual void d110();
    virtual void d114();
    virtual void d118();
    virtual void d11C();
    virtual void d120();
    virtual void d124();
    virtual void d128();
    virtual void d12C();
    virtual u8 f(int);
};
struct M2CV_54_64_int_u8 {
    u8 pad[0x54];
    virtual void d8();
    virtual void dC();
    virtual void d10();
    virtual void d14();
    virtual void d18();
    virtual void d1C();
    virtual void d20();
    virtual void d24();
    virtual void d28();
    virtual void d2C();
    virtual void d30();
    virtual void d34();
    virtual void d38();
    virtual void d3C();
    virtual void d40();
    virtual void d44();
    virtual void d48();
    virtual void d4C();
    virtual void d50();
    virtual void d54();
    virtual void d58();
    virtual void d5C();
    virtual void d60();
    virtual u8 f(int);
};
struct M2CV_54_64_voidp_u8 {
    u8 pad[0x54];
    virtual void d8();
    virtual void dC();
    virtual void d10();
    virtual void d14();
    virtual void d18();
    virtual void d1C();
    virtual void d20();
    virtual void d24();
    virtual void d28();
    virtual void d2C();
    virtual void d30();
    virtual void d34();
    virtual void d38();
    virtual void d3C();
    virtual void d40();
    virtual void d44();
    virtual void d48();
    virtual void d4C();
    virtual void d50();
    virtual void d54();
    virtual void d58();
    virtual void d5C();
    virtual void d60();
    virtual u8 f(void*);
};

void World13718C(int arg0) {
    int temp_r3;

    temp_r3 = SBC_11AA24();
    if (SBC_CB82C((void*)(temp_r3 + 0x16C), (int)(arg0), (s16)(0x7FFF), (int)(0)) == 0) {
        SBC_CC0B8((int)(temp_r3 + 0x16C), (int)(arg0));
    }
}

void World1371EC(int arg0, int arg1) {
    int temp_r3;

    temp_r3 = SBC_11AA24();
    if (SBC_CB82C((void*)(temp_r3 + 0x16C), (int)(arg0), (s16)((s16) (arg1 * 0x1E)), (int)(0)) == 0) {
        SBC_CC0B8((int)(temp_r3 + 0x16C), (int)(arg0));
    }
}

void World137BDC(f32 farg0) {
    f32 sp8;
    int temp_r31;

    temp_r31 = SBC_11AA24();
    sp8 = SBC_800082E8((f32)(farg0));
    SBC_ADDAC((int)(temp_r31), (f32*)(&sp8));
}

void World1385E4(s8* arg0) {
    SBC_B0DA4((void*)(((void*)SBC_11AA24())), (s8*)(arg0));
}

void World1387F4(s8* arg0) {
    SBC_B10AC((void*)(((void*)SBC_11AA24())), (s8*)(arg0));
}

void World138A08() {
    void* world = (void*)SBC_11AA24();
    if ((s16) M2C_FIELD(world, s16 *, 0xE) == 0) {
        SBC_ABCEC((int)world);
    }
}

void World139C50() {
#ifdef MODULE_SERVER
    u16 temp_r31;
    void* temp_r3;

    temp_r3 = ((void*)SBC_11AA24());
    M2C_FIELD(temp_r3, s8*, 0x161) = -1;
    SBC_A341C((int)(M2C_FIELD(temp_r3, void**, 0x110)));
    temp_r31 = M2C_FIELD(temp_r3, u16*, 0);
    if (((u8)SBC_A35EC((int)(0x1E1))) != 0) {
        ((M2CV_0_10_u16_int*)((*(void***)&SBD_4ACB8)))->f(temp_r31);
        SBC_A3668();
    }

#else
    u16 temp_r31;
    void* temp_r3;

    temp_r3 = ((void*)SBC_11AA24());
    M2C_FIELD(temp_r3, s8*, 0x161) = -1;
    SBC_A341C((int)(M2C_FIELD(temp_r3, void**, 0x110)));
    temp_r31 = M2C_FIELD(temp_r3, u16*, 0);
    if (((u8)SBC_A35EC((int)(0x1E1))) != 0) {
        SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)((s16) temp_r31));
        SBC_A3668();
    }

#endif
}

void World139D80(int arg0) {
#ifdef MODULE_SERVER
    u8 temp_r31;
    u16 temp_r30;
    void* temp_r3;

    temp_r3 = ((void*)SBC_11AA24());
    M2C_FIELD(temp_r3, int*, 0x44) = arg0;
    SBC_A341C((int)(M2C_FIELD(temp_r3, void**, 0x110)));
    temp_r30 = M2C_FIELD(temp_r3, u16*, 0);
    temp_r31 = (u8) M2C_FIELD(temp_r3, int*, 0x44);
    if (((u8)SBC_A35EC((int)(0x1E3))) != 0) {
        ((M2CV_0_10_u16_int*)((*(void***)&SBD_4ACB8)))->f(temp_r30);
        ((M2CV_0_C_u8_int*)((*(void***)&SBD_4ACB8)))->f(temp_r31);
        SBC_A3668();
    }

#else
    u16 temp_r31;
    u8 temp_r30;
    void* temp_r3;

    temp_r3 = ((void*)SBC_11AA24());
    M2C_FIELD(temp_r3, int*, 0x44) = arg0;
    SBC_A341C((int)(M2C_FIELD(temp_r3, void**, 0x110)));
    temp_r31 = M2C_FIELD(temp_r3, u16*, 0);
    temp_r30 = (u8) M2C_FIELD(temp_r3, int*, 0x44);
    if (((u8)SBC_A35EC((int)(0x1E3))) != 0) {
        SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)((s16) temp_r31));
        SBC_80018A7C((int)((*(void**)&SBD_4ACB8)), (u8)(temp_r30));
        SBC_A3668();
    }

#endif
}

void World139E0C() {
#ifdef MODULE_SERVER
    u8 temp_r31;
    u16 temp_r30;
    void* temp_r3;

    temp_r3 = ((void*)SBC_11AA24());
    M2C_FIELD(temp_r3, int*, 0x44) = 0xFF;
    SBC_A341C((int)(M2C_FIELD(temp_r3, void**, 0x110)));
    temp_r30 = M2C_FIELD(temp_r3, u16*, 0);
    temp_r31 = (u8) M2C_FIELD(temp_r3, int*, 0x44);
    if (((u8)SBC_A35EC((int)(0x1E3))) != 0) {
        ((M2CV_0_10_u16_int*)((*(void***)&SBD_4ACB8)))->f(temp_r30);
        ((M2CV_0_C_u8_int*)((*(void***)&SBD_4ACB8)))->f(temp_r31);
        SBC_A3668();
    }

#else
    u16 temp_r31;
    u8 temp_r30;
    void* temp_r3;

    temp_r3 = ((void*)SBC_11AA24());
    M2C_FIELD(temp_r3, int*, 0x44) = 0xFF;
    SBC_A341C((int)(M2C_FIELD(temp_r3, void**, 0x110)));
    temp_r31 = M2C_FIELD(temp_r3, u16*, 0);
    temp_r30 = (u8) M2C_FIELD(temp_r3, int*, 0x44);
    if (((u8)SBC_A35EC((int)(0x1E3))) != 0) {
        SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)((s16) temp_r31));
        SBC_80018A7C((int)((*(void**)&SBD_4ACB8)), (u8)(temp_r30));
        SBC_A3668();
    }

#endif
}

void World13A6FC(int arg0, f32 farg0) {
    if (arg0 < 0) {
loop_1:
        goto loop_1;
    }
    SBC_AF12C((int)(((void*)SBC_11AA24())), (int)(arg0), (int)(0U), (int)(0), (f32)(farg0), (f32)(0.0f), (f32)(0.0f));
}

void World13A768(int arg0, f32 farg0, f32 farg1) {
    if (arg0 < 0) {
loop_1:
        goto loop_1;
    }
    SBC_AF12C((int)(((void*)SBC_11AA24())), (int)(arg0), (int)(0U), (int)(0), (f32)(farg0), (f32)(0.0f), (f32)(farg1));
}

void World13A83C(int arg0, int arg1) {
    if (arg0 < 0) {
loop_1:
        goto loop_1;
    }
    SBC_AF12C((int)(((void*)SBC_11AA24())), (int)(arg0), (int)(1U), (int)(arg1), (f32)(5.0f), (f32)(0.0f), (f32)(0.0f));
}

void World13AA6C() {
#ifdef MODULE_SERVER
    u16 temp_r31;
    void* temp_r3;

    temp_r3 = ((void*)SBC_11AA24());
    M2C_FIELD(temp_r3, s8*, 0x162) = 0;
    SBC_A341C((int)(M2C_FIELD(temp_r3, void**, 0x110)));
    temp_r31 = M2C_FIELD(temp_r3, u16*, 0);
    if (((u8)SBC_A35EC((int)(0x1EE))) != 0) {
        ((M2CV_0_10_u16_int*)((*(void***)&SBD_4ACB8)))->f(temp_r31);
        SBC_A3668();
    }

#else
    u16 temp_r31;
    void* temp_r3;

    temp_r3 = ((void*)SBC_11AA24());
    M2C_FIELD(temp_r3, s8*, 0x162) = 0;
    SBC_A341C((int)(M2C_FIELD(temp_r3, void**, 0x110)));
    temp_r31 = M2C_FIELD(temp_r3, u16*, 0);
    if (((u8)SBC_A35EC((int)(0x1EE))) != 0) {
        SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)((s16) temp_r31));
        SBC_A3668();
    }

#endif
}

void World13B440(int arg0) {
#ifdef MODULE_SERVER
    u16 temp_r31;
    u16 temp_r31_2;
    void* temp_r3;

    temp_r3 = ((void*)SBC_11AA24());
    SBC_A341C((int)(M2C_FIELD(temp_r3, void**, 0x110)));
    if (arg0 != 0) {
        temp_r31 = M2C_FIELD(temp_r3, u16*, 0);
        if (((u8)SBC_A35EC((int)(0x1DD))) != 0) {
            ((M2CV_0_10_u16_int*)((*(void***)&SBD_4ACB8)))->f(temp_r31);
            ((M2CV_0_20_int_int*)((*(void***)&SBD_4ACB8)))->f(1);
            SBC_A3668();
        }
    } else {
        temp_r31_2 = M2C_FIELD(temp_r3, u16*, 0);
        if (((u8)SBC_A35EC((int)(0x1DE))) != 0) {
            ((M2CV_0_10_u16_int*)((*(void***)&SBD_4ACB8)))->f(temp_r31_2);
            ((M2CV_0_20_int_int*)((*(void***)&SBD_4ACB8)))->f(1);
            SBC_A3668();
        }
    }

#else
    u16 temp_r31;
    u16 temp_r31_2;
    void* temp_r3;

    temp_r3 = ((void*)SBC_11AA24());
    SBC_A341C((int)(M2C_FIELD(temp_r3, void**, 0x110)));
    if (arg0 != 0) {
        temp_r31 = M2C_FIELD(temp_r3, u16*, 0);
        if (((u8)SBC_A35EC((int)(0x1DD))) != 0) {
            SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)((s16) temp_r31));
            SBC_80018A64((void*)((*(void**)&SBD_4ACB8)), (s8)(1));
            SBC_A3668();
        }
    } else {
        temp_r31_2 = M2C_FIELD(temp_r3, u16*, 0);
        if (((u8)SBC_A35EC((int)(0x1DE))) != 0) {
            SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)((s16) temp_r31_2));
            SBC_80018A64((void*)((*(void**)&SBD_4ACB8)), (s8)(1));
            SBC_A3668();
        }
    }

#endif
}

void World13B50C(int arg0) {
#ifdef MODULE_SERVER
    u16 temp_r31;
    u16 temp_r31_2;
    void* temp_r3;

    temp_r3 = ((void*)SBC_11AA24());
    SBC_A341C((int)(M2C_FIELD(temp_r3, void**, 0x110)));
    if (arg0 != 0) {
        temp_r31 = M2C_FIELD(temp_r3, u16*, 0);
        if (((u8)SBC_A35EC((int)(0x1DD))) != 0) {
            ((M2CV_0_10_u16_int*)((*(void***)&SBD_4ACB8)))->f(temp_r31);
            ((M2CV_0_20_int_int*)((*(void***)&SBD_4ACB8)))->f(0);
            SBC_A3668();
        }
    } else {
        temp_r31_2 = M2C_FIELD(temp_r3, u16*, 0);
        if (((u8)SBC_A35EC((int)(0x1DE))) != 0) {
            ((M2CV_0_10_u16_int*)((*(void***)&SBD_4ACB8)))->f(temp_r31_2);
            ((M2CV_0_20_int_int*)((*(void***)&SBD_4ACB8)))->f(0);
            SBC_A3668();
        }
    }

#else
    u16 temp_r31;
    u16 temp_r31_2;
    void* temp_r3;

    temp_r3 = ((void*)SBC_11AA24());
    SBC_A341C((int)(M2C_FIELD(temp_r3, void**, 0x110)));
    if (arg0 != 0) {
        temp_r31 = M2C_FIELD(temp_r3, u16*, 0);
        if (((u8)SBC_A35EC((int)(0x1DD))) != 0) {
            SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)((s16) temp_r31));
            SBC_80018A64((void*)((*(void**)&SBD_4ACB8)), (s8)(0));
            SBC_A3668();
        }
    } else {
        temp_r31_2 = M2C_FIELD(temp_r3, u16*, 0);
        if (((u8)SBC_A35EC((int)(0x1DE))) != 0) {
            SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)((s16) temp_r31_2));
            SBC_80018A64((void*)((*(void**)&SBD_4ACB8)), (s8)(0));
            SBC_A3668();
        }
    }

#endif
}

void World13BE7C() {
    SBC_14A408((void*)(&(*(void*)&SBD_AC0C4)));
}

void World13BEA4(int arg0, int arg1, u32 arg2) {
    SBC_14A440((void*)(&(*(void*)&SBD_AC0C4)), (int)(arg0), (int)(arg1), (u32)(arg2), (int)(0x7FFFFFFF));
}

void World13BEE0(int arg0, int arg1, u32 arg2, int arg3) {
    SBC_14A440((void*)(&(*(void*)&SBD_AC0C4)), (int)(arg0), (int)(arg1), (u32)(arg2), (int)(arg3));
}

void World13BF30() {
    SBC_14A6C4((void*)(&(*(void*)&SBD_AC0C4)));
}

void World13C070() {

}

void World139928(int arg0) {
#ifdef MODULE_SERVER
    u16 temp_r31_2;
    void* temp_r31;

    temp_r31 = ((void*)SBC_11AA24());
    if (arg0 != 0) {
        M2C_FIELD(temp_r31, u8*, 0x22) = (u8) (M2C_FIELD(temp_r31, u8*, 0x22) | 4);
    } else {
        M2C_FIELD(temp_r31, u8*, 0x22) = (u8) (M2C_FIELD(temp_r31, u8*, 0x22) & 0xFFFFFFFB);
    }
    SBC_A341C((int)(M2C_FIELD(temp_r31, void**, 0x110)));
    temp_r31_2 = M2C_FIELD(temp_r31, u16*, 0);
    if (((u8)SBC_A35EC((int)(0x194))) != 0) {
        ((M2CV_0_10_u16_int*)((*(void***)&SBD_4ACB8)))->f(temp_r31_2);
        ((M2CV_0_20_s8_int*)((*(void***)&SBD_4ACB8)))->f(arg0);
        SBC_A3668();
    }

#else
    u16 temp_r31_2;
    void* temp_r31;

    temp_r31 = ((void*)SBC_11AA24());
    if (arg0 != 0) {
        M2C_FIELD(temp_r31, u8*, 0x22) = (u8) (M2C_FIELD(temp_r31, u8*, 0x22) | 4);
    } else {
        M2C_FIELD(temp_r31, u8*, 0x22) = (u8) (M2C_FIELD(temp_r31, u8*, 0x22) & 0xFFFFFFFB);
    }
    SBC_A341C((int)(M2C_FIELD(temp_r31, void**, 0x110)));
    temp_r31_2 = M2C_FIELD(temp_r31, u16*, 0);
    if (((u8)SBC_A35EC((int)(0x194))) != 0) {
        SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)((s16) temp_r31_2));
        SBC_80018A64((void*)((*(void**)&SBD_4ACB8)), (s8)(arg0));
        SBC_A3668();
    }

#endif
}

void World1399CC(int arg0) {
#ifdef MODULE_SERVER
    u16 temp_r31_2;
    void* temp_r31;

    temp_r31 = ((void*)SBC_11AA24());
    if (arg0 != 0) {
        M2C_FIELD(temp_r31, u8*, 0x22) = (u8) (M2C_FIELD(temp_r31, u8*, 0x22) | 8);
    } else {
        M2C_FIELD(temp_r31, u8*, 0x22) = (u8) (M2C_FIELD(temp_r31, u8*, 0x22) & 0xFFFFFFF7);
    }
    SBC_A341C((int)(M2C_FIELD(temp_r31, void**, 0x110)));
    temp_r31_2 = M2C_FIELD(temp_r31, u16*, 0);
    if (((u8)SBC_A35EC((int)(0x195))) != 0) {
        ((M2CV_0_10_u16_int*)((*(void***)&SBD_4ACB8)))->f(temp_r31_2);
        ((M2CV_0_20_s8_int*)((*(void***)&SBD_4ACB8)))->f(arg0);
        SBC_A3668();
    }

#else
    u16 temp_r31_2;
    void* temp_r31;

    temp_r31 = ((void*)SBC_11AA24());
    if (arg0 != 0) {
        M2C_FIELD(temp_r31, u8*, 0x22) = (u8) (M2C_FIELD(temp_r31, u8*, 0x22) | 8);
    } else {
        M2C_FIELD(temp_r31, u8*, 0x22) = (u8) (M2C_FIELD(temp_r31, u8*, 0x22) & 0xFFFFFFF7);
    }
    SBC_A341C((int)(M2C_FIELD(temp_r31, void**, 0x110)));
    temp_r31_2 = M2C_FIELD(temp_r31, u16*, 0);
    if (((u8)SBC_A35EC((int)(0x195))) != 0) {
        SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)((s16) temp_r31_2));
        SBC_80018A64((void*)((*(void**)&SBD_4ACB8)), (s8)(arg0));
        SBC_A3668();
    }

#endif
}

void World139B94(int arg0, int arg1, int arg_sp0) {
#ifdef MODULE_SERVER
    u16 temp_r31_2;
    void* temp_r31;

    temp_r31 = ((void*)SBC_11AA24());
    if (arg0 >= 0x15) {
loop_1:
        goto loop_1;
    }
    if (arg1 < 0) {
        M2C_FIELD(temp_r31, s8*, 0x161) = arg0;
    } else {
        M2C_FIELD(temp_r31, s8*, 0x161) = -1;
    }
    SBC_A341C((int)(M2C_FIELD(temp_r31, void**, 0x110)));
    temp_r31_2 = M2C_FIELD(temp_r31, u16*, 0);
    if (((u8)SBC_A35EC((int)(0x1E0))) != 0) {
        ((M2CV_0_10_u16_int*)((*(void***)&SBD_4ACB8)))->f(temp_r31_2);
        ((M2CV_0_20_s8_int*)((*(void***)&SBD_4ACB8)))->f(arg0);
        ((M2CV_0_24_s16_int*)((*(void***)&SBD_4ACB8)))->f(arg1);
        SBC_A3668();
    }

#else
    u16 temp_r31_2;
    void* temp_r31;

    temp_r31 = ((void*)SBC_11AA24());
    if (arg0 >= 0x15) {
loop_1:
        goto loop_1;
    }
    if (arg1 < 0) {
        M2C_FIELD(temp_r31, s8*, 0x161) = arg0;
    } else {
        M2C_FIELD(temp_r31, s8*, 0x161) = -1;
    }
    SBC_A341C((int)(M2C_FIELD(temp_r31, void**, 0x110)));
    temp_r31_2 = M2C_FIELD(temp_r31, u16*, 0);
    if (((u8)SBC_A35EC((int)(0x1E0))) != 0) {
        SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)((s16) temp_r31_2));
        SBC_80018A64((void*)((*(void**)&SBD_4ACB8)), (s8)(arg0));
        SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)(arg1));
        SBC_A3668();
    }

#endif
}

void World139CB8(u8 arg0, int arg1, int arg2, int arg_sp0) {
#ifdef MODULE_SERVER
    u16 temp_r31_2;
    void* temp_r31;

    temp_r31 = ((void*)SBC_11AA24());
    if (arg1 < 0) {
loop_1:
        goto loop_1;
    }
    if (arg2 < 0) {
loop_3:
        goto loop_3;
    }
    SBC_A341C((int)(M2C_FIELD(temp_r31, void**, 0x110)));
    temp_r31_2 = M2C_FIELD(temp_r31, u16*, 0);
    if (((u8)SBC_A35EC((int)(0x1E2))) != 0) {
        ((M2CV_0_10_u16_int*)((*(void***)&SBD_4ACB8)))->f(temp_r31_2);
        ((M2CV_0_C_u8_int*)((*(void***)&SBD_4ACB8)))->f((u8)(s8)arg0);
        ((M2CV_0_24_s16_int*)((*(void***)&SBD_4ACB8)))->f(arg1);
        ((M2CV_0_24_s16_int*)((*(void***)&SBD_4ACB8)))->f(arg2);
        SBC_A3668();
    }

#else
    u16 temp_r31_2;
    void* temp_r31;

    temp_r31 = ((void*)SBC_11AA24());
    if (arg1 < 0) {
loop_1:
        goto loop_1;
    }
    if (arg2 < 0) {
loop_3:
        goto loop_3;
    }
    SBC_A341C((int)(M2C_FIELD(temp_r31, void**, 0x110)));
    temp_r31_2 = M2C_FIELD(temp_r31, u16*, 0);
    if (((u8)SBC_A35EC((int)(0x1E2))) != 0) {
        SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)((s16) temp_r31_2));
        SBC_80018A7C((int)((*(void**)&SBD_4ACB8)), (u8)(arg0));
        SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)(arg1));
        SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)(arg2));
        SBC_A3668();
    }

#endif
}

#ifdef MODULE_SERVER
// The server's message stream (mpsStream's virtual writers).
struct WStreamV {
    virtual void d8();
    virtual void U8(u8);
    virtual void W16(u16);
    virtual void W32(u32);
    virtual void F32(f32);
    virtual void d1C();
    virtual void S8(s8);
    virtual void S16(s16);
};
#endif

void World139F34(int arg0, int arg1, u32 arg2, u8 arg3, u8 arg4, u8 arg5, u8 arg6, int arg7, f32 farg0) {
    u16 temp_r26_2;
    void* temp_r26;

    temp_r26 = ((void*)SBC_11AA24());
    if (arg0 < 0) {
loop_1:
        goto loop_1;
    }
    if (arg1 < 0) {
loop_3:
        goto loop_3;
    }
    SBC_A341C((int)(M2C_FIELD(temp_r26, void**, 0x110)));
    temp_r26_2 = M2C_FIELD(temp_r26, u16*, 0);
    if (((u8)SBC_A35EC((int)(0x1E7))) != 0) {
#ifdef MODULE_SERVER
        (*(WStreamV**)&SBD_4ACB8)->W16(temp_r26_2);
        (*(WStreamV**)&SBD_4ACB8)->W32(arg2);
        (*(WStreamV**)&SBD_4ACB8)->S16(arg0);
        (*(WStreamV**)&SBD_4ACB8)->S16(arg1);
        (*(WStreamV**)&SBD_4ACB8)->F32(farg0);
        (*(WStreamV**)&SBD_4ACB8)->U8((u8)(s8)arg4);
        (*(WStreamV**)&SBD_4ACB8)->U8((u8)(s8)arg5);
        (*(WStreamV**)&SBD_4ACB8)->U8((u8)(s8)arg6);
        (*(WStreamV**)&SBD_4ACB8)->U8((u8)(s8)arg3);
        (*(WStreamV**)&SBD_4ACB8)->S8(arg7);
        (*(WStreamV**)&SBD_4ACB8)->S8(0);
#else
        SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)((s16) temp_r26_2));
        SBC_80018ACC((int)((*(void**)&SBD_4ACB8)), (int)(arg2));
        SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)(arg0));
        SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)(arg1));
        SBC_80018B2C((int)((*(void**)&SBD_4ACB8)), (f32)(farg0));
        SBC_80018A7C((int)((*(void**)&SBD_4ACB8)), (u8)(arg4));
        SBC_80018A7C((int)((*(void**)&SBD_4ACB8)), (u8)(arg5));
        SBC_80018A7C((int)((*(void**)&SBD_4ACB8)), (u8)(arg6));
        SBC_80018A7C((int)((*(void**)&SBD_4ACB8)), (u8)(arg3));
        SBC_80018A64((void*)((*(void**)&SBD_4ACB8)), (s8)(arg7));
        SBC_80018A64((void*)((*(void**)&SBD_4ACB8)), (s8)(0));
#endif
        SBC_A3668();
    }
}

void World13A11C(u32 arg0) {
    int world = SBC_11AA24();
    if (arg0 < 0xFU) {
        SBC_AD178(world, (u32)(arg0));
    }
}

void World13A158(u32 arg0) {
    int world = SBC_11AA24();
    if (arg0 < 0xFU) {
        SBC_AD20C(world, (u32)(arg0));
    }
}

void World13A430(s16 arg0, u16 arg1, f32 farg0) {
    int sp8;
    void* temp_r3;

    temp_r3 = ((void*)SBC_11AA24());
    if (SBC_18240(SBC_B1AC((int)(M2C_FIELD(temp_r3, void**, 0x110))), (u16)(arg1), (int*)(&sp8)) == 0) {
loop_1:
        goto loop_1;
    }
    SBC_AEF70((int)(temp_r3), (int)(&sp8), (s16)(arg0), (int)(1), (f32)(farg0));
}

void World13A544(s16 arg0, u16 arg1, f32 farg0) {
    int sp8;
    void* temp_r3;

    temp_r3 = ((void*)SBC_11AA24());
    if (SBC_18240(SBC_B1AC((int)(M2C_FIELD(temp_r3, void**, 0x110))), (u16)(arg1), (int*)(&sp8)) == 0) {
loop_1:
        goto loop_1;
    }
    SBC_AEF70((int)(temp_r3), (int)(&sp8), (s16)(arg0), (int)(0), (f32)(farg0));
}

void World13A8A4(int arg0, f32 farg0, f32 farg1) {
#ifdef MODULE_SERVER
    u16 temp_r31_2;
    void* temp_r31;

    temp_r31 = ((void*)SBC_11AA24());
    if (arg0 < 0) {
        M2C_FIELD(temp_r31, s8*, 0x162) = 1;
        M2C_FIELD(temp_r31, f32*, 0x58) = farg0;
        M2C_FIELD(temp_r31, f32*, 0x5C) = farg1;
    } else {
        M2C_FIELD(temp_r31, s8*, 0x162) = 0;
    }
    SBC_A341C((int)(M2C_FIELD(temp_r31, void**, 0x110)));
    temp_r31_2 = M2C_FIELD(temp_r31, u16*, 0);
    if (((u8)SBC_A35EC((int)(0x1EC))) != 0) {
        ((M2CV_0_10_u16_int*)((*(void***)&SBD_4ACB8)))->f(temp_r31_2);
        ((M2CV_0_18_f32_int*)((*(void***)&SBD_4ACB8)))->f(farg0);
        ((M2CV_0_18_f32_int*)((*(void***)&SBD_4ACB8)))->f(farg1);
        ((M2CV_0_24_s16_int*)((*(void***)&SBD_4ACB8)))->f(arg0);
        SBC_A3668();
    }

#else
    u16 temp_r31_2;
    void* temp_r31;

    temp_r31 = ((void*)SBC_11AA24());
    if (arg0 < 0) {
        M2C_FIELD(temp_r31, s8*, 0x162) = 1;
        M2C_FIELD(temp_r31, f32*, 0x58) = farg0;
        M2C_FIELD(temp_r31, f32*, 0x5C) = farg1;
    } else {
        M2C_FIELD(temp_r31, s8*, 0x162) = 0;
    }
    SBC_A341C((int)(M2C_FIELD(temp_r31, void**, 0x110)));
    temp_r31_2 = M2C_FIELD(temp_r31, u16*, 0);
    if (((u8)SBC_A35EC((int)(0x1EC))) != 0) {
        SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)((s16) temp_r31_2));
        SBC_80018B2C((int)((*(void**)&SBD_4ACB8)), (f32)(farg0));
        SBC_80018B2C((int)((*(void**)&SBD_4ACB8)), (f32)(farg1));
        SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)(arg0));
        SBC_A3668();
    }

#endif
}

void World13A988(int arg0, f32 farg0, f32 farg1) {
#ifdef MODULE_SERVER
    u16 temp_r31_2;
    void* temp_r31;

    temp_r31 = ((void*)SBC_11AA24());
    if (arg0 < 0) {
        M2C_FIELD(temp_r31, s8*, 0x162) = 2;
        M2C_FIELD(temp_r31, f32*, 0x58) = farg0;
        M2C_FIELD(temp_r31, f32*, 0x5C) = farg1;
    } else {
        M2C_FIELD(temp_r31, s8*, 0x162) = 0;
    }
    SBC_A341C((int)(M2C_FIELD(temp_r31, void**, 0x110)));
    temp_r31_2 = M2C_FIELD(temp_r31, u16*, 0);
    if (((u8)SBC_A35EC((int)(0x1ED))) != 0) {
        ((M2CV_0_10_u16_int*)((*(void***)&SBD_4ACB8)))->f(temp_r31_2);
        ((M2CV_0_18_f32_int*)((*(void***)&SBD_4ACB8)))->f(farg0);
        ((M2CV_0_18_f32_int*)((*(void***)&SBD_4ACB8)))->f(farg1);
        ((M2CV_0_24_s16_int*)((*(void***)&SBD_4ACB8)))->f(arg0);
        SBC_A3668();
    }

#else
    u16 temp_r31_2;
    void* temp_r31;

    temp_r31 = ((void*)SBC_11AA24());
    if (arg0 < 0) {
        M2C_FIELD(temp_r31, s8*, 0x162) = 2;
        M2C_FIELD(temp_r31, f32*, 0x58) = farg0;
        M2C_FIELD(temp_r31, f32*, 0x5C) = farg1;
    } else {
        M2C_FIELD(temp_r31, s8*, 0x162) = 0;
    }
    SBC_A341C((int)(M2C_FIELD(temp_r31, void**, 0x110)));
    temp_r31_2 = M2C_FIELD(temp_r31, u16*, 0);
    if (((u8)SBC_A35EC((int)(0x1ED))) != 0) {
        SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)((s16) temp_r31_2));
        SBC_80018B2C((int)((*(void**)&SBD_4ACB8)), (f32)(farg0));
        SBC_80018B2C((int)((*(void**)&SBD_4ACB8)), (f32)(farg1));
        SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)(arg0));
        SBC_A3668();
    }

#endif
}

bool World13B8C0(int arg0) {
    void* temp_r31;

    temp_r31 = ((void*)SBC_11AA24());
    return (s16)SBC_C21C((int)(temp_r31), (int)(arg0)) <= M2C_FIELD(temp_r31, s16*, 0x1A);
}

u8 World1398EC() {
    void* temp_r3;

    temp_r3 = M2C_FIELD(((void*)SBC_11AA24()), void **, 0x26C);
    return (u8) (((M2CV_4_14__int*)(temp_r3))->f() == 0);
}

int World136AAC() {
    return ((u16) M2C_FIELD(((void*)SBC_11AA24()), u16 *, 4) >> 4U) & 1;
}

int World136AD4() {
    return ((u16) M2C_FIELD(((void*)SBC_11AA24()), u16 *, 4) >> 5U) & 1;
}

bool World136AFC() {
    return M2C_FIELD(((void*)SBC_11AA24()), u16 *, 4) == 0x8011;
}

bool World136B38() {
    return M2C_FIELD(((void*)SBC_11AA24()), u16 *, 4) == 0x8012;
}

bool World136B74() {
    return M2C_FIELD(((void*)SBC_11AA24()), u16 *, 4) == 0x8014;
}

void World136FC8(u8 arg0, int arg1) {
    u16 temp_r0;

    void* world = (void*)SBC_11AA24();
    temp_r0 = M2C_FIELD(world, u16 *, 4);
    if ((temp_r0 == 0x8011) || (temp_r0 == 0x8014)) {
        SBC_AFA54((int)world, (u8)(arg0), (u8)((u8) (arg1 != 0)));
    }
}

int World1376E8(void* arg0) {
    u8 temp_r3_2;
    void* temp_r31;
    void* temp_r3;

    temp_r31 = ((void*)SBC_11AA24());
    temp_r3 = ((void*)SBC_11EA74((int)(arg0)));
    temp_r3_2 = ((M2CV_54_114__u8*)(temp_r3))->f();
    if ((s32) temp_r3_2 >= 2) {
        return 1;
    }
    if (((s32) temp_r3_2 == 1) && (((M2CV_54_64_voidp_u8*)(temp_r31))->f(temp_r3) == 0)) {
        return 1;
    }
    return 0;
}

bool World1389B8() {
    int var_r3;
    void** temp_r3;

    temp_r3 = M2C_FIELD(((void*)SBC_11AA24()), void ***, 0x244);
    if (temp_r3 != NULL) {
        var_r3 = ((M2CV_0_14__int*)(temp_r3))->f();
    } else {
        var_r3 = 0;
    }
    return var_r3 == 2;
}

int World139B1C() {
    return ((u8) M2C_FIELD(((void*)SBC_11AA24()), u8 *, 0x22) >> 4U) & 1;
}

int World13A2C4() {
    return ((u8) M2C_FIELD(((void*)SBC_11AA24()), u8 *, 0x22) >> 6U) & 1;
}

void World13B188(void* arg0) {
    int world = SBC_11AA24();
    int id = 0xFFFF;
    if (arg0 != NULL) {
        id = *(u16*)SBC_11EA74((int)arg0);
    }
    SBC_AAC64(world, 8, id);
}

int World13BCB4() {
    return M2C_FIELD(((void*)SBC_11AA24()), s16 *, 0x458) > 0;
}

void World13BF1C() {
    M2C_FIELD(&(*(int*)&SBD_AC0C4), s32 *, 0x78) = 0;
}
