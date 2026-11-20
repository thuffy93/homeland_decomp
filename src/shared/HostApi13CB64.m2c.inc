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
struct M2CV_0_14__int {
    virtual void d8();
    virtual void dC();
    virtual void d10();
    virtual int f();
};


int Host13CC84() {
    int temp_r31;

    temp_r31 = SBC_13CC4C();
    return temp_r31 - SBC_13CC14();
}

void Host13DE18() {

}

void Host13E0FC(int arg0, int arg1, int arg2, int arg_sp0) {
#ifdef MODULE_SERVER
    if (SBC_800D685C((int)(arg2)) >= 0x7AU) {
loop_1:
        goto loop_1;
    }
    SBC_147E20((int)(SBC_C388C((int)(((void*)SBC_11AA24()))) + 0x6A8), (int)(arg0), (int)(arg1), (int)(arg2));

#else
    if (SBC_800D685C((int)(arg2)) >= 0x7AU) {
loop_1:
        goto loop_1;
    }
    SBC_147E20((int)(SBC_C388C((int)(((void*)SBC_11AA24()))) + 0x688), (int)(arg0), (int)(arg1), (int)(arg2));

#endif
}

int Host13E4E0() {
    int var_r31;
    int var_r31_2;

    var_r31 = 0;
loop_1:
    if (SBC_80006C40((int)(var_r31)) != 0) {
        var_r31 += 1;
        if (var_r31 < 0x3C) {
            goto loop_1;
        }
    }
    if (var_r31 == 0x3C) {
        return -1;
    }
    var_r31_2 = 0;
loop_6:
    if ((SBC_80006CA8((int)(var_r31_2)) != 0) && (SBC_80006C40((int)(var_r31_2)) == 0)) {
        return 1;
    }
    var_r31_2 += 1;
    if (var_r31_2 >= 0x3C) {
        return 0;
    }
    goto loop_6;
}

int Host13E570() {
    int var_r31;
    int var_r31_2;

    var_r31 = 0;
loop_1:
    if (SBC_80006D30((int)(var_r31)) != 0) {
        var_r31 += 1;
        if (var_r31 < 0xF) {
            goto loop_1;
        }
    }
    if (var_r31 == 0xF) {
        return -1;
    }
    var_r31_2 = 0;
loop_6:
    if ((SBC_80006D98((int)(var_r31_2)) != 0) && (SBC_80006D30((int)(var_r31_2)) == 0)) {
        return 1;
    }
    var_r31_2 += 1;
    if (var_r31_2 >= 0xF) {
        return 0;
    }
    goto loop_6;
}

int Host13E658() {
#ifdef MODULE_SERVER
    u32 var_r31;

    var_r31 = 1U;
loop_1:
    if (SBC_80006E08((u32)(var_r31)) != 0) {
        var_r31 += 1;
        if (var_r31 < 0x16U) {
            goto loop_1;
        }
    }
    if (var_r31 == 0x16U) {
        return -2;
    }
    return SBC_148614((int)(SBC_C388C((int)(((void*)SBC_11AA24()))) + 0x6A8));

#else
    u32 var_r31;

    var_r31 = 1U;
loop_1:
    if (SBC_80006E08((u32)(var_r31)) != 0) {
        var_r31 += 1;
        if (var_r31 < 0x16U) {
            goto loop_1;
        }
    }
    if (var_r31 == 0x16U) {
        return -2;
    }
    return SBC_148614((int)(SBC_C388C((int)(((void*)SBC_11AA24()))) + 0x688));

#endif
}

void Host13E848() {

}

void Host13EC84(int arg0, int arg1, int arg2, int arg3, int arg4, int arg_sp0) {
#ifdef MODULE_SERVER
    SBC_1481DC((int)(SBC_C388C((int)(((void*)SBC_11AA24()))) + 0x6A8), (int)(arg0), (int)(arg1), (int)(arg2), (int)(arg3), (int)(arg4), (int)(0), (f32)(0.0f));

#else
    SBC_1481DC((int)(SBC_C388C((int)(((void*)SBC_11AA24()))) + 0x688), (int)(arg0), (int)(arg1), (int)(arg2), (int)(arg3), (int)(arg4), (int)(0), (f32)(0.0f));

#endif
}

