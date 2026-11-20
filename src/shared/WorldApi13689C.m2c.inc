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
        M2C_FIELD(*(*(void***)&SBD_4ACB8), M2C_UNK (**)(void **, u16), 0x10)((*(void***)&SBD_4ACB8), temp_r31);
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
    u16 temp_r30;
    u8 temp_r31;
    void* temp_r3;

    temp_r3 = ((void*)SBC_11AA24());
    M2C_FIELD(temp_r3, int*, 0x44) = arg0;
    SBC_A341C((int)(M2C_FIELD(temp_r3, void**, 0x110)));
    temp_r30 = M2C_FIELD(temp_r3, u16*, 0);
    temp_r31 = (u8) M2C_FIELD(temp_r3, int*, 0x44);
    if (((u8)SBC_A35EC((int)(0x1E3))) != 0) {
        M2C_FIELD(*(*(void***)&SBD_4ACB8), M2C_UNK (**)(void **, u16), 0x10)((*(void***)&SBD_4ACB8), temp_r30);
        M2C_FIELD(*(*(void***)&SBD_4ACB8), M2C_UNK (**)(void **, u8), 0xC)((*(void***)&SBD_4ACB8), temp_r31);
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
    u16 temp_r30;
    u8 temp_r31;
    void* temp_r3;

    temp_r3 = ((void*)SBC_11AA24());
    M2C_FIELD(temp_r3, int*, 0x44) = 0xFF;
    SBC_A341C((int)(M2C_FIELD(temp_r3, void**, 0x110)));
    temp_r30 = M2C_FIELD(temp_r3, u16*, 0);
    temp_r31 = (u8) M2C_FIELD(temp_r3, int*, 0x44);
    if (((u8)SBC_A35EC((int)(0x1E3))) != 0) {
        M2C_FIELD(*(*(void***)&SBD_4ACB8), M2C_UNK (**)(void **, u16), 0x10)((*(void***)&SBD_4ACB8), temp_r30);
        M2C_FIELD(*(*(void***)&SBD_4ACB8), M2C_UNK (**)(void **, u8), 0xC)((*(void***)&SBD_4ACB8), temp_r31);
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
        M2C_FIELD(*(*(void***)&SBD_4ACB8), M2C_UNK (**)(void **, u16), 0x10)((*(void***)&SBD_4ACB8), temp_r31);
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
            M2C_FIELD(*(*(void***)&SBD_4ACB8), M2C_UNK (**)(void **, u16), 0x10)((*(void***)&SBD_4ACB8), temp_r31);
            M2C_FIELD(*(*(void***)&SBD_4ACB8), M2C_UNK (**)(void **, M2C_UNK), 0x20)((*(void***)&SBD_4ACB8), 1);
            SBC_A3668();
        }
    } else {
        temp_r31_2 = M2C_FIELD(temp_r3, u16*, 0);
        if (((u8)SBC_A35EC((int)(0x1DE))) != 0) {
            M2C_FIELD(*(*(void***)&SBD_4ACB8), M2C_UNK (**)(void **, u16), 0x10)((*(void***)&SBD_4ACB8), temp_r31_2);
            M2C_FIELD(*(*(void***)&SBD_4ACB8), M2C_UNK (**)(void **, M2C_UNK), 0x20)((*(void***)&SBD_4ACB8), 1);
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
            M2C_FIELD(*(*(void***)&SBD_4ACB8), M2C_UNK (**)(void **, u16), 0x10)((*(void***)&SBD_4ACB8), temp_r31);
            M2C_FIELD(*(*(void***)&SBD_4ACB8), M2C_UNK (**)(void **, M2C_UNK), 0x20)((*(void***)&SBD_4ACB8), 0);
            SBC_A3668();
        }
    } else {
        temp_r31_2 = M2C_FIELD(temp_r3, u16*, 0);
        if (((u8)SBC_A35EC((int)(0x1DE))) != 0) {
            M2C_FIELD(*(*(void***)&SBD_4ACB8), M2C_UNK (**)(void **, u16), 0x10)((*(void***)&SBD_4ACB8), temp_r31_2);
            M2C_FIELD(*(*(void***)&SBD_4ACB8), M2C_UNK (**)(void **, M2C_UNK), 0x20)((*(void***)&SBD_4ACB8), 0);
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
        M2C_FIELD(*(*(void***)&SBD_4ACB8), M2C_UNK (**)(void **, u16), 0x10)((*(void***)&SBD_4ACB8), temp_r31_2);
        M2C_FIELD(*(*(void***)&SBD_4ACB8), M2C_UNK (**)(void **, s8), 0x20)((*(void***)&SBD_4ACB8), arg0);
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
        M2C_FIELD(*(*(void***)&SBD_4ACB8), M2C_UNK (**)(void **, u16), 0x10)((*(void***)&SBD_4ACB8), temp_r31_2);
        M2C_FIELD(*(*(void***)&SBD_4ACB8), M2C_UNK (**)(void **, s8), 0x20)((*(void***)&SBD_4ACB8), arg0);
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
        M2C_FIELD(*(*(void***)&SBD_4ACB8), M2C_UNK (**)(void **, u16), 0x10)((*(void***)&SBD_4ACB8), temp_r31_2);
        M2C_FIELD(*(*(void***)&SBD_4ACB8), M2C_UNK (**)(void **, s8), 0x20)((*(void***)&SBD_4ACB8), arg0);
        M2C_FIELD(*(*(void***)&SBD_4ACB8), M2C_UNK (**)(void **, s16), 0x24)((*(void***)&SBD_4ACB8), arg1);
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
        M2C_FIELD(*(*(void***)&SBD_4ACB8), M2C_UNK (**)(void **, u16), 0x10)((*(void***)&SBD_4ACB8), temp_r31_2);
        M2C_FIELD(*(*(void***)&SBD_4ACB8), M2C_UNK (**)(void **, u8), 0xC)((*(void***)&SBD_4ACB8), arg0);
        M2C_FIELD(*(*(void***)&SBD_4ACB8), M2C_UNK (**)(void **, s16), 0x24)((*(void***)&SBD_4ACB8), arg1);
        M2C_FIELD(*(*(void***)&SBD_4ACB8), M2C_UNK (**)(void **, s16), 0x24)((*(void***)&SBD_4ACB8), arg2);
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
        M2C_FIELD(*(*(void***)&SBD_4ACB8), M2C_UNK (**)(void **, u16), 0x10)((*(void***)&SBD_4ACB8), temp_r31_2);
        M2C_FIELD(*(*(void***)&SBD_4ACB8), M2C_UNK (**)(void **, f32), 0x18)((*(void***)&SBD_4ACB8), farg0);
        M2C_FIELD(*(*(void***)&SBD_4ACB8), M2C_UNK (**)(void **, f32), 0x18)((*(void***)&SBD_4ACB8), farg1);
        M2C_FIELD(*(*(void***)&SBD_4ACB8), M2C_UNK (**)(void **, s16), 0x24)((*(void***)&SBD_4ACB8), arg0);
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
        M2C_FIELD(*(*(void***)&SBD_4ACB8), M2C_UNK (**)(void **, u16), 0x10)((*(void***)&SBD_4ACB8), temp_r31_2);
        M2C_FIELD(*(*(void***)&SBD_4ACB8), M2C_UNK (**)(void **, f32), 0x18)((*(void***)&SBD_4ACB8), farg0);
        M2C_FIELD(*(*(void***)&SBD_4ACB8), M2C_UNK (**)(void **, f32), 0x18)((*(void***)&SBD_4ACB8), farg1);
        M2C_FIELD(*(*(void***)&SBD_4ACB8), M2C_UNK (**)(void **, s16), 0x24)((*(void***)&SBD_4ACB8), arg0);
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