void Host13ED70(int arg0, int arg1, int arg2, int arg3, int arg4, int arg_sp0) {
#ifdef MODULE_SERVER
    SBC_1481DC((int)(SBC_C388C((int)(((void*)SBC_11AA24()))) + 0x6A8), (int)(arg0), (int)(arg1), (int)(arg2), (int)(arg3), (int)(arg4), (int)(1), (f32)(0.0f));

#else
    SBC_1481DC((int)(SBC_C388C((int)(((void*)SBC_11AA24()))) + 0x688), (int)(arg0), (int)(arg1), (int)(arg2), (int)(arg3), (int)(arg4), (int)(1), (f32)(0.0f));

#endif
}

void Host13F8F0(int arg0, u32 arg1) {
    if (arg0 < 0) {
loop_1:
        goto loop_1;
    }
    SBC_A31D0((int)(((void*)SBC_C388C((int)(((void*)SBC_11AA24()))))));
    if (((u8)SBC_A35EC((int)(0x2BD))) != 0) {
        SBC_80018ACC((int)((*(void**)&SBD_4ACB8)), (int)(arg1));
        SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)((s16) arg0));
        SBC_A3668();
    }
}

void Host13D67C(int arg0, u16 arg1, u32 arg2, int arg_sp0) {
#ifdef MODULE_SERVER
    int var_r3;
    void** temp_r3_3;
    void* temp_r3;
    void* temp_r3_2;

    if (arg0 < 0) {
loop_1:
        goto loop_1;
    }
    if (arg2 >= 0xFU) {
loop_3:
        goto loop_3;
    }
    temp_r3 = ((void*)SBC_C388C((int)(((void*)SBC_11AA24()))));
    temp_r3_2 = M2C_FIELD(temp_r3, void**, 0x110);
    if ((temp_r3_2 != NULL) && ((s32) M2C_FIELD(temp_r3_2, int*, 0x524) != 0)) {
loop_6:
        goto loop_6;
    }
    if ((u8) M2C_FIELD(temp_r3, u8*, 0x48) == 0) {
        temp_r3_3 = M2C_FIELD(temp_r3, void***, 0x244);
        if (temp_r3_3 != NULL) {
            var_r3 = ((M2CV_0_14__int*)(temp_r3_3))->f();
        } else {
            var_r3 = 0;
        }
        if (var_r3 == 2) {
            SBC_B1CC8((void*)(temp_r3));
            SBC_B1E6C((void*)(temp_r3));
        }
        SBC_BF5F8((void*)(temp_r3), (int)(arg0), (int)(0), (u32)(arg2), (u16)(arg1), (f32)(0.5f));
    }

#else
    int var_r3;
    void** temp_r3_3;
    void* temp_r3;
    void* temp_r3_2;

    if (arg0 < 0) {
loop_1:
        goto loop_1;
    }
    if (arg2 >= 0xFU) {
loop_3:
        goto loop_3;
    }
    temp_r3 = ((void*)SBC_C388C((int)(((void*)SBC_11AA24()))));
    temp_r3_2 = M2C_FIELD(temp_r3, void**, 0x110);
    if ((temp_r3_2 != NULL) && ((s32) M2C_FIELD(temp_r3_2, int*, 0x4E4) != 0)) {
loop_6:
        goto loop_6;
    }
    if ((u8) M2C_FIELD(temp_r3, u8*, 0x48) == 0) {
        temp_r3_3 = M2C_FIELD(temp_r3, void***, 0x244);
        if (temp_r3_3 != NULL) {
            var_r3 = ((M2CV_0_14__int*)(temp_r3_3))->f();
        } else {
            var_r3 = 0;
        }
        if (var_r3 == 2) {
            SBC_B1CC8((void*)(temp_r3));
            SBC_B1E6C((void*)(temp_r3));
        }
        SBC_BF5F8((void*)(temp_r3), (int)(arg0), (int)(0), (u32)(arg2), (u16)(arg1), (f32)(0.5f));
    }

#endif
}

int Host13DAC4() {
    return M2C_FIELD(((void*)SBC_BD92C((int)(((void*)SBC_11AA24())))), s32 *, 0x518) > 0;
}

int Host13E84C() {
    return 0;
}
